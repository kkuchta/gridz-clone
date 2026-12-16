// Creates functions at every transition-vector code target in the data section, then names
// every default-named function from the AIX/CodeWarrior traceback table that follows its
// `blr ; .long 0`. Writes to the project (run without -readOnly).
// Usage: analyzeHeadless re/ghidra Gridz -process Gridz.pef -noanalysis \
//          -scriptPath re/scripts -postScript RecoverTVectFunctions.java
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;

public class RecoverTVectFunctions extends GhidraScript {
    // r2 for the whole program: Game's constructor loads its vtable 0x100aff60 as r2-0x2470.
    static final long TOC = 0x100b23d0L;
    Memory mem;

    @Override
    protected void run() throws Exception {
        mem = currentProgram.getMemory();
        MemoryBlock text = null;
        for (MemoryBlock b : mem.getBlocks()) if (b.isExecute()) text = b;
        long tStart = text.getStart().getOffset(), tEnd = text.getEnd().getOffset();
        int created = 0, named = 0;
        for (MemoryBlock b : mem.getBlocks()) {
            if (b.isExecute() || !b.isInitialized()) continue;
            for (Address a = b.getStart(); a.compareTo(b.getEnd().subtract(8)) < 0; a = a.add(4)) {
                long w = mem.getInt(a) & 0xffffffffL;
                if (w < tStart || w > tEnd || (w & 3) != 0) continue;
                // A transition vector is {code, TOC}. Switch jump tables also hold code
                // addresses, so requiring the TOC word keeps case labels from becoming functions.
                if ((mem.getInt(a.add(4)) & 0xffffffffL) != TOC) continue;
                Address code = toAddr(w);
                if (getFunctionAt(code) != null) continue;
                // Only real code: must disassemble and not land inside an existing function's middle data.
                if (getInstructionAt(code) == null) disassemble(code);
                if (getInstructionAt(code) == null) continue;
                Function inside = getFunctionContaining(code);
                if (inside != null) continue;
                if (createFunction(code, null) != null) created++;
            }
        }
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (f.getSymbol().getSource() != SourceType.DEFAULT) continue;
            String n = tracebackName(f);
            if (n != null) {
                f.setName("." + n, SourceType.ANALYSIS);
                named++;
            }
        }
        println("created " + created + " named " + named);
    }

    String tracebackName(Function f) throws Exception {
        Address a = f.getEntryPoint();
        Address end = a.add(0x20000);
        for (; a.compareTo(end) < 0; a = a.add(4)) {
            if (!mem.contains(a.add(8))) return null;
            if ((mem.getInt(a) & 0xffffffffL) == 0x4e800020L && mem.getInt(a.add(4)) == 0) break;
        }
        Address t = a.add(8);
        byte[] h = new byte[8];
        mem.getBytes(t, h);
        if (h[0] != 0) return null;
        boolean hasTboff = (h[2] & 0x20) != 0, hasCtl = (h[2] & 0x08) != 0;
        boolean intHndl = (h[3] & 0x80) != 0, hasName = (h[3] & 0x40) != 0;
        if (!hasName) return null;
        int fixed = h[6] & 0xff, flt = (h[7] & 0xfe) >> 1;
        Address p = t.add(8);
        if (fixed != 0 || flt != 0) p = p.add(4);
        if (hasTboff) p = p.add(4);
        if (intHndl) p = p.add(4);
        if (hasCtl) p = p.add(4 + 4L * mem.getInt(p));
        int len = mem.getShort(p) & 0xffff;
        if (len == 0 || len > 512) return null;
        byte[] nb = new byte[len];
        mem.getBytes(p.add(2), nb);
        for (byte c : nb) if (c < 0x20 || c > 0x7e) return null;
        return new String(nb, "US-ASCII");
    }
}
