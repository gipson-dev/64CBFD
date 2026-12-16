# 3125. Script record update on 2026-12-16

`func_1509E900` now matches all **285 words** in the US build, replacing the
last placeholder in `conker/src/game/generated_CBDB0.c`. All 17 functions in
that file match. The 64-byte frame, all 19 switch destinations and all five
calls have their original offsets.

## Calling convention and commands

The interpreter in `func_150ADAF0` selects the third entry of
`D_800884D4` for type 3. The aligned pointer at ROM `0x22CF9C` maps to
`0x800884DC`. No direct entry JAL or tail jump was found. At `0x150AE180`,
the interpreter calls through the pointer. The delay slot strips the type
nibble from the ID. The remaining arguments are the command and the
original argument array. A missing record returns zero.

| Command | Operation for a valid record | Return |
| --- | --- | --- |
| 0–1 | Clear or set offset 0x6E. Clearing also sets the low nibble at 0x6F if the primary field is present. | 1 |
| 2 | Update signed halfword coordinates at 0x10, 0x12 and 0x14. | 1 |
| 3–4 | Set the three shared slots as scaled floats or integer words. | 1 |
| 5–8 | Update the word at 0x3C, status bits or the upper halfword and first slot. | 1 |
| 9 | Pass the record to `func_150E4928`. | 0 |
| 10–11 | Select a 12-byte preset or forward two arguments and the record ID. | 0 |
| 12 | Resolve a point, truncate its coordinates and add the Y offset. | 1 |
| 13–18 | Apply a bit mask, update three other vectors or set a halfword or byte. | 0 |

The integer triple commands skip each component equal to `0x7FFFFFFF`.
Command 3 compares after converting to single precision, so nearby integers
can round to the same sentinel as `0x78000000`. The test includes inputs on
both sides of that rounding boundary. The order of the cases follows the
compiled code. Command 12 appears between commands 2 and 3.

## Missing point behavior

`func_15086D48` returns 255 on failure. The dispatcher compares against
−1 and therefore still calls `func_15086CBC` with 255. If that index
is outside the table, the helper returns zero without writing its three
outputs. Retail consumes the prior words at SP+0x38, SP+0x34 and SP+0x30.

The IDO path preserves the retail behavior. The VM fixture runs both
original point helpers with two nodes and six distinct sets of prior stack
values. The six missing-key outcomes differ as expected. The GNU C path
returns 1 on a failed coordinate read and leaves the old coordinates intact.
This is a deliberate native fallback. No portable C behavior is asserted
for unwritten stack data. An in-range index of 255 can still succeed.

## Verification

- The compiler produces all 285 words, with 282 matching directly after
  binding. Three checked changes move the scale setup to the branch delay
  slot and use the shared next-argument load. Two relocation guards bind
  the table to `jtbl_8009F3F0_game` after the existing sound and query
  tables. All 57,726 prior ledger rows are unchanged. Ten corruptions were
  rejected. The padded and independently assembled versions agreed in
  five link layouts.
- `tools/tests/test_game_script_record_update.py` covers 552 cases across
  all 19 commands, default paths, missing IDs, preset selection, flags,
  sentinel values and point lookups. The raw and retail executions agreed
  on calls, return values and memory. The tests visited 23 VM words and
  284 dispatcher words. A duplicate byte load at `0x1509EB6C` is unreachable.
  Static comparison covers it. The guest checks rejected nine mutations.
- Both native builds passed the same inputs at `-O0` and `-O2` with
  undefined behavior traps and the documented fallback. The private and
  installed suites each passed 222 tests. The two historical replays with
  absent snapshots described in Note 3124 remain outside this count.
  Both tool checks passed and 11,395 shared files were fingerprinted.
- Production compiled one source. The complete predicted ELF and reference
  link match the installed image. All 805 changed bytes are accounted
  for by 803 bytes in the function and 2 bytes in its symbol size.
  No symbol permutations occurred. All 1,454 other objects, 5,947 other
  named functions and 189,088 protected data bytes remained unchanged.
- The tests exercise the original point helpers. They control the record
  lookup, effect and forwarding responses. The record pointer passed at
  `0x1509EBAC` and the ignored result are verified. The effect itself
  remains a stub in `generated_111670.c` and receives no matching credit.
  The sampled host output still has empty stubs for all seven names.
  Active host provenance and gameplay behavior remain unverified. No host
  files, Release builds or saves were changed.

The production ELF SHA-256 is `f2c6d5a2e3cfd2b7dc586cf966de4c9a07310147411826c04e91a48bae628af6`.
The private evidence bank SHA-256 is `58122cca554a9d76b9fe4d825270418a0e602c2290199b67e231b9953a9ac12d`.

## Progress and next steps

Total **5,089 / 5,527 (92.08%)**. Game **4,416 / 4,854 (90.98%)**.
There are 438 differences and zero address drift. **162 more** matches
reach 5,251. Init and Debugger remain complete.

- [x] Verify the update dispatcher and both earlier switches in this file.
- [ ] Recover `func_150E4928`. Check triangle selection, the incoming
  triangle pointer slot and the seven-argument call to `func_150E4550`.
- [ ] Keep the unrelated `func_1508F9F4` stack investigation open.
