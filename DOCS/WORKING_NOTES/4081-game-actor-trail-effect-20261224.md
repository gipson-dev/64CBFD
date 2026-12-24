# Actor trail callback matches without guards - 2026-12-24

[func_15194794](../../conker/src/game/actor_trail_effect.c) sets up the trail and owner record, then reads the source actor's type. Types 0 through 4 dispatch the additional effect. Both [callers](../../conker/src/game_981E0.c) supply two actor pointers. The unused context receives a local byte address from `func_15074E80` and a forwarded byte pointer from `func_150750C4`. The new declaration uses `void *` for that argument.

Compiling the callback separately anchors its five jump entries at `jtbl_800A82BC_game`. The complete 31-word function remains in the original object with a 32-byte frame. Its two table guards were removed. Five expected compiler offsets in the three following switch functions decreased by 20 bytes. Their replacement words and bindings stayed unchanged.

## Verification

- [verify-actor-trail-effect.py](../../scripts/verify-actor-trail-effect.py) checks the compact and padded body, ordered relocations, table entries, both caller slots and call instructions. All 31 words were exercised across 2,048 guest cases with the connected descriptor. Native SDK32 tests used controlled helpers to test 1,024 combinations of actor type and setup mutations per profile at -O0, -O2 and -O3. Gameplay and hardware were outside this check.
- Three IDO invocations rebuilt the caller and callback units. The caller object was byte-identical. The callback object's symbol ordering and relocation indices changed, with identical text, symbol identities and ordered relocation bindings. The complete ELF matched the baseline and private prediction. All 1,475 objects were audited. Map, binaries, progress files and 189,088 protected Game data bytes were unchanged. The follow-up dry run was current.
- The 541-slot inventory retains 136 assembly functions. All 5,915 linked C functions matched. The complete 67,108,864-byte US ROM matched directly and by SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 96,999 guards across 1,654 functions.
