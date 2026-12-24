# Actor visibility without a distance guard - 2026-12-24

The actor visibility routine `func_150623F4` now compiles in [actor_visibility.c](../../conker/src/game/actor_visibility.c). The mixed game_83300 recipe compiles it once and supplies the result to the existing literal-object rule. Standalone object discovery excludes this source. The original C body and caller declaration are unchanged.

The 20000.0f view distance has bits 0x469C4000. Its old pool offset of 0xF8 needed a replacement of 0x1B4 against D_800994E0. The isolated pool starts at zero and binds directly to D_80099694. IDO emits the complete 190 words with the 104-byte frame. All 22 ordered relocations match after naming the literal. There are no word guards for this routine.

## Verification

- Tools commit e10ebc16 adds the raw object, literal and linked slot checks to `python3 -B -m unittest tools.tests.test_game_actor_view_gate`. All three tests passed. The guest oracle exercised 528 cases. Native checks passed at -O0, -O2 and -O3. Four intentional mutations failed as expected.
- `python3 -B scripts/verify-vertical-motion.py` passed 4,032 guest cases and the native checks on the finished ELF.
- The private link predicted the production ELF and map. Of 1,475 production objects, only game_83300.c.o changed. Its other 88 function bodies and bindings stayed identical. Differences in the object were confined to .text, .rel.text, .symtab and .strtab. The linked ELF, map, progress files, extracted image and 189,088 protected bytes stayed identical. The scoped follow-up Make found both targets current.
- All 5,916 converted functions match. Both the 63-stream comparison and final 67,108,864-byte US ROM passed [Note 4092](4092-direct-rom-streams-20261224.md). SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The ledger now contains 96,946 guards across 1,637 functions. Guard-free C reached 4,279 of 5,916 (72.33%). Game remains at 5,243 of 5,330. The retained assembly count is unchanged at 135.
