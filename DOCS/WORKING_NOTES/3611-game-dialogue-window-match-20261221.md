# 3611. Dialogue window renderer, 2026-12-21

`func_1516B6BC` in `conker/src/game/generated_197C20.c` now draws a dialogue window and passes its lines to `func_1516C934`. The US production build matches the 1,135 words at ROM offsets `[0x198B6C, 0x199D28)`.

## Caller and behavior

The draw callback in descriptor 0x51 is at `D_8008B4A8 + 0x51 * 0x34 + 8`. The ROM word at 0x230FE4 points to this renderer. The descriptor starts with the update routine `func_1516AA70`. The dispatcher `func_151674F8` passes the current display list, node and signed 16-bit view. The renderer ignores the view.

The initialization byte at +0x0E and global opacity gate both short-circuit drawing. The window state at +0x15 controls the initial pointer position. The renderer draws a shadow, sets the request tint or dark style, draws the foreground and delegates text. Each capacity check can return the original display-list cursor while preserving earlier stores. The caller's own list checks still apply.

## Match and verification

* Unadjusted IDO emits 1,135 words, a 152-byte frame and 29 calls. With normal bindings, 674 words match directly. The 461 guarded rows cover temporary allocation, scheduling, branch displacements and folding a shift and mask into the bit-3 test. No inserted or omitted words. This is a guarded match.
* The schedule moves each relocation with its instruction and checks reaching definitions across delayed branches. Its input checks rejected 1,135 single-word mutations and 153 individual missing relocation records.
* The compact and scheduled MIPS replays agreed with retail on 3,072 inputs. The 32-bit x86 replay at both -O0 and -O2 matched 2,494,700 output bytes per build with undefined-behavior traps enabled. MIPS ran the original trigonometry routines. Native replay checked the arguments and used the recorded results. Sprite and text callbacks were simulated. This does not verify gameplay or hardware rendering.
* All 11 neighboring functions retained their payloads and relocations. Both Make profiles reproduced the selected object. The independent image prediction, isolated link, Make mirror and production ELF agree at SHA-256 `ac8e4a6da1a209f9acf86911bb4e9061a5995dd52529f5817dbcb34dc1809812`. All 5,914 other sized functions and 189,088 protected bytes across 720 owners were preserved.
* Production recount gives 5,496 / 5,510 (99.75%) overall and 4,823 / 4,837 (99.71%) in Game. Fourteen remain, all in Game, with zero address drift.

## Replay

Run from the checkout root with a built US image, MIPS toolchain, Unicorn and a 32-bit x86 compiler. Supply the unpadded default IDO object from the first compiler recipe for this slice to the guest check. The second compiler recipe is for the constructor.

```sh
python3 -m tools.experiments.game_window_1516b6bc_guest "$COMPACT_OBJECT" --ledger
python3 -m tools.experiments.game_window_1516b6bc_native conker/src/game/generated_197C20.c
```

Tools commit `095bc16c`. The next remaining function by word difference count is `func_1505F298`.
