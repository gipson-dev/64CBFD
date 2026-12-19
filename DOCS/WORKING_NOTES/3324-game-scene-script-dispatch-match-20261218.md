# 3324 — Scene script dispatch

The script interpreter `func_150ADAF0` selects the first entry in `D_800884D4` for type 1. Its indirect call at 0x150AE180 passes the masked identity, command and record to `func_1509C440`. The table pointer, caller and four helper functions match retail.

| Command | Behavior |
| --- | --- |
| 1 | Request a sequence using the current scene or a record override. A tagged key selects actor positioning. |
| 2 | Queue the one-based sequence and scene, set the pending flag and optionally set position. |
| 3 | Pass the hook and parameter from the record, with optional position or scene override. |
| 4 | Temporarily select scene 0x25 for the request and restore the saved scene. |
| 5 | Queue the sequence for scene 0x25 and optionally set position. |
| 6 | Set the byte at 0x800C3C9C. |

Commands 1, 3 and 4 return zero when blocked by `D_800C35EA` and one after submission. The other paths have no defined C status. Position arguments use signed low halfwords and a signed 16.16 heading.

IDO emitted 225 words and a 64-byte frame. With the table base resolved, 170 words match at the same offsets. The padder checks 22 entries for the dispatcher, including two relocation-only bindings. Retail schedules the byte store in a branch-likely delay slot, keeps a bypassed copy and fills the exit branch delay with a return-address reload. One inserted word restores that layout. A separate guard removes the 24-byte addend in `func_1509C7C8` because its bound symbol already points at the second table. All 12 jump destinations and both padded neighbors were checked. Five paired links agreed. Stale word and relocation probes both failed as intended.

Retail, raw and padded guest code agreed on 1,080 cases covering all six selectors, invalid commands, record lengths, blocked requests, tagged keys and signed coordinates. Helper doubles changed the scene during each call to exercise save and restore behavior. Native C at -O0 and -O2 reproduced all 19 outputs per case. The guest reached 223 of 226 words. Branch delays bypass words 51, 176 and 188. Gameplay remains unverified.

The isolated Make and production builds matched the independent prediction across 1,455 objects. All 5,947 other checked functions and 189,088 protected bytes were preserved. The regression suite passed 771 tests. ELF SHA-256 `a0b8d055f248b54723c0e4b54dc292c551062380ee9ef2c53df6c21498169e8b`.
