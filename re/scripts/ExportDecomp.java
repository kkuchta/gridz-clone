// Dumps every function's decompiled C, plus a symbol/import listing.
// Usage: analyzeHeadless re/ghidra Gridz -process Gridz.pef -noanalysis \
//          -scriptPath re/scripts -postScript ExportDecomp.java <outdir>
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;

public class ExportDecomp extends GhidraScript {
    @Override
    protected void run() throws Exception {
        File out = new File(getScriptArgs()[0]);
        out.mkdirs();
        DecompInterface d = new DecompInterface();
        d.openProgram(currentProgram);
        try (PrintWriter all = new PrintWriter(new File(out, "all.c"));
             PrintWriter idx = new PrintWriter(new File(out, "functions.tsv"))) {
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                if (monitor.isCancelled()) break;
                idx.printf("%s\t%s\t%d\t%s%n", f.getEntryPoint(), f.getName(),
                    f.getBody().getNumAddresses(), f.isThunk() ? "thunk" : "");
                if (f.isThunk() || f.isExternal()) continue;
                DecompileResults r = d.decompileFunction(f, 60, monitor);
                all.printf("%n// ==== %s @ %s ====%n", f.getName(), f.getEntryPoint());
                all.println(r.decompileCompleted() ? r.getDecompiledFunction().getC()
                                                   : "// decompile failed: " + r.getErrorMessage());
            }
        }
        try (PrintWriter s = new PrintWriter(new File(out, "symbols.tsv"))) {
            for (Symbol sym : currentProgram.getSymbolTable().getAllSymbols(true)) {
                if (sym.getSource() == SourceType.DEFAULT) continue;
                s.printf("%s\t%s\t%s\t%s%n", sym.getAddress(), sym.getSymbolType(),
                    sym.getName(true), sym.isExternal() ? "ext" : "");
            }
        }
    }
}
