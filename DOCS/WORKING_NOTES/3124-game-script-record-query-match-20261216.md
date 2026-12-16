# 3124. Script record query on 2026-12-16

The US build matches all 159 words of `func_1509ED74` at `0x1509ED74` in
`conker/src/game/generated_CBDB0.c`. This replaces a zero-return placeholder.
The owner now has 16 of 17 exact slots. Its only remaining difference is
`func_1509E900`.

## Script interface

The interpreter in `func_150ADAF0` uses the table at `D_80088498`.
The entry for type 3 at `0x800884A0` points to the query. Its pointer at
ROM `0x22CF60` is the only aligned literal found in the scan. There are no
aligned direct JALs or tail jumps to the entry. The JALR at `0x150AE180`
passes the ID after stripping the type nibble in the delay slot, the command
from the second word and the original argument pointer. The lookup takes a
byte ID. A missing record returns zero.

| Commands | Meaning |
| --- | --- |
| 19–21 | Query the record mask, resolve an actor after stripping its type bits, or check all 25 actor slots for a marked ID match. |
| 22–25 | Read a flag, encode the first marked bit, read the flags byte or compare the outer value slots. |
| 26–32 | Read the word at offset 60, two status fields, three signed halfwords or a truncated float. |
| 33–34 | Read one of three slots as a word or a truncated float. An invalid index returns zero. |
| 35 | Test bit 2 of the byte at offset 115. |

`func_1509F47C` now keeps the result of `func_151149AC` as a record pointer.
Its compiled bytes and relocations stayed identical. The other 15 neighbors
also stayed identical. All four helpers match their complete retail slots.

## Evidence

- The raw compiler output matches 153 words after binding. Six checked
  changes expand the frame from 48 to 56 bytes and move the four accesses
  to the saved argument accordingly. Two relocation guards bind the switch
  to `jtbl_8009F43C_game` and remove the compact table offset. All 17 targets
  match. The five-entry sound table still binds to `jtbl_8009F480_game`.
  Three placeholder omissions were retired. All 57,718 unrelated rows were preserved.
- Independently assembled retail instructions and the padded object agreed
  across five link layouts. All 16 deliberate guard corruptions failed.
- `tools/tests/test_game_script_record_query.py` checks 352 cases through
  the original VM window. The raw and retail paths agreed on calls,
  arguments and results. The tests visited 23 VM words and 157 query words.
  Two duplicate constant loads at word indexes 120 and 141 are unreachable
  after branch-likely scheduling. Static comparison includes both.
- The same cases passed as 32-bit native C at `-O0` and `-O2` with undefined
  behavior traps. Seven deliberate instruction mutations were detected.
  Helper responses are controlled, including a synthetic negative first-bit
  result. Float cases are finite and representable after truncation. These
  checks cover the query and caller window only.
- The private and installed suites each passed 219 tests. Two additional
  historical replays for the first marked bit and record range sound lacked
  their archived `input-snapshot.json` files. Both setup errors remain in
  the private log and neither replay is counted. Both tool checks passed
  and 11,394 shared inputs were verified.
- The ordinary production build compiled one source. The other 1,454
  objects and 5,947 named functions stayed fixed. All 189,088 protected
  data bytes across 720 owners matched. The independent prediction covers
  the entire ELF with 449 changed code bytes and 16 changed metadata
  bytes. The metadata includes the size change and the reordered names
  `D_80099E3C` and `D_800AA29C`. Seven prediction controls failed as expected.
- The sampled host output contains empty stubs for the query, interpreter
  and four providers. The active host build's provenance remains unverified.
  No host files, Release artifacts or saves were changed.

The production ELF SHA-256 is `18d8b788758bbcd43169d7a6845980f7a2a1ca54843221231e59dab5f4740f9c`.
The private evidence bank SHA-256 is `150918bdd21e4b9754648267bd4b1c62d3d4b225a8cf35e898737deff393091d`.

## Progress and next steps

Total **5,088 / 5,527 (92.06%)**. Game **4,415 / 4,854 (90.96%)**.
Init and Debugger remain complete. There are 439 differences and zero address
drift. Another **163** exact matches reach 5,251.

- [x] Verify type 3 dispatch and all 17 record commands.
- [ ] Recover the 285-word `func_1509E900`. Check its five calls, especially
  the unmatched `func_150E4928`, and preserve both existing switch bindings.
- [ ] Resolve the incoming stack value used by `func_1508F9F4`. The earlier
  save in `func_1517ABB0` can occupy that word on one path. Indirect writes
  and the live value remain unverified. This updater receives no credit.
