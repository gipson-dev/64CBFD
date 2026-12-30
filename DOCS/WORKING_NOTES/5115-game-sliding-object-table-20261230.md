# Sliding object and pivot lift jump tables

[updateSlidingObjectMotionAndSound](../../conker/src/game/sliding_object.c#L12)
(`func_1511B07C`) now emits all 296 instructions and 14 relocations directly.
[Note 4867](4867-game-sliding-object-20261229.md) recovered the register and
spill schedule. Its two remaining guards corrected the switch table address.

The 65 pivot lift entries previously occupied the first 0x104 bytes of the
shared pool. Compiling the unchanged sliding object body separately starts
its eight entries at offset zero. Make binds the main pool to
`jtbl_800A3004_game` and the sliding object pool to `jtbl_800A3198_game`.
The pivot lift (`func_15117F3C`) still uses 200 guards.

The build checks all eight sliding destinations and 14 angle destinations
against retail before padding. Run `python3 -B scripts/verify-sliding-object.py`
after the US build. It compares raw code and bindings to the fitted object,
then checks 648 cases in guest execution and at each of -O0, -O2 and -O3
in native C. The cases cover actor bytes, saved origins, phase transitions,
and calls to the action and sound helpers.

All 80 neighboring functions in the main unit retained their compiler output.
Only generated_142560.c.o changed among 1,475 production objects. Its
.rel.text, .symtab and .strtab sections changed order or indexing while
code, function locations and resolved relocation bindings stayed identical.
The ELF, binary, map and progress CSV matched the baseline. All 5,919 linked
functions matched without drift. The full 67,108,864-byte US ROM retained
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
