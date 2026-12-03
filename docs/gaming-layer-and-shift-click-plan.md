# Plan: Shift+click (PowerToys FancyZones) and GAMING layer

Status: GAMING layer is built in the `gump` keymap (final layout in section 3, decisions in section 8,
how to publish it in section 9). Shift+click: no change (option A).
Target keymap:
`keyboards/bastardkb/charybdis/4x6/keymaps/gump/` (QMK, RP2040, trackball on the right half).

## 1. State before GAMING was added

Layers in [keymap.c](../keyboards/bastardkb/charybdis/4x6/keymaps/gump/keymap.c): `BASE(0) LOWER(1) RAISE(2) POINTER(3) ADJUST(4)`, plus `GAMING(5)` added afterwards.

- Pointer layer is entered by **holding `F`** (`PT_F` = `LT(LAYER_POINTER, KC_F)`, left index finger).
- On the pointer layer:
  - Left thumb cluster: `MS_BTN2`, `MS_BTN1`, `MS_BTN3` (the three mouse buttons).
  - Left home row: `GUI`, `ALT`, `CTRL`, `SHIFT` on the A, S, D, F-adjacent keys. **Shift is on the `D` position.**
  - Right home row: `J` = `RSHIFT`, `K` = `RCTRL`, `L` = `RALT`, `;` = `RGUI`.
  - Right thumb cluster: unused (`XXXXXXX`).
- Auto mouse layer is off by default (managed by the Argos module).
- Build is pinned (QMK ref, workflows, modules). Both halves must be flashed from the same release.

## 2. Part 1: Shift + click-and-hold for FancyZones

### Answer: yes, it works today, with an awkward chord

FancyZones lets you hold Shift while dragging a window to show the zones. Keyboard mods and mouse
buttons are separate in QMK, so Shift + held click works.

Current way to do it:

1. Hold `F` (pointer layer on).
2. Hold left-thumb `MS_BTN1` (click and hold) and move the ball with the right hand.
3. Press `D` (Shift on the pointer layer) or `J` (right-hand Shift) while dragging.

Caveat: keep `F` held until you release the mouse button. If the layer drops first, the button
release can be resolved on the wrong layer and the click can stick.

### Options to make it nicer (pick one)

| Option | Change | Pros | Cons |
|---|---|---|---|
| A. Do nothing | none | already works | three-finger left-hand chord |
| B. Right-thumb Shift on pointer layer | put `KC_LSFT` on a right thumb key of POINTER | Shift from the right hand while the ball is in use | needs a free right thumb key (they are unused on POINTER) |
| C. PowerToys setting | enable FancyZones "use a non-primary mouse button to toggle zone activation" | no keyboard Shift needed: hold left click, tap right click (`MS_BTN2`) | depends on your PowerToys version having this option; verify the exact setting name |

Recommendation: try A for a few days, then B if it bothers you. C is the lowest-effort fix and needs
no firmware change, so test it first.

### Files touched for option B
- [keymap.c](../keyboards/bastardkb/charybdis/4x6/keymaps/gump/keymap.c): `LAYER_POINTER` right thumb row only.

## 3. Part 2: GAMING layer

### Goals (as I understand them)
- Toggle GAMING on and off using the **left hand only**. It stays on until toggled off.
- Right half acts as the mouse by itself: mouse buttons on the right **bottom row**, leaving the home row free so the hand can move.
- Left half carries movement with WASD shifted one column toward the home position (ortholinear/dactyl fit).

### Design decisions (recommended)

**Layer index.** Add `LAYER_GAMING = 5` after `LAYER_ADJUST`. Higher layers win over lower ones, so
GAMING overrides POINTER. `DYNAMIC_KEYMAP_LAYER_COUNT` in `config.h` goes from 5 to 6 (only matters if VIA is turned on later).

**Toggle in and out (left hand only).**
- In: hold `LOWER` (left thumb) and tap a left-hand key on the LOWER layer = `TG(LAYER_GAMING)`.
  The key is the top-right key of the left half (the `5` position) on the LOWER layer.
- Out: on GAMING, leave that same position transparent (`_______`) and keep the `LOWER` thumb key.
  Holding `LOWER` and tapping the same key toggles GAMING off. This avoids a lone exit key that can
  be hit by accident mid-game.
- Alternative: a dedicated key (more convenient, easier to hit by accident) or a QMK combo.

**No tap-hold keys in GAMING.** `PT_F` is not in the GAMING layer, so there is no tap/hold delay on
any game key.

**Keep Windows key out of the way.** Do not put `KC_LGUI` on GAMING (replace with `KC_LCTL` or a
no-op). Optional: `GU_TOGG` to disable the GUI key while gaming.

**Rollover.** QMK defaults to 6-key rollover over USB. Most games are fine, but adding
`NKRO_ENABLE = yes` to the gump `rules.mk` is cheap. `NK_TOGG` can toggle it if a KVM/BIOS dislikes it.

**RGB.** The Argos module assigns a default color per layer, so layer 5 should light up with its own
color. Cosmetic, verify after flashing.

### Layout (as built; outputs per physical position)

Left half (QWERTY shifted one column right: the physical F key outputs D, E outputs W, S outputs A, D outputs S):

```
        P0(outer) P1     P2     P3     P4     P5(inner)
Row 1:  ____      1      2      3      4      ____    (P0 and P5 transparent; P5 shows TG while LOWER is held)
Row 2:  --        ESC    Q      W      E      R
Row 3:  --        TAB    A      S      D      F
Row 4:  --        LSFT   Z      X      C      V
Thumbs: --  LOWER  SPACE  /  ALT  CTRL
```

The left top-right key (P5, row 1) MUST stay transparent (`_______`). If it is set to a real key such
as `KC_5`, it shadows the LOWER layer's `TG(LAYER_GAMING)` and GAMING can no longer be switched off
with the keyboard (unplugging resets it).

- Movement: W on the key above middle finger, A under ring finger, S under middle, D under index.
- `LGUI` is removed from the left thumb (see above).

Right half (mouse plus a few keys; trackball keeps working normally):

```
        P0(inner) P1       P2       P3       P4       P5(outer)
Row 1:  6         7        8        9        0        --
Row 2:  T         --       WHEEL_UP WHEEL_DN DPI_MOD  --
Row 3:  G         --       --       --       --       --      (home row left empty on purpose)
Row 4:  B         BTN1     BTN2     BTN3     BTN4     BTN5    (mouse buttons, bottom row)
Thumbs: all no-op (the right thumb stays on the trackball)
```

Keycodes: `MS_BTN1..MS_BTN5`, `MS_WHLU`, `MS_WHLD`, Argos key `DPI_MOD`.
`--` means `XXXXXXX` (no-op) so a stray right-hand press cannot type into a game.

Finger layout on the bottom row: index = `BTN1` (left click), middle = `BTN2` (right click), ring = `BTN3`
(middle click, ping), pinky = `BTN4` and `BTN5` (side buttons, e.g. voice chat). Wheel up/down sit on row 2 above
`BTN2`/`BTN3`. Drag-scroll and sniping are not on GAMING.

To change a mapping, edit the `LAYER_GAMING` array in keymap.c.

## 4. Files changed

1. `keymap.c`: `LAYER_GAMING` in the enum; the GAMING layer array; `TG(LAYER_GAMING)` on the LOWER layer's
   top-right-of-left-half key (replacing `F5`).
2. `config.h`: `DYNAMIC_KEYMAP_LAYER_COUNT 6` (only used if VIA is enabled).
3. `rules.mk`: unchanged (NKRO not enabled).

## 5. Test checklist

- [ ] Hold `LOWER` + the top-right key of the left half (the `5`) turns GAMING on; the same chord turns it off.
- [ ] GAMING stays on after releasing `LOWER`.
- [ ] Left half: shifted WASD outputs correctly in a game or a key tester.
- [ ] No Windows key activation on the left thumb.
- [ ] Right-hand bottom-row buttons click (`BTN1`-`BTN5`); wheel keys on row 2 and the DPI key work; trackball moves normally.
- [ ] Right half: `6`-`0` and inner-column `T`/`G`/`B` type; every other right-hand key does nothing.
- [ ] Normal typing and the `F` pointer layer behave as before after toggling GAMING off.
- [ ] Shift + held click drags a window and shows FancyZones.
- [ ] Caps Lock still lights red (the Argos indicator) without breaking input.

## 6. Risks and rollback

- Accidental exit or entry: mitigated by the LOWER + key chord; easy to change.
- Fast edit-and-flash loop: each change needs CI and a reflash of both halves.
- Rollback: reflash the previous release's `.uf2` on both halves (keep old releases).

## 7. Questions that were answered

1. Mouse buttons: originally the home row `J K L`; moved to the bottom row (see section 8).
2. Other right-half keys: no-op, except `6`-`0` and `T`/`G`/`B`.
3. Left half: same QWERTY layout shifted one column right.
4. Toggle: `LOWER` + top-right key of the left half; no dedicated key.
5. FancyZones: no change for now.
6. Windows key disabled in GAMING.

## 8. Decisions and what was implemented

- Toggle: hold `LOWER` (left thumb) + top-right key of the LEFT half (the `5` position). On LOWER that
  key is now `TG(LAYER_GAMING)` (it replaced `F5` on the LOWER layer). On GAMING, left row 1 is
  transparent so the same chord switches it off.
- Left half: QWERTY shifted one column right (F->D, E->W, S->A, D->S). Row 1 (numbers) is NOT shifted,
  so the toggle chord works; its top-right key (the `5`) is transparent on purpose. The outer left column is a no-op.
- Right half: mouse buttons on the bottom row `M , . / (outer)` = `BTN1 BTN2 BTN3 BTN4 BTN5`; the home row is empty so the
  hand has room to move. The right thumb stays on the ball, so right thumb keys are no-ops. `WHEEL_UP`/`WHEEL_DN` are on row 2
  (directly above `BTN2`/`BTN3`); `P` = `DPI_MOD`.
  Top row `6 7 8 9 0`. Inner column: `T` (row 2), `G` (row 3), `B` (row 4). Everything else is a no-op. Drag-scroll and sniping
  were removed from GAMING.
- Left thumbs: `GUI` is a no-op; `LOWER`, `SPACE`, `ALT`, `CTRL` unchanged.
- Shift+click for FancyZones: unchanged (option A).
- NKRO: not enabled (optional later).

## 9. Publishing the change yourself

From the repo root (`charybdis-qmk-new`), after reviewing the diff:

```powershell
git status
git diff
git add keyboards/bastardkb/charybdis/4x6/keymaps/gump docs/gaming-layer-and-shift-click-plan.md
git commit -m "gump: GAMING layer"
git push origin main
```

Then:

1. Open the repo's Actions tab and wait for the run on your commit to finish green.
2. Open the newest release and download `bastardkb_charybdis_4x6_splinktegrated_rev1_gump.uf2`.
3. Double-tap reset on each half and flash **both halves** with that same file.
4. Run the checklist in section 5.

PowerShell may print git's progress lines as an error and show exit code 1 even when the push worked.
Confirm with `git status -sb` (should say `main...origin/main` with no ahead/behind).

## 10. Right-hand pointer layer (hold `;`)

For one-handed mouse use. Hold `;` (`PT_SCLN` = `LT(LAYER_POINTER_R, KC_SCLN)`); tap still types `;`.
The existing left-hand pointer layer (hold `F`) is unchanged. `LAYER_POINTER_R` is layer 6 (after GAMING).

Left half: transparent (typing, Shift, Ctrl still work), except the left thumb cluster, which keeps the same
buttons as the `F` pointer layer: `BTN2 BTN1 BTN3` / `-- BTN2`.

Right half (P0 inner to P5 outer):

```
        P0       P1       P2       P3       P4       P5
Row 1:  --       --       --       --       --       --
Row 2:  DPI_MOD  PBRIGHT  BTN4     BTN5     S_D_MOD  --
Row 3:  --       BTN1     BTN2     BTN3     ____     --      (____ = ; layer-tap key, keep transparent)
Row 4:  SNIPING  DRGSCRL  CURSOR   PZOOM    PVOLUME  PTABS
Thumbs: all no-op
```

- Permissive hold also applies to `;`: pressing `;`, tapping another key, then releasing `;` within the tapping
  term counts as a hold. Fast rolls into `;` still type `;`.
- Layer count in `config.h` is now 7 (only used if VIA is enabled).
- The `F` pointer layer keeps its Argos auto-sniping behavior if that is enabled; layer 6 does not get it
  (the module keys this to the auto-mouse layer, layer 3).
- `PT_SCLN` is not used on GAMING or LOWER/RAISE (those layers define their own `;` position).

Test checklist:

- [ ] Tap `;` types `;`; holding `;` with the right pinky activates the layer (RGB layer color changes).
- [ ] `J K L` click left/right/middle; `H`/`'` do nothing; `BTN4`/`BTN5` on `I`/`O`.
- [ ] Left thumb buttons still click while the right-hand layer is held.
- [ ] Bottom-row keys switch the ball modes (sniping, drag-scroll, cursor, zoom, volume, tabs) only while held.
- [ ] Releasing `;` returns the ball to normal speed and cursor mode.
- [ ] Typing `;` in normal text (code, rolls like `l;`) behaves as before.
