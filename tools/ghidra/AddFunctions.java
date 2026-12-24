// Headless pre-script: makes functions at the addresses in the file given as the first script argument (one per
// line), for code Ghidra's analysis missed because only tables and vtables point to it.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import java.nio.file.Files;
import java.nio.file.Paths;

public class AddFunctions extends GhidraScript {
    @Override public void run() throws Exception {
        int made = 0, had = 0;
        for (String l : Files.readAllLines(Paths.get(getScriptArgs()[0]))) {
            if (l.isBlank()) continue;
            Address a = toAddr(Long.parseLong(l.trim(), 16));
            if (getFunctionAt(a) != null) { had++; continue; }
            if (getInstructionAt(a) == null) { clearListing(a); disassemble(a); }
            if (createFunction(a, null) != null) made++;
            else println("EXPORT no function at " + a);
        }
        println("EXPORT added " + made + " functions, " + had + " already there");
    }
}
