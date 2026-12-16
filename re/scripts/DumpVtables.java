// Recovers each class's vtable from its constructor(s) and prints slot -> method name.
// Constructors store the vtable with `subi/addi rX,r2,imm ; stw rX,0x0(rThis)`; r2 is the TOC.
// Each vtable slot holds a pointer to a PEF transition vector {code, toc}.
// Usage: analyzeHeadless re/ghidra Gridz -process Gridz.pef -noanalysis -readOnly \
//          -scriptPath re/scripts -postScript DumpVtables.java <out.tsv>
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.lang.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.scalar.Scalar;
import java.io.*;
import java.math.BigInteger;
import java.util.*;

public class DumpVtables extends GhidraScript {
    @Override
    protected void run() throws Exception {
        PrintWriter out = new PrintWriter(new File(getScriptArgs()[0]));
        Memory mem = currentProgram.getMemory();
        Register r2 = currentProgram.getRegister("r2");
        Set<Long> done = new HashSet<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            String n = f.getName();
            if (!n.contains("__ct__")) continue;
            String cls = n.replaceAll("^\\.?__ct__\\d+", "").replaceAll("F.*$", "");
            BigInteger toc = currentProgram.getProgramContext().getValue(r2, f.getEntryPoint(), false);
            if (toc == null) { out.printf("# %s: no r2%n", n); continue; }
            Map<String, Long> regs = new HashMap<>();
            for (Instruction i : currentProgram.getListing().getInstructions(f.getBody(), true)) {
                String m = i.getMnemonicString();
                if ((m.equals("subi") || m.equals("addi")) && i.getNumOperands() == 3
                        && i.getDefaultOperandRepresentation(1).equals("r2")) {
                    Scalar s = i.getScalar(2);
                    long v = s.getSignedValue();
                    if (m.equals("subi")) v = -v;
                    regs.put(i.getDefaultOperandRepresentation(0), toc.longValue() + v);
                } else if (m.equals("stw") && i.getDefaultOperandRepresentation(1).startsWith("0x0(")) {
                    String src = i.getDefaultOperandRepresentation(0);
                    Long vt = regs.get(src);
                    if (vt == null || !done.add(vt)) continue;
                    dump(out, mem, cls, vt);
                }
            }
        }
        out.close();
    }

    void dump(PrintWriter out, Memory mem, String cls, long vt) throws Exception {
        out.printf("== %s vtable @ %08x%n", cls, vt);
        // CodeWarrior PPC vtables: [0]=RTTI ptr, [4]=this-adjust, then slots from offset 8.
        for (int off = 0; off < 0x400; off += 4) {
            Address a = toAddr(vt + off);
            if (!mem.contains(a)) break;
            long p = mem.getInt(a) & 0xffffffffL;
            if (off < 8) { out.printf("%s\t0x%x\t%08x\t(header)%n", cls, off, p); continue; }
            Address pa = toAddr(p);
            if (p == 0 || !mem.contains(pa)) break;
            long code = mem.getInt(pa) & 0xffffffffL;
            if (!mem.contains(toAddr(code)) || !mem.getBlock(toAddr(code)).isExecute()) break;
            Function tgt = getFunctionAt(toAddr(code));
            out.printf("%s\t0x%x\t%08x\t%s%n", cls, off, code, tgt == null ? "?" : tgt.getName());
        }
    }
}
