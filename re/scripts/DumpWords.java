// Prints 32-bit words at an address, plus the word each points to and any function there.
// Usage: ... -postScript DumpWords.java <hexaddr> <count>
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;

public class DumpWords extends GhidraScript {
    @Override
    protected void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        Address a = toAddr(getScriptArgs()[0]);
        int n = Integer.parseInt(getScriptArgs()[1]);
        for (int i = 0; i < n; i++, a = a.add(4)) {
            long w = mem.getInt(a) & 0xffffffffL;
            String extra = "";
            Address p = toAddr(w);
            MemoryBlock pb = mem.getBlock(p);
            if (pb != null && pb.isInitialized() && mem.contains(p.add(3))) {
                long w2 = mem.getInt(p) & 0xffffffffL;
                Function f = getFunctionAt(toAddr(w2));
                Function g = getFunctionAt(p);
                extra = String.format("-> %08x %s %s", w2, f == null ? "" : f.getName(), g == null ? "" : "[direct " + g.getName() + "]");
            }
            println(String.format("W %s %08x %s", a, w, extra));
        }
    }
}
