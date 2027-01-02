# Actor event dispatch

Starting at 14e96fd78, func_15135480 now compiles directly to all 55
retail words with a 24-byte frame. Reuse the current ID local for the
XOR comparison result. Equal IDs give zero for every bit pattern. Both
assignments occur at the last use of that ID. The first path reloads
the mode before dispatch and the second only needs the comparison.
An unassigned XOR changed later temporary registers. Assignment preserves
the retail branch operands at +0x48 and +0xAC and all relocation bindings.

## Verification

Run python3 -B scripts/verify-game-matching-actor-event.py from the
repository root in the configured WSL environment. The check compares
raw and padded code and binds the dispatcher against the linked and
retail images. It models the three callbacks and checks arguments,
actor updates, event preservation and stack restoration for 6,912 cases.
The existing 5,120 handler cases and 1,024 SDK32 cases per profile passed.
A private native dispatcher harness also passed 6,912 cases and two
negative controls per profile at O0, O2 and O3. No hardware run.

The private object and link reproduced the object, ELF and binary.
Targeted Make preserved 1,475 object hashes, ELF, map, binary and progress
CSV. All 5,919 functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Guard counts, native names,
Debugger floats and assembly retention and decisions passed. Unrelated
pointer and integer warnings in game_161520.c remain.
