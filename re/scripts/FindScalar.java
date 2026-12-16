// Lists instructions that use any of the given scalar values as an operand, with their function.
// Usage: ... -postScript FindScalar.java 0x4c8 0x52e ...
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.scalar.Scalar;
import java.util.*;

public class FindScalar extends GhidraScript {
    @Override
    protected void run() throws Exception {
        Set<Long> want = new HashSet<>();
        for (String s : getScriptArgs()) want.add(Long.decode(s));
        for (Instruction i : currentProgram.getListing().getInstructions(true)) {
            for (int op = 0; op < i.getNumOperands(); op++) {
                for (Object o : i.getOpObjects(op)) {
                    if (o instanceof Scalar && want.contains(((Scalar) o).getSignedValue())) {
                        Function f = getFunctionContaining(i.getAddress());
                        println(i.getAddress() + "  " + i + "  in " + (f == null ? "?" : f.getName()));
                    }
                }
            }
        }
    }
}
