// Prints the disassembly of the functions whose entry addresses are given as script args.
// Usage: analyzeHeadless re/ghidra Gridz -process Gridz.pef -noanalysis -readOnly \
//          -scriptPath re/scripts -postScript DumpAsm.java 10027070 ...
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;

public class DumpAsm extends GhidraScript {
    @Override
    protected void run() throws Exception {
        for (String a : getScriptArgs()) {
            Address addr = toAddr(a);
            Function f = getFunctionContaining(addr);
            println("==== " + (f == null ? a : f.getName()));
            AddressSetView body = f == null ? new AddressSet(addr, addr.add(0x200)) : f.getBody();
            for (Instruction i : currentProgram.getListing().getInstructions(body, true)) {
                println(i.getAddress() + "  " + i);
            }
        }
    }
}
