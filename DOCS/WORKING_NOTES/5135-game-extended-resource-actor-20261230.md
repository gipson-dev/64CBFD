# Extended resource actor initialization

[createExtendedResourceActor](../../conker/src/game/generated_15F680.c#L224)
sets the default float before clearing the other default-state fields.
The resource status byte is cleared before storing the resource and value.
IDO folds the boundary after the four resource slots and schedules the
trailing pointer clear separately. These changes retire 18 existing
guard sites without introducing new ones.

The raw function matches 222 of 256 words, with a 72-byte frame and
37 relocations. Run `python3 -B scripts/verify-extended-resource-actor.py`
after building. The [verifier](../../scripts/verify-extended-resource-actor.py)
checks the list head load in the taken branch, register assignments,
state copy loop and default path. It moves relocation bindings with the
instructions and checks all remaining rows against the raw and padded
objects. The linked slot at 0x1513264C and all 26 direct calls, including
their delay slots, matched the US image.

The private [resource acquisition replay](3340-game-shared-resource-acquisition-guarded-match-20261219.md)
compared the actual raw candidate and retail over 4,096 cases. Simulated
providers exercised actor and node allocation failures, load failure,
retention exceptions, optional state and cyclic list traversal. The
search found a match at link 99 and rejected link 100. Native 32-bit
builds matched 14 observations per case at -O0, -O2 and -O3. Controls
for the actor limit, list limit, retention and flag mask all diverged.

The other 30 compact functions, padded owner, 1,475 object hashes, ELF,
map, binary and progress matched the previous build. All 5,919 converted
functions matched with zero drift. The 67,108,864-byte US ROM retained
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
