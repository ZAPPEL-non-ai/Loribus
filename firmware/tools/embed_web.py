# PlatformIO pre-script: zet de bestanden uit web/ gecomprimeerd in src/web_assets.h
# Draait automatisch bij elke build; los te draaien met:  python tools/embed_web.py
import gzip, json, os

try:
    Import("env")  # noqa: F821  (PlatformIO)
    ROOT = env["PROJECT_DIR"]  # noqa: F821
except Exception:
    ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

FILES = [("index.html", "INDEX_HTML_GZ"), ("app.js", "APP_JS_GZ"), ("style.css", "STYLE_CSS_GZ"),
         ("manifest.webmanifest", "MANIFEST_GZ"), ("sw.js", "SW_JS_GZ"), ("icon-192.png", "ICON192_GZ"),
         ("icon-512.png", "ICON512_GZ"), ("icon-mask.png", "ICONMASK_GZ"), ("apple-touch-icon.png", "APPLEICON_GZ"),
         ("storingen.json", "STORINGEN_GZ"), ("log_en.json", "LOG_EN_GZ")]
out = ["// Automatisch gemaakt door tools/embed_web.py – niet met de hand aanpassen", "#pragma once", "#include <stdint.h>", "#include <stddef.h>"]
for name, sym in FILES:
    with open(os.path.join(ROOT, "web", name), "rb") as f:
        data = gzip.compress(f.read(), 9, mtime=0)
    out.append(f"// {name}: {len(data)} bytes gzip")
    out.append(f"static const uint8_t {sym}[] = {{")
    for i in range(0, len(data), 24):
        out.append("  " + ",".join(f"0x{b:02x}" for b in data[i:i + 24]) + ",")
    out.append("};")
    out.append(f"static const size_t {sym}_LEN = {len(data)};")
target = os.path.join(ROOT, "src", "web_assets.h")
new = "\n".join(out) + "\n"
old = open(target).read() if os.path.exists(target) else ""
if new != old:
    with open(target, "w") as f:
        f.write(new)
    print("web_assets.h bijgewerkt")

# 1.18.15: foutcodes (web/storingen.json) ook als C-tabel voor de firmware (logboek en MQTT); één bron voor beide
def cstr(t):
    return '"' + t.replace('\\', '\\\\').replace('"', '\\"') + '"'
with open(os.path.join(ROOT, "web", "storingen.json"), encoding="utf-8") as f:
    st = json.load(f)
g = ["// Automatisch gemaakt door tools/embed_web.py uit web/storingen.json – niet met de hand aanpassen", "#pragma once",
     "struct LoriaFault { uint8_t code; bool groot; const char *tekst, *oorzaak; };", "static const LoriaFault LORIA_FAULTS[] = {"]
for e in st["module"]:
    g.append(f"  {{{e['code']}, {'true' if e['groot'] else 'false'}, {cstr(e['nl'])}, {cstr(e['oorzaak'])}}},")
g.append("};")
g.append("static const size_t LORIA_FAULTS_N = sizeof(LORIA_FAULTS) / sizeof(LORIA_FAULTS[0]);")
gt = os.path.join(ROOT, "src", "storingen_gen.h")
gnew = "\n".join(g) + "\n"
gold = open(gt, encoding="utf-8").read() if os.path.exists(gt) else ""
if gnew != gold:
    with open(gt, "w", encoding="utf-8") as f:
        f.write(gnew)
    print("storingen_gen.h bijgewerkt")

# 1.18.19: elke logtekst van de firmware moet in web/log_en.json staan (Engelse weergave van het logboek)
import glob, re
fm = set()
for p in glob.glob(os.path.join(ROOT, "src", "*.cpp")):
    t = open(p, encoding="utf-8").read()
    for m in re.finditer(r'logf\(\s*[^,]+,\s*"[^"]*",\s*((?:"(?:[^"\\]|\\.)*"\s*)+)', t):
        fm.add("".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(1))))
with open(os.path.join(ROOT, "web", "log_en.json"), encoding="utf-8") as f:
    known = json.load(f)["msgs"]
for x in sorted(fm - set(known)):
    print("LET OP: logtekst zonder Engelse vertaling in web/log_en.json:", x)
