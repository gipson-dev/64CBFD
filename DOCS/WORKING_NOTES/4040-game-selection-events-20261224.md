# Selection event handlers match directly in C - 2026-12-24

Two Game callbacks now match without word guards. Each uses a shared return to keep the final store outside the return delay slot.

| Callback | Dispatcher | Registry | Words | Guards removed |
| --- | --- | --- | --- | --- |
| func_15158B3C | func_1516944C | Types 55 and 85, both banks | 37 | 10 |
| func_151BD21C | func_15147D1C | Slot 12 | 40 | 9 |

The selection callback names the first key on the clear path. The release callback uses the saved owner for command zero and reads the target directly during swaps. See [Note 558](558-game-two-entry-selection-event-callback-match-20260930.md) and [Note 745](745-game-owner-selector-event-handler-match-20261002.md) for the original interfaces.

## Verification

Run `python3 -B scripts/verify-selection-events.py` against the current sources.

- The 10,260 MIPS cases covered every command byte, four key combinations, independent tag matches and 20 overlapping events through the retail dispatchers. The generic release check in func_1516968C used a mismatched identity. Three 32-bit UBSan builds with strict aliasing disabled passed 12,288 native callback cases. No gameplay session was run.
- Each compact object gains one instruction before subsequent routines. Their text and relocation bindings remain intact after a four-byte shift. Both padded objects match production.
- Tools commit 56b053e8 pins the new selection body and complete owner text. The verifier accepted both historical and current objects with 22 literal relocations. It rejected separate single-byte mutations to code and literal data in each object.
- Make recompiled both owners. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,285 word guards across 1,713 functions and 4,202 guard-free functions (71.04% of 5,915).
