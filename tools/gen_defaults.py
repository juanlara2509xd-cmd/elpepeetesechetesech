import re, sys
vars_src = open(sys.argv[1], encoding="utf-8").read()
mods_rs = open(sys.argv[2], encoding="utf-8").read()
keys = re.findall(r'key: "(\w+)"', mods_rs)

# quitar comentarios de linea y bloques
src = re.sub(r"//[^\n]*", "", vars_src)
src = re.sub(r"/\*.*?\*/", "", src, flags=re.S)

defaults = {}
# declaraciones "bool a, b = true, c;" a nivel de archivo o de struct
for m in re.finditer(r"(?<![\w.>])bool\s+([^;{}()]+?);", src):
    body = m.group(1)
    for item in body.split(","):
        item = item.strip()
        if not item:
            continue
        mm = re.match(r"^(\w+)\s*(?:=\s*(true|false))?$", item)
        if mm:
            name, val = mm.group(1), mm.group(2)
            if name not in defaults or defaults[name] is None:
                defaults[name] = (val == "true") if val else False
            
missing = [k for k in keys if k not in defaults]
print("claves:", len(keys), "con declaracion bool:", len(keys) - len(missing), "sin declaracion:", missing)
out = []
out.append("/// Valor por defecto de cada modulo (de variables.h). Mismo orden que MODULES.")
out.append("pub static DEFAULTS: [bool; MOD_COUNT] = [")
for k in keys:
    out.append(f"    {'true' if defaults.get(k) else 'false'}, // {k}")
out.append("];")
open(sys.argv[3], "w", encoding="utf-8").write("\n".join(out) + "\n")
print("true por defecto:", sum(1 for k in keys if defaults.get(k)))
