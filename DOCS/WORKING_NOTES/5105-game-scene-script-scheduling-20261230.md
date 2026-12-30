# Game scene script scheduling

[dispatchSceneScript](../../conker/src/game/generated_C98F0.c#L17)
(`func_1509C440`) handles scene commands from the first entry in
D_800884D4. [Note 3324](3324-game-scene-script-dispatch-match-20261218.md)
covers the six commands and the indirect call at 0x150AE180.
Only commands 1, 3 and 4 return a status.

A folded jump at the end of command 2's three-field path preserves the
tagged-key call and alternate scene store. IDO now produces the original
branch-likely delay slot, bypassed store and return-address reload.
All 226 words come from the compiler, including the previously inserted
load. The 64-byte frame is unchanged. The raw switch table now points
directly to all six retail destinations, so the verifier no longer adds
four bytes to destinations after +0x2F4.

The remaining six guards at +0x240 and +0x24C through +0x25C schedule
the sequence argument load, scene lookup and pending-byte addresses.
The other 220 words match directly. The padder rejected stale words at
all six sites and stale input relocations at all three affected sites.

Run `python3 -B scripts/verify-query-switches.py` and
`python3 -B -m unittest tools.tests.test_game_scene_script_dispatch`.
The [verifier](../../scripts/verify-query-switches.py) checks the caller
instruction, table pointer and US image. The raw and linked programs
each pass 1,080 cases against the same 19-field output digest used by
the native -O0 and -O2 tests. The guest runs reach 223 of 226 words.
The helper doubles change the scene to exercise save and restore.
The neighboring selector and camera tests pass 4,765 and 3,840 cases.

Both neighbors retained their bytes and bindings. Private and production
links reproduced the baseline ELF. All 1,475 object hashes stayed
unchanged. The recount found 5,919 linked matches and zero drift.
The 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
