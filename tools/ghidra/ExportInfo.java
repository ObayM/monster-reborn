// Headless post-script: dumps functions, basic blocks, direct calls and decompiled C for the
// whole program into the folder given as the first script argument. With a file of addresses as the second, only
// those are decompiled.
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.block.BasicBlockModel;
import ghidra.program.model.block.CodeBlock;
import ghidra.program.model.block.CodeBlockIterator;
import ghidra.program.model.listing.Function;
import java.io.File;
import java.io.PrintWriter;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.util.HashSet;
import java.util.Set;

public class ExportInfo extends GhidraScript {
    @Override public void run() throws Exception {
        String out = getScriptArgs()[0];
        new File(out).mkdirs();
        Set<String> only = getScriptArgs().length > 1 ? new HashSet<>(Files.readAllLines(Paths.get(getScriptArgs()[1]))) : null;
        BasicBlockModel bbm = new BasicBlockModel(currentProgram);
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        int n = 0;
        try (PrintWriter fw = new PrintWriter(out + "/functions.tsv");
             PrintWriter bw = new PrintWriter(out + "/blocks.tsv");
             PrintWriter cw = new PrintWriter(out + "/calls.tsv");
             PrintWriter dw = new PrintWriter(out + "/decomp.c")) {
            fw.println("entry\tsize\tname\tthunk\tcc\tparams\tsignature");
            bw.println("start\tend\tfunc");
            cw.println("caller\tcallee");
            for (Function f : currentProgram.getListing().getFunctions(true)) {
                if (f.isExternal()) continue;
                long entry = f.getEntryPoint().getOffset();
                fw.printf("%08x\t%d\t%s\t%d\t%s\t%d\t%s%n", entry, f.getBody().getNumAddresses(), f.getName(), f.isThunk() ? 1 : 0,
                          f.getCallingConventionName(), f.getParameterCount(), f.getSignature().getPrototypeString().replace('\t', ' '));
                CodeBlockIterator it = bbm.getCodeBlocksContaining(f.getBody(), monitor);
                while (it.hasNext()) {
                    CodeBlock b = it.next();
                    bw.printf("%08x\t%08x\t%08x%n", b.getMinAddress().getOffset(), b.getMaxAddress().getOffset() + 1, entry);
                }
                for (Function c : f.getCalledFunctions(monitor))
                    cw.printf("%08x\t%s%n", entry, c.isExternal() ? "ext:" + c.getName() : String.format("%08x", c.getEntryPoint().getOffset()));
                if (only != null && !only.contains(String.format("%08x", entry))) continue;
                DecompileResults r = dec.decompileFunction(f, 120, monitor);
                dw.printf("// ==== %08x %s ====%n", entry, f.getName());
                dw.println(r.decompileCompleted() ? r.getDecompiledFunction().getC() : "// decompile failed: " + r.getErrorMessage());
                if (++n % 500 == 0) println("EXPORT " + n + " functions");
            }
        }
        println("EXPORT done, " + n + " functions");
    }
}
