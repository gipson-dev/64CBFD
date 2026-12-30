# Game text window measurement

[func_1516A7B0](../../conker/src/game/generated_197C20.c#L59) looks up each
line of a text request before measuring the largest width and height.
Keep the line pointer in a local between lookup and measurement.
The [command text caller](../../conker/src/game/generated_AD9B0.c#L196)
continues to supply the direct request in argument five.

## Stack and scheduling

Both IDO profiles emit the same six changes at zero-based words 90,
91, 93, 94, 102 and 104. The three output addresses are now at stack
offsets 0x40, 0x3C and 0x38. The frame remains 88 bytes. All 15
relocations are unchanged. Of 176 instructions, 173 now match directly.
The three remaining guards move the bank comparison past the direct
request branch. Removing the jump to the common selection code changed
the bank lookup schedule, so that jump remains.

## Verification

The [text window tests](../../tools/tests/test_game_text_window.py) now
extract the constructor through its own closing brace. The native checks
follow the guest offsets for initialized, state and text alpha. The raw
candidate and retail replay each covered all 176 words across 120 cases.
The native checks passed 120 cases at each of -O0, -O2 and -O3 and
rejected all six negative controls. The helpers are simulated.

Each compiler profile preserved the other 11 functions and literal pool.
The private padded object and ELF matched baseline. Focused Make preserved
all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919
converted functions matched with zero address drift. The 67,108,864-byte
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
