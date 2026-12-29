# Game frame timing

[updateFrameTiming](../../conker/src/game_45B80.c#L615) (func_15019F20)
tests the global divider and uses the cached byte for the rate calculations.
IDO emits one byte load. The snapshot store targets a separate global.
The routine retains its 24-byte frame, 191 words and one alignment word.
Nine former guard sites now match directly. Words 60 and 83 need guards,
so the count falls from 144 to 137. The linked image retains the original
total multiplier in the remainder expression and signed modulo 30.

Run `python3 scripts/verify-frame-timing.py` in WSL after linking. The
verifier checks fresh compiler output, guard words and bindings, the fitted
slot and the full 1,104-byte timing region. All 3,430 fixtures at both
stack phases agreed with retail on global access order, memory, callback
calls and observations. Five raw instruction positions were unvisited.
The caller test relinks and checks 53 words and executes the three-word
call sequence for 180 cases. Native 32-bit -O0 and -O2 runs passed 3,430
cases each under UBSan. All ten negative controls were detected. Earlier
history-index load variants changed memory access order and were excluded.

The private object and ELF matched the baseline. Production Make preserved
all 1,475 object hashes, the ELF, map, linked binary and progress CSV.
All 5,919 converted routines match. The independent US ROM check passed
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The assembly retention audit and Debugger float regression also passed.
No host-port or gameplay change was tested.
