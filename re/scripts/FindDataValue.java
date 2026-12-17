// Finds a 16-bit big-endian value in initialized memory outside instructions (data, and tables inside the code block).
// Usage: FindDataValue.java <hexvalue>
import ghidra.app.script.GhidraScript;
import ghidra.program.model.mem.*;
import ghidra.program.model.address.*;
public class FindDataValue extends GhidraScript {
    public void run() throws Exception {
        long v = Long.decode(getScriptArgs()[0]);
        for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
            if (!b.isInitialized()) continue;
            byte[] buf = new byte[(int) b.getSize()];
            b.getBytes(b.getStart(), buf);
            for (int i = 0; i + 1 < buf.length; i += 2) {
                int s = ((buf[i] & 0xff) << 8) | (buf[i + 1] & 0xff);
                if (s == v) {
                    Address a = b.getStart().add(i);
                    if (getInstructionContaining(a) != null) continue;
                    boolean isLong = i >= 2 && buf[i - 2] == 0 && buf[i - 1] == 0;
                    println("HIT " + a + (isLong ? " (long)" : " (short)"));
                }
            }
        }
    }
}
