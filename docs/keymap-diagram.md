# Keymap diagram (auto-generated SVG)

The `gump` keymap is drawn as an SVG, one layer per section, straight from `keymap.c`. It is refreshed
automatically on every push, and you can also generate it by hand.

View it from any computer (GitHub renders SVGs in the browser):
<https://github.com/Gump17928/charybdis-qmk-new/blob/main/docs/keymap/gump_keymap.svg>

## How it works

```
keymap.c --(tools/draw_keymap.py)--> docs/keymap/gump_keymap.yaml --(keymap-drawer)--> docs/keymap/gump_keymap.svg
```

1. `tools/draw_keymap.py` reads the `LAYOUT(...)` tables in `keymap.c` and writes a YAML description of every layer.
   It turns keycodes into short labels (`KC_LSFT` -> `Shift`), marks hold/layer keys (`MO`, `LT`, `TG`), and shows
   transparent keys as a triangle.
2. [keymap-drawer](https://github.com/caksoylar/keymap-drawer) draws the YAML as an SVG using the key positions in
   `tools/charybdis_4x6_layout.json` and the style in `tools/keymap_drawer_config.yaml`.

The script is written for this keymap's format. QMK's own `c2json` converter is the usual input for keymap-drawer,
but it is likely to struggle with the module keycodes and `#define`s used here, so it is not used.

## Automatic updates (GitHub Action)

`.github/workflows/draw_keymap.yml` runs when you push changes to `keymap.c`, anything in `tools/`, or the workflow
itself (or manually from the Actions tab: "Draw keymap" -> "Run workflow"). It regenerates the files and, if they
changed, commits `docs/keymap/` as `github-actions[bot]` with the message `Update keymap drawing [skip ci]`.

- The bot's commit does not start a firmware build (it is made with the default token and marked `[skip ci]`).
- After the bot commits, your local copy is one commit behind. Run `git pull` before your next push.
- If the job fails to push, check Settings -> Actions -> General -> Workflow permissions (it needs write access) and
  that the `main` branch has no rule blocking the bot.

## Running it by hand (Windows PowerShell)

One-time setup. The shared virtual environment lives at the workspace root, outside any git repo, so every keyboard
folder can use it. Use Python 3.12 (the version this was set up and tested with).

```powershell
cd C:\GIT_REPOS\Keyboards
py -3.12 -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r charybdis-qmk-new\tools\requirements.txt
```

Each time you want to regenerate:

```powershell
cd C:\GIT_REPOS\Keyboards
.\.venv\Scripts\python.exe charybdis-qmk-new\tools\draw_keymap.py
```

Add `--no-draw` to write only the YAML. A deprecation warning from keymap-drawer (`parse_obj`) is harmless.

Then publish it (or just push your `keymap.c` change and let the Action do this):

```powershell
cd C:\GIT_REPOS\Keyboards\charybdis-qmk-new
git add docs/keymap
git commit -m "Update keymap drawing"
git push origin main
```

Local and Action output should be identical: the script writes LF line endings and `.gitattributes` enforces them
for `docs/keymap/`.

## Files

| File | Purpose |
|---|---|
| `tools/draw_keymap.py` | Reads `keymap.c`, writes the YAML, runs keymap-drawer |
| `tools/requirements.txt` | Pinned `keymap-drawer` and `PyYAML` versions |
| `tools/charybdis_4x6_layout.json` | Physical key positions (same order as the `LAYOUT()` arguments) |
| `tools/keymap_drawer_config.yaml` | Appearance (columns, dark mode, key size, footer) |
| `.github/workflows/draw_keymap.yml` | Regenerates and commits the diagram on push |
| `docs/keymap/gump_keymap.yaml` / `.svg` | Generated output, do not edit by hand |

## Customizing

- **Labels:** edit the `SIMPLE` table in `draw_keymap.py`. The script prints `keycodes without a friendly label` for
  anything it does not know; those are drawn with their raw name until you add them.
- **Look:** edit `tools/keymap_drawer_config.yaml`. `n_columns: 1` stacks the layers in one column. Other options are in
  keymap-drawer's `CONFIGURATION.md`.
- **New layer:** add it to the `enum charybdis_keymap_layers` and add a `[LAYER_NAME] = LAYOUT(...)` table in `keymap.c`.
  It appears automatically; the title comes from the enum name (`LAYER_POINTER_R` -> `Pointer R`).
- **Different keyboard or keymap path:** change the path constants at the top of `draw_keymap.py` and supply a matching
  layout JSON and `ROW_SIZES`.
- **Versions:** the packages are pinned in `tools/requirements.txt`, and the workflow pins the Python version and action
  versions. Change them deliberately, like the firmware build pins.

## Troubleshooting

| Problem | Fix |
|---|---|
| `LAYER_X has N keys, expected 56` | A `LAYOUT()` table has the wrong number of keys; count the entries in that layer |
| `ModuleNotFoundError` for yaml or keymap_drawer | Run with `.\.venv\Scripts\python.exe`, not the system Python |
| Install fails on a very new Python | Create the venv with `py -3.12` |
| Diagram did not update after a push | Check the Actions tab for the "Draw keymap" run; only the paths listed above trigger it |
| `git push` rejected after the bot committed | `git pull --rebase`, then push again |
