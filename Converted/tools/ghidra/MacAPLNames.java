// Apply analysis names from Extracted/MacAPL/ghidra/analysis_names.json:
//   {"functions":[{"addr":"0x10ab2","name":"InterpLoop","comment":"..."}],
//    "globals":[{"addr":"0x7ff12e","name":"gCurTask","comment":"..."}]}
// Function names replace JTn/FUN_ names (a jump-table number is kept in the
// repeatable comment). Safe to re-run.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import com.google.gson.*;
import java.nio.file.*;

public class MacAPLNames extends GhidraScript {
    static final String F = "/Users/sarnau/Downloads/MacAPL/Extracted/MacAPL/ghidra/analysis_names.json";
    public void run() throws Exception {
        JsonObject s = JsonParser.parseString(new String(Files.readAllBytes(Paths.get(F)))).getAsJsonObject();
        Listing lst = currentProgram.getListing(); SymbolTable st = currentProgram.getSymbolTable();
        int nf = 0, ng = 0, bad = 0;
        for (JsonElement e : s.getAsJsonArray("functions")) {
            JsonObject o = e.getAsJsonObject(); Address a = toAddr(o.get("addr").getAsString());
            Function f = lst.getFunctionAt(a);
            if (f == null) { println("no function at " + a); bad++; continue; }
            String old = f.getName();
            f.setName(o.get("name").getAsString(), SourceType.USER_DEFINED);
            String c = o.has("comment") ? o.get("comment").getAsString() : "";
            String rep = lst.getComment(CodeUnit.REPEATABLE_COMMENT, a);
            if (old.matches("JT\\d+") && (rep == null || !rep.contains(old))) rep = "jump table " + old;
            if (!c.isEmpty()) f.setComment(c);
            if (rep != null) lst.setComment(a, CodeUnit.REPEATABLE_COMMENT, rep);
            nf++;
        }
        if (s.has("globals")) for (JsonElement e : s.getAsJsonArray("globals")) {
            JsonObject o = e.getAsJsonObject(); Address a = toAddr(o.get("addr").getAsString());
            st.createLabel(a, o.get("name").getAsString(), SourceType.USER_DEFINED).setPrimary();
            if (o.has("comment")) lst.setComment(a, CodeUnit.EOL_COMMENT, o.get("comment").getAsString());
            ng++;
        }
        println("functions=" + nf + " globals=" + ng + " missing=" + bad);
    }
}
