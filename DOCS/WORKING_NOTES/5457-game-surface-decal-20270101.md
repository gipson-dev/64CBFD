# Actor surface effect matches directly

Starting at 2de368865, [createActorSurfaceEffect](../../conker/src/game/generated_129EE0.c#L203)
(func_150FCFD4) emits all 336 words and 27 relocation sites directly.
The [command 42 caller](../../conker/src/game/generated_C9EC0.c#L339)
passes the resolved actor, slot 255 and context 1.

The first child is submitted after allocation succeeds. Only a ground
hit needs the second request. Moving that declaration inside the ground
test restores the lifetime constant and both 50-unit arguments to their
retail instruction positions. An IDO-only label keeps the compiler boundary
without the old jump. The 456-byte frame and the decal at sp+0x60 are
unchanged. All 15 scheduling guards were removed.

## Verification

Run python3 -B scripts/verify-surface-decal.py in the WSL project environment.
The [verifier](../../scripts/verify-surface-decal.py) compares the fresh raw
body and bindings with the fitted object, then checks the bound 1,344
bytes against both the linked ELF and US binary. It runs the existing
slot and mode 43 dispatch tests and 32 creator cases with deterministic
helpers. The cases vary the actor gate, ground result, allocation outcome,
slot and context. They check call order, stack restoration, child pointers,
the decal height, vertices and arguments.

The [SDK32 fixture](../../scripts/verify-surface-decal.c) passed 128 inputs
at each of O0, O2 and O3. Three separate O2 mutations to the lifetime,
vertical offset and width triggered the expected comparison failures.
The second sound handle remains unspecified as described in
[Note 3761](3761-game-surface-effect-creator-20261222.md). These tests
make no claim about gameplay, audio or hardware behavior.

All ten neighboring functions compiled unchanged. The private link reproduced
the ELF and binary. Targeted production Make preserved all 1,475 object
hashes, ELF, binary, map and progress CSV. All 5,919 linked routines matched.
The complete 67,108,864-byte US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
