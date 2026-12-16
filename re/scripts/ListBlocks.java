// Prints each memory block's name, start, end, and size, so Ghidra addresses can be
// turned into offsets inside the PEF code and data sections.
// Usage: analyzeHeadless re/ghidra Gridz -process Gridz.pef -noanalysis -readOnly
//        -scriptPath re/scripts -postScript ListBlocks.java
import ghidra.app.script.GhidraScript;
import ghidra.program.model.mem.MemoryBlock;

public class ListBlocks extends GhidraScript {
    @Override
    public void run() throws Exception {
        for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
            println(String.format("%-24s %s-%s size 0x%x %s%s%s init=%b", b.getName(), b.getStart(), b.getEnd(),
                    b.getSize(), b.isRead() ? "r" : "-", b.isWrite() ? "w" : "-", b.isExecute() ? "x" : "-",
                    b.isInitialized()));
        }
    }
}
