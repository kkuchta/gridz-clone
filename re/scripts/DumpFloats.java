// Prints float32 values. Args: <hexaddr> <count>, or *<hexaddr> <count> to follow the pointer stored there first.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;

public class DumpFloats extends GhidraScript {
    @Override
    protected void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        String[] args = getScriptArgs();
        for (int k = 0; k + 1 < args.length; k += 2) {
            String s = args[k];
            Address a = s.startsWith("*") ? toAddr(mem.getInt(toAddr(s.substring(1))) & 0xffffffffL) : toAddr(s);
            int n = Integer.parseInt(args[k + 1]);
            for (int i = 0; i < n; i++, a = a.add(4)) {
                int w = mem.getInt(a);
                println(String.format("F %s %s %08x %s", s, a, w, Float.intBitsToFloat(w)));
            }
        }
    }
}
