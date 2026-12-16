// Labels every `lwz r12,OFF(r12) ; bl __ptr_glue` call site with a PRE comment that lists the
// methods occupying vtable slot OFF, so decompiled output shows which virtual is called.
// Also strips the doubled "." prefix that RecoverTVectFunctions left on traceback names.
// Reads the slot table that DumpVtables.java wrote. Writes to the project (run without -readOnly).
// Usage: ... -postScript AnnotateVirtualCalls.java <vtables.tsv>
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class AnnotateVirtualCalls extends GhidraScript {
    @Override
    protected void run() throws Exception {
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            String n = f.getName();
            if (n.startsWith("..")) f.setName(n.substring(1), SourceType.ANALYSIS);
        }
        // slot offset -> set of "Class::method" names (method names short-demangled).
        Map<Long, TreeSet<String>> slots = new HashMap<>();
        for (String line : Files.readAllLines(Paths.get(getScriptArgs()[0]))) {
            String[] p = line.split("\t");
            if (p.length < 4 || p[3].startsWith("(")) continue;
            long off = Long.decode(p[1]);
            String m = p[3].replaceAll("^\\.+", "");
            int i = m.indexOf("__", 1);
            String shortName = i > 0 ? m.substring(0, i) : m;
            slots.computeIfAbsent(off, k -> new TreeSet<>()).add(shortName);
        }
        Address glue = toAddr(0x100a3200L);
        Listing lst = currentProgram.getListing();
        int n = 0;
        for (Instruction ins : lst.getInstructions(true)) {
            if (!ins.getMnemonicString().equals("bl")) continue;
            Address[] fl = ins.getFlows();
            if (fl.length != 1 || !fl[0].equals(glue)) continue;
            Instruction prev = ins.getPrevious();
            if (prev == null || !prev.getMnemonicString().equals("lwz")) continue;
            String op = prev.getDefaultOperandRepresentation(1);
            if (!prev.getDefaultOperandRepresentation(0).equals("r12") || !op.endsWith("(r12)")) continue;
            long off = Long.decode(op.substring(0, op.indexOf('(')));
            TreeSet<String> c = slots.getOrDefault(off, new TreeSet<>());
            String txt = String.format("VCALL slot 0x%x: %s", off,
                c.isEmpty() ? "?" : String.join(" | ", c));
            lst.setComment(ins.getAddress(), CodeUnit.PRE_COMMENT, txt);
            n++;
        }
        println("annotated " + n);
    }
}
