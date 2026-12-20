# Title input and dispatch candidate

Tools commit `dabe1a5d` contains the experimental C and a repeatable comparison. Production remains at 5,446 / 5,512. The production owner, word ledger and README totals are unchanged.

## Entry and behavior

`func_151E51EC` selects `D_8008FDEC[3]` at ROM 0x2348B8. The test executes the load and indirect call sequence at 0x151E5294 through 0x151E52B0. The callback takes no arguments. Its retail range is 0x20BDA0 through 0x20C66B in the US image.

The callback samples four ports. Stick crossings at -50 and +50 produce directional actions. A held axis resets its saved sample after the repeat timer exceeds 50 and resumes counting at 40. Horizontal repeats observe a per-port inhibit mask. A and Start both produce action 0x10. The store at 0x151DEDB4 copies player zero's actions to the shared menu field. The host-specific rumble latch is outside the N64 routine.

## Reproduction

From the parent repository under WSL with the project IDO compiler, MIPS binutils and Python Unicorn available, run

```sh
python3 -B tools/tests/game_title_input_151de8f0_guest.py
```

The test compiles `tools/experiments/game_title_input_151de8f0_candidate.c` inside a temporary copy of the full owner. It resolves the raw candidate's own two six-entry tables, with retail tables at 0x800AB960 and 0x800AB978 used only for the reference. It compares helper order and arguments, menu bytes, camera state and global ranges. All 21 helper addresses were reached. Both the missing A-button mapping and swapped dispatch entries were detected. The 1,312 cases use controlled helpers. They do not prove gameplay or byte equality.

## Remaining work

The candidate produces 547 words and a 48-byte frame. Retail has 563 words and a 64-byte frame. The first divergence is scheduling around the initialization counter. Investigate the paired roster-shift index, signed halfword countdown, and menu mode switch before considering any guards. A length-only variant reached 563 words with a 72-byte frame and displaced calls.

Of 60 raw functions compared in generated_20AE20, only the target and two following table loads differ. The two switch tables add 0x30 bytes ahead of existing constants.

| Neighbor | Offset | Production raw word | Candidate raw word |
| --- | --- | --- | --- |
| func_151E22BC | 0xBC | 0x8C2D0000 | 0x8C2D0030 |
| func_151E2404 | 0x80 | 0x8C2D0028 | 0x8C2D0058 |

Preserve the existing jtbl_800AB994 binding and verify both neighbors after padding. Recheck every switch destination and rerun native, guest, independent image, isolated Make and production gates before crediting this routine.
