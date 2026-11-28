#!/usr/bin/env python3
r"""Draw the gump keymap as an SVG.

Reads keymap.c, writes docs/keymap/gump_keymap.yaml (keymap-drawer format) and, unless --no-draw is
given, runs `keymap draw` to produce docs/keymap/gump_keymap.svg.

Usage (shared virtual environment at the workspace root, C:\GIT_REPOS\Keyboards\.venv):
    py -3.12 -m venv .venv                                   (once, from the workspace root)
    .venv\Scripts\python -m pip install -r charybdis-qmk-new\tools\requirements.txt
    .venv\Scripts\python charybdis-qmk-new\tools\draw_keymap.py
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parent.parent
KEYMAP_C = ROOT / "keyboards/bastardkb/charybdis/4x6/keymaps/gump/keymap.c"
LAYOUT_JSON = ROOT / "tools/charybdis_4x6_layout.json"
CONFIG = ROOT / "tools/keymap_drawer_config.yaml"
OUT_DIR = ROOT / "docs/keymap"
OUT_YAML = OUT_DIR / "gump_keymap.yaml"
OUT_SVG = OUT_DIR / "gump_keymap.svg"

# Keys per row in LAYOUT() argument order: 4 main rows (6 left + 6 right), then the two thumb rows.
ROW_SIZES = [12, 12, 12, 12, 5, 3]

TRANS = {"t": "\u25bd", "type": "trans"}

SIMPLE = {
    "TILD": "~", "GRV": "`", "MINS": "-", "EQL": "=", "LBRC": "[", "RBRC": "]", "BSLS": "\\",
    "SCLN": ";", "QUOT": "'", "COMM": ",", "DOT": ".", "SLSH": "/",
    "EXLM": "!", "AT": "@", "HASH": "#", "DLR": "$", "PERC": "%", "CIRC": "^", "AMPR": "&",
    "ASTR": "*", "LPRN": "(", "RPRN": ")", "UNDS": "_", "PLUS": "+", "LCBR": "{", "RCBR": "}",
    "PIPE": "|", "COLN": ":",
    "ESC": "Esc", "TAB": "Tab", "BSPC": "Bksp", "ENT": "Enter", "SPC": "Space", "DEL": "Del",
    "INS": "Ins", "PSCR": "PrtSc", "APP": "Menu", "CAPS": "Caps",
    "LSFT": "Shift", "RSFT": "Shift", "LCTL": "Ctrl", "RCTL": "Ctrl", "LALT": "Alt", "RALT": "AltGr",
    "LGUI": "Win", "RGUI": "Win",
    "PGUP": "PgUp", "PGDN": "PgDn", "HOME": "Home", "END": "End",
    "UP": "\u2191", "DOWN": "\u2193", "LEFT": "\u2190", "RGHT": "\u2192",
    "PPLS": "KP+", "PMNS": "KP-", "PAST": "KP*", "PSLS": "KP/", "PEQL": "KP=", "PDOT": "KP.",
    "MS_BTN1": "LClick", "MS_BTN2": "RClick", "MS_BTN3": "MClick", "MS_BTN4": "Btn4", "MS_BTN5": "Btn5",
    "MS_WHLU": "Whl\u2191", "MS_WHLD": "Whl\u2193",
    "DPI_MOD": "DPI", "S_D_MOD": "SnpDPI", "SNIPING": "Snipe", "DRGSCRL": "DrgScr", "CURSOR": "Cursor",
    "CTL_SCRL": "Ctl+Scr",
    "PBRIGHT": "Bright", "PZOOM": "Zoom", "PVOLUME": "Volume", "PTABS": "Tabs", "PHIST": "Hist",
    "RM_TOGG": "RGB", "RM_NEXT": "FX+", "RM_PREV": "FX-", "RM_HUEU": "Hue+", "RM_HUED": "Hue-",
    "RM_SATU": "Sat+", "RM_SATD": "Sat-", "RM_VALU": "Bri+", "RM_VALD": "Bri-", "RM_SPDU": "Spd+",
    "RM_SPDD": "Spd-",
    "QK_BOOT": "Boot", "EE_CLR": "EE Clr",
}
MODS = {"C": "Ctl", "S": "Sft", "A": "Alt", "G": "Gui"}

unmapped = set()


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def split_args(s):
    """Split on top-level commas (ignoring commas inside parentheses)."""
    parts, depth, cur = [], 0, []
    for ch in s:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    parts.append("".join(cur).strip())
    return [p for p in parts if p]


def layer_title(token):
    return " ".join(w.capitalize() for w in token[len("LAYER_"):].split("_"))


def plain_label(code):
    code = code.strip()
    if code in ("KC_NO", "XXXXXXX"):
        return ""
    name = code[3:] if code.startswith("KC_") else code
    if name in SIMPLE:
        return SIMPLE[name]
    if re.fullmatch(r"[A-Z0-9]", name) or re.fullmatch(r"F\d{1,2}", name):
        return name
    m = re.fullmatch(r"P(\d)", name)
    if m:
        return "KP" + m.group(1)
    unmapped.add(code)
    return code


def parse_key(arg, layer_index, defines):
    """Return (key spec, index of the layer this key activates or None)."""
    arg = defines.get(arg.strip(), arg.strip())
    if arg == "_______":
        return dict(TRANS), None
    m = re.fullmatch(r"(\w+)\((.*)\)", arg, flags=re.S)
    if not m:
        return plain_label(arg), None
    fn, inner = m.group(1), split_args(m.group(2))
    if fn == "MO":
        return layer_title(inner[0]), layer_index[inner[0]]
    if fn == "TG":
        return {"t": layer_title(inner[0]), "h": "toggle"}, None
    if fn == "LT":
        return {"t": plain_label(inner[1]), "h": layer_title(inner[0])}, layer_index[inner[0]]
    if fn in MODS and len(inner) == 1:
        return f"{MODS[fn]}+{plain_label(inner[0])}", None
    unmapped.add(arg)
    return arg, None


def parse_keymap(path):
    text = strip_comments(path.read_text(encoding="utf-8"))

    enum = re.search(r"enum\s+\w+\s*\{([^}]*)\}", text)
    names = [re.sub(r"\s*=.*", "", n.strip()) for n in enum.group(1).split(",") if n.strip()]
    layer_index = {n: i for i, n in enumerate(names)}

    defines = dict(re.findall(r"^#\s*define\s+(\w+)\s+((?:MO|LT|TG|TO)\(.*\))\s*$", text, flags=re.M))

    layers = {}
    activators = []  # (target layer index, key position)
    for m in re.finditer(r"\[\s*(LAYER_\w+)\s*\]\s*=\s*LAYOUT\s*\(", text):
        depth, i = 1, m.end()
        while depth:
            depth += (text[i] == "(") - (text[i] == ")")
            i += 1
        args = split_args(text[m.end():i - 1])
        keys = []
        for pos, arg in enumerate(args):
            spec, target = parse_key(arg, layer_index, defines)
            keys.append(spec)
            if target is not None:
                activators.append((target, pos))
        layers[m.group(1)] = keys

    expected = sum(ROW_SIZES)
    for name, keys in layers.items():
        if len(keys) != expected:
            sys.exit(f"{name} has {len(keys)} keys, expected {expected}")

    by_index = {layer_index[n]: n for n in layers}
    for target, pos in activators:
        name = by_index.get(target)
        if name is None:
            continue
        spec = layers[name][pos]
        if isinstance(spec, dict):
            spec["type"] = "held"
        else:
            layers[name][pos] = {"t": spec, "type": "held"}
    return layers


def to_rows(keys):
    rows, i = [], 0
    for size in ROW_SIZES:
        rows.append(keys[i:i + size])
        i += size
    return rows


def keymap_command():
    # Always the interpreter running this script, so the virtual environment's keymap-drawer is used.
    return [sys.executable, "-m", "keymap_drawer"]


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--no-draw", action="store_true", help="only write the YAML")
    args = ap.parse_args()

    layers = parse_keymap(KEYMAP_C)
    data = {"layers": {layer_title(n): to_rows(k) for n, k in layers.items()}}

    OUT_DIR.mkdir(parents=True, exist_ok=True)
    OUT_YAML.write_text(
        "# Generated by tools/draw_keymap.py from keymap.c. Do not edit by hand.\n"
        + yaml.safe_dump(data, sort_keys=False, allow_unicode=True, default_flow_style=None, width=140),
        encoding="utf-8",
        newline="\n",
    )
    print(f"wrote {OUT_YAML.relative_to(ROOT)} ({len(layers)} layers)")
    if unmapped:
        print("keycodes without a friendly label (shown raw): " + ", ".join(sorted(unmapped)), file=sys.stderr)

    if not args.no_draw:
        subprocess.run(
            keymap_command()
            + ["-c", str(CONFIG), "draw", "-j", str(LAYOUT_JSON), "-l", "LAYOUT", "-o", str(OUT_SVG), str(OUT_YAML)],
            check=True,
        )
        # keymap-drawer writes CRLF on Windows; keep LF so local and CI output are byte-identical.
        OUT_SVG.write_bytes(OUT_SVG.read_bytes().replace(b"\r\n", b"\n"))
        print(f"wrote {OUT_SVG.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
