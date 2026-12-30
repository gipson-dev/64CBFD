# Dialogue window fade scheduling

[drawDialogueWindow](../../conker/src/game/generated_197C20.c#L168)
(`func_1516B6BC`) draws the shadow and foreground for descriptor 0x51.
The three shadow fades and foreground panel now explicitly select the low
byte after scaling opacity. The destination already stores an unsigned byte.
This lets IDO retain the retail branch layout and emit 778 of 1,135 words
directly, up from 674. The remaining 357 rows cover register allocation,
instruction order and the folded style bit test.

Tools commit `ee8d35e1` verifies the old and new compiler profiles separately.
The schedule tracks reaching definitions and moves relocations with the
instructions. Both profiles reproduce the same slot at US offset 0x198B6C.
Only this function changed in either compact renderer build. The padded
object, all 1,475 tracked build objects, ELF, map and progress stayed identical.

Run `python3 -B scripts/verify-dialogue-window.py` after the US build.
The replay passed 3,072 guest cases and 3,072 native cases at each of
`-O0` and `-O2`. The linked recount remains 5,919/5,919 with zero drift.
`scripts/verify-us-rom.py` verified all 67,108,864 bytes against the US
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
No gameplay or PC-port behavior change is claimed.
