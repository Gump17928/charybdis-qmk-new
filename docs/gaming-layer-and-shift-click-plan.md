# Plan: Shift+click (PowerToys FancyZones) and GAMING layer

Status: GAMING layer IMPLEMENTED in the `gump` keymap (see section 8). Shift+click: no change (option A).
Target keymap:
`keyboards/bastardkb/charybdis/4x6/keymaps/gump/` (QMK, RP2040, trackball on the right half).

## 1. Current state (what exists today)

Layers in [keymap.c](../keyboards/bastardkb/charybdis/4x6/keymaps/gump/keymap.c): `BASE(0) LOWER(1) RAISE(2) POINTER(3) ADJUST(4)`.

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
- Right half acts as the mouse by itself: mouse buttons on the right **home row**.
- Left half carries movement with WASD shifted one column toward the home position (ortholinear/dactyl fit).

### Design decisions (recommended)

**Layer index.** Add `LAYER_GAMING = 5` after `LAYER_ADJUST`. Higher layers win over lower ones, so
GAMING overrides POINTER. `DYNAMIC_KEYMAP_LAYER_COUNT` in `config.h` goes from 5 to 6 (only matters if VIA is turned on later).

**Toggle in and out (left hand only).**
- In: hold `LOWER` (left thumb) and tap a left-hand key on the LOWER layer = `TG(LAYER_GAMING)`.
  Proposed key: LOWER layer, bottom-left outer key (currently transparent).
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

### Draft layout (outputs per physical position; to be confirmed)

Left half (ESDF-style: finger-rest keys S/D/F physically output A/S/D, E physically outputs W):

```
        outer   P1     P2     P3     P4     P5
Row 1:  ESC     1      2      3      4      5
Row 2:  TAB     --     Q      W      E      R
Row 3:  LCTL    LSFT   A      S      D      F
Row 4:  ____    Z      X      C      V      B        (____ = transparent: base Shift, or TG when LOWER is held)
Thumbs: LCTL(top-left)  LOWER  SPACE  /  ALT  LCTL
```

- Movement: W on the key above middle finger, A under ring finger, S under middle, D under index.
- `LGUI` is removed from the left thumb (see above).

Right half (mouse by itself; trackball keeps working normally):

```
        P0     P1       P2       P3       P4       P5
Row 1:  --     --       --       --       --       --
Row 2:  --     WHEEL_UP BTN4     BTN5     DPI_MOD  --
Row 3:  --     BTN1     BTN2     BTN3     SNIPING  --      (home row mouse buttons)
Row 4:  --     WHEEL_DN DRGSCRL  --       --       --
Thumbs: ENTER (chat)  --   /  BACKSPACE
```

Keycodes: `MS_BTN1..MS_BTN5`, `MS_WHLU`, `MS_WHLD`, Argos keys `DPI_MOD`, `SNIPING`, `DRGSCRL`.
`--` means `XXXXXXX` (no-op) so a stray right-hand press cannot type into a game.

The exact button-to-finger mapping needs your input (see open questions).

## 4. Implementation steps (when approved)

1. `keymap.c`: add `LAYER_GAMING` to the enum; add the GAMING layer array; add `TG(LAYER_GAMING)` on the
   LOWER layer's bottom-left outer key; (option B) right thumb `KC_LSFT` on POINTER.
2. `config.h`: `DYNAMIC_KEYMAP_LAYER_COUNT 6`.
3. `rules.mk`: `NKRO_ENABLE = yes` (optional).
4. Commit and push; wait for the green run and the new release.
5. Flash **both halves** from that release.

## 5. Test checklist

- [ ] Hold `LOWER` + toggle key turns GAMING on; the same chord turns it off.
- [ ] GAMING stays on after releasing `LOWER`.
- [ ] Left half: ESDF-shifted WASD outputs correctly in a game or a key tester.
- [ ] No Windows key activation on the left thumb.
- [ ] Right-hand home row buttons click; wheel and DPI keys work; trackball moves normally.
- [ ] Right-hand letters do nothing in GAMING (except Enter and Backspace).
- [ ] Normal typing and the `F` pointer layer behave as before after toggling GAMING off.
- [ ] Shift + held click drags a window and shows FancyZones.
- [ ] Caps Lock still lights red (the Argos indicator) without breaking input.

## 6. Risks and rollback

- Accidental exit or entry: mitigated by the LOWER + key chord; easy to change.
- Fast edit-and-flash loop: each change needs CI and a reflash of both halves.
- Rollback: reflash the previous release's `.uf2` on both halves (keep old releases).

## 7. Open questions (need your answers before implementing)

1. Which mouse buttons and which fingers on the right home row (left, right, middle, side buttons)? Mirror your old mouse?
2. In GAMING, should every other right-half key be a no-op, or keep some (Enter, Backspace, number row)?
3. Left half: is the ESDF-style one-column shift right? Which extra keys do you need near WASD (Shift, Ctrl, Space, Tab, 1-5, R, F, G)?
4. Toggle: is "hold LOWER + tap bottom-left outer key" acceptable, or do you want a dedicated key?
5. FancyZones: try the PowerToys option C first, or go straight to option B?
6. Should the Windows key be disabled while GAMING is on?

## 8. Decisions and what was implemented

- Toggle: hold `LOWER` (left thumb) + top-right key of the LEFT half (the `5` position). On LOWER that
  key is now `TG(LAYER_GAMING)` (it replaced `F5` on the LOWER layer). On GAMING, left row 1 is
  transparent so the same chord switches it off.
- Left half: QWERTY shifted one column right (F->D, E->W, S->A, D->S). Row 1 (numbers) is NOT shifted,
  so the toggle chord works. The outer left column is a no-op; `T`, `G`, `B` moved to the right hand (see below).
- Right half: mouse plus a few keys. Home row `J K L ;` = `BTN1 BTN2 BTN3 SNIPING`; `U` wheel up; `M` wheel down;
  `I` `O` = `BTN4` `BTN5`; `P` = `DPI_MOD`; `,` = `DRGSCRL`. Top row `6 7 8 9 0`. Far-right column: `T` (row 2),
  `G` (row 3), `B` (row 4), the column shifted off the left half. Everything else is a no-op (Enter/Backspace/Raise too).
- Left thumbs: `GUI` is a no-op; `LOWER`, `SPACE`, `ALT`, `CTRL` unchanged.
- Shift+click for FancyZones: unchanged (option A).
- NKRO: not enabled (optional later).
