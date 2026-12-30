# Actor command speed conversion

[dispatchActorScriptCommand](../../conker/src/game/generated_C4DC0.c#L191)
(`func_15097A8C`) is the type-2 handler described in
[Note 3622](3622-game-actor-command-provider-match-20261221.md).
Command 0x3A converts one signed 16.16 operand and passes that speed twice.
Making speed local to the case and moving the existing padding declaration
preserves the 296-byte frame and all other spill offsets.

IDO emits 2,146 words instead of 2,144. It now supplies both COP1 delay
instructions and computes the crossing branch displacements directly.
The new compact object has 217 relocation sites. After accounting for the
former two insertions and branch displacements, only words 1266 through 1271
changed. The 234 remaining rows cover 233 register and scheduling differences
and one branch to the common success return. There are no insertions.

Run `python3 -B scripts/verify-actor-command.py` after the US build.
The verifier reproduces the guard list independently, checks both switch
tables and the callback, and exercises 12 signed speed inputs on each of
the raw and fitted MIPS bodies. The tools verifier also reproduced the
previous 345-row list from the archived compiler profile.

A private native replay compared the previous and current bodies across
1,450 cases at each of -O0, -O2 and -O3. All six traces matched byte for
byte. Negating the second speed changed the trace at each level. Calls
were simulated. These checks do not establish hardware or gameplay behavior.

The production rebuild preserved all 1,475 object hashes, the ELF, binary,
map and progress CSV. All 5,919 converted functions matched without drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
