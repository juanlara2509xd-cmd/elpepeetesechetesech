import re, sys

SRC = sys.argv[1]
OUT = sys.argv[2]
text = open(SRC, encoding="utf-8").read()

# Bloque ECLIPSE_MODULES(X) ... hasta la linea en blanco que sigue
start = text.index("#define ECLIPSE_MODULES(X)")
end = text.index("enum ModId", start)
block = text[start:end]
# quitar continuaciones de linea
lines = []
for raw in block.split("\n")[1:]:
    line = raw.rstrip()
    if line.endswith("\\"):
        line = line[:-1]
    lines.append(line)
body = "\n".join(lines)

def parse_entries(s):
    entries = []
    i = 0
    while True:
        j = s.find("X(", i)
        if j < 0:
            break
        # ignorar la X de la definicion del macro
        k = j + 2
        depth = 1
        in_str = False
        args = []
        cur = []
        while depth > 0:
            c = s[k]
            if in_str:
                if c == "\\":
                    cur.append(s[k:k+2]); k += 2; continue
                if c == '"':
                    in_str = False
                cur.append(c)
            else:
                if c == '"':
                    in_str = True; cur.append(c)
                elif c == "(":
                    depth += 1; cur.append(c)
                elif c == ")":
                    depth -= 1
                    if depth == 0:
                        break
                    cur.append(c)
                elif c == "," and depth == 1:
                    args.append("".join(cur).strip()); cur = []
                else:
                    cur.append(c)
            k += 1
        args.append("".join(cur).strip())
        entries.append(args)
        i = k + 1
    return entries

def c_unescape(lit):
    assert lit[0] == '"' and lit[-1] == '"', lit
    body_ = lit[1:-1]
    out = []
    i = 0
    while i < len(body_):
        c = body_[i]
        if c == "\\":
            n = body_[i+1]
            out.append({"n": "\n", "t": "\t", '"': '"', "\\": "\\"}[n])
            i += 2
        else:
            out.append(c); i += 1
    return "".join(out)

def rust_str(s):
    r = []
    for ch in s:
        if ch == "\\": r.append("\\\\")
        elif ch == '"': r.append('\\"')
        elif ch == "\n": r.append("\\n")
        elif ch == "\t": r.append("\\t")
        else: r.append(ch)
    return '"' + "".join(r) + '"'

entries = parse_entries(body)
pages = ["PAGE_MOVEMENT","PAGE_COMBAT","PAGE_BUILDING","PAGE_PLAYERS","PAGE_VISUALS",
         "PAGE_HUD","PAGE_APPEARANCE","PAGE_KEYBINDS","PAGE_OTHER","PAGE_CONFIG","PAGE_INFO"]
page_variant = {p: "Page::" + "".join(w.capitalize() for w in p[5:].split("_")) for p in pages}
flagmap = {"MF_NONE": "NONE", "MF_NOLAN": "NOLAN", "MF_XRAY": "XRAY", "MF_LIST": "LIST"}

out = []
out.append("// Generado por tools/gen_modules.py a partir de lang_eclipse.h (ECLIPSE_MODULES).")
out.append("// No editar a mano: regenerar con el script si cambia el registro.")
out.append("")
out.append("use super::flags;")
out.append("use super::Page;")
out.append("")
out.append("pub struct ModuleInfo {")
out.append("    /// Clave de config. Igual al nombre de la variable en C++ (no renombrar).")
out.append("    pub key: &'static str,")
out.append("    pub page: Page,")
out.append("    pub flags: u32,")
out.append("    /// [espanol, ingles]")
out.append("    pub name: [&'static str; 2],")
out.append("    /// [espanol, ingles]")
out.append("    pub desc: [&'static str; 2],")
out.append("}")
out.append("")
out.append(f"pub const MOD_COUNT: usize = {len(entries)};")
out.append("")
out.append("pub static MODULES: [ModuleInfo; MOD_COUNT] = [")
for a in entries:
    key, page, fl, es, en, des, den = a
    assert page in page_variant, page
    flags_expr = " | ".join("flags::" + flagmap[f.strip()] for f in fl.split("|"))
    out.append("    ModuleInfo {")
    out.append(f"        key: \"{key}\",")
    out.append(f"        page: {page_variant[page]},")
    out.append(f"        flags: {flags_expr},")
    out.append(f"        name: [{rust_str(c_unescape(es))}, {rust_str(c_unescape(en))}],")
    out.append(f"        desc: [{rust_str(c_unescape(des))}, {rust_str(c_unescape(den))}],")
    out.append("    },")
out.append("];")
out.append("")
# indices como constantes, igual que MOD_* en C++
out.append("// Indices MOD_* en el mismo orden que el registro de C++.")
for idx, a in enumerate(entries):
    out.append(f"pub const MOD_{a[0]}: usize = {idx};")
out.append("")
open(OUT, "w", encoding="utf-8").write("\n".join(out) + "\n")
print("entries:", len(entries))
