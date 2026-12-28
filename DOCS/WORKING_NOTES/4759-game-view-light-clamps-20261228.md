# Game view light - 2026-12-28

[updateScriptedViewLight](../../conker/src/game/generated_1199D0.c#L207)
(func_150ECC70) replaces the two nested ternaries from
[Note 2634](2634-game-view-light-script-guarded-byte-match-20261122.md)
with the two signed comparisons for each output. The script supplies one
signed value. Range saturates at 900 and 1190. Radius uses the arithmetic
right shift of the original value and saturates at 180 and 231. Taking the
half after clamping range would force every radius to 231.

## Guard accounting

The two clamps and their five-argument submission now compile directly.
All 28 old rows were removed. Five new rows handle the branch around the
disabled path, for a net reduction of 23. The compiler emits 339 words with
a 56-byte frame. Three earlier branches cross the two-word expansion.
At raw offsets 0x24C and 0x250 the compiler branches and stores 220.0f in
the delay slot. Retail has a nop, the same store, a branch and a preload
of the 6.0f smoothing constant in its delay slot. Each of the last two rows
inserts one word. The linked body is 341 words with three trailing zero
words. The verifier checks all 76 relocation sites after that shift.
This remains a guarded function.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-view-light-clamps.py`.
The raw and retail MIPS streams passed 664 behavior cases, 80 dispatcher
cases through table entry 17, 960 provider cases and 158 access fault
pairs. The 32-bit native harness uses the current variadic submission ABI.
It passed 376 cases each at -O0, -O2 and -O3 and rejected five mutations.
These tests do not cover live gameplay or hardware.

All six neighboring functions kept their raw bytes and relocation bindings.
The native inventory verified 829 names. Both independent and production
links reproduced the previous ELF, with all 1,475 object hashes, 20,292
symbols, map, binary, progress CSV and Make plan unchanged. All 5,919 linked
functions match without drift. The assembly inventory retained 132 entries.
The complete 67,108,864-byte US ROM matched SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
