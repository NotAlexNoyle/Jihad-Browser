// Copyright 2026 NotAlexNoyle. Apache-2.0.
// ConfigCheck.java: the Eaglercraft test server's config files (cavekit-eaglercraft.md R5, T-669) parsed by the server's
// own libraries before it ever starts: YAML by the SnakeYAML and JSON by the Gson inside Paper 1.12.2's patched jar (what
// CraftBukkit, EaglercraftXServer's legacy YAML loader and ViaVersion read them with), .properties by java.util.Properties
// (Minecraft's PropertyManager). Only those library classes load; no Minecraft class runs. server.sh check runs it:
//   java -cp <run>/cache/patched_1.12.2.jar ConfigCheck.java FILE...
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.Reader;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Properties;

public class ConfigCheck {
    public static void main(String[] args) {
        int bad = 0;
        for (String a : args) {
            List<String> lines = new ArrayList<>();
            try (Reader r = new InputStreamReader(new FileInputStream(a), StandardCharsets.UTF_8)) {
                if (a.endsWith(".yml")) {
                    Object o = new org.yaml.snakeyaml.Yaml().load(r);
                    if (!(o instanceof Map)) throw new IOException("not a mapping at the top");
                    flatten("", o, lines);
                } else if (a.endsWith(".json")) {
                    com.google.gson.JsonElement e = new com.google.gson.JsonParser().parse(r);
                    if (!e.isJsonArray()) throw new IOException("not an array");
                    for (com.google.gson.JsonElement x : e.getAsJsonArray()) lines.add(x.toString());
                } else if (a.endsWith(".properties")) {
                    Properties p = new Properties();
                    p.load(r);
                    lines.add(p.size() + " keys");
                    for (String k : new String[] {"server-ip", "server-port", "online-mode", "white-list", "level-type"})
                        lines.add(k + "=" + p.getProperty(k));
                } else {
                    throw new IOException("unknown kind");
                }
                System.out.println("ok   " + a);
                for (String l : lines) System.out.println("       " + l);
            } catch (Exception ex) {
                bad++;
                System.out.println("FAIL " + a + ": " + ex);
            }
        }
        System.exit(bad == 0 ? 0 : 1);
    }

    // Nested mappings as dotted keys, so the file reads as the plugin's own key paths.
    static void flatten(String path, Object o, List<String> out) {
        if (o instanceof Map) {
            for (Map.Entry<?, ?> e : ((Map<?, ?>) o).entrySet())
                flatten(path.isEmpty() ? String.valueOf(e.getKey()) : path + "." + e.getKey(), e.getValue(), out);
        } else {
            out.add(path + " = " + o);
        }
    }
}
