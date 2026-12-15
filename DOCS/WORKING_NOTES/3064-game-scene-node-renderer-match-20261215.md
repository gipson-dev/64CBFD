# 3064 - Scene node renderer `func_150311C4`

## Recovery

The two scene walkers now use a single five-argument prototype returning
`Gfx *`. The renderer in `conker/src/game/generated_5D2C0.c` replaces a
three-word zero-return stub. The US slot spans `0x150311C4` through
`0x1503192B` (ROM `0x5E674` through `0x5EDDB`). Previously 468 of its
474 words differed from retail.

- A disabled node emits nothing. A failed matrix lookup keeps the pipe
  sync and alpha-dependent segment selection.
- The actor and node flags select lighting. A missing per-view buffer
  triggers allocation and a reload. Newly allocated storage cannot be
  replayed. The replay and selection calls are at `0x15031548` and
  `0x150315D0` respectively.
- Both fog packets are intentional, including the duplicate when the
  global fog override is inactive. The two optional resource IDs are
  unsigned halfwords. The list mask follows the MIPS low-five-bit shift.
- Normal drawing skips masked lists. The alternate path delegates to
  `func_15035D6C`. A cursor strictly over the page limit returns the
  original pointer. Earlier packet writes remain visible.

## Matching evidence

The ordinary IDO 5.3 `-O2 -g3 -mips2 -o32` recipe emits 474 words with
the retail 280-byte frame. **469 words match directly after binding.**
Five checked rows relocate the same private light-buffer spill from
`sp+0x88` to `sp+0x50`. Words 185 and 192 are stores, and 193, 226 and
233 are loads. No other instruction uses either slot. The checks preserve
the opcode, base and data registers and all 41 relocations. Ten stale
word or relocation controls failed as expected. The previous 56,598 rows
are unchanged.

The assembly and layout padders agree. The first trial omitted the owner
jump-table argument and tripped the neighbor check for `func_15031C14`.
The actual `jtbl_80096F40_game` setting preserves all 39 neighbors and
their pools. Twenty GNU links covered retail and four additional layouts.
All 41 relocation checks detected the intended changes.

## Regression tests

Run `python3 -B -m unittest tools.tests.test_game_scene_node_renderer`
from the project root with a prepared US build. The five tests passed
before and after installation in both the embedded tools and a separate
test copy. The dirty standalone checkout was preserved.

- 194 cases compare the raw compiled guest with the original guest.
  They check helper arguments, reads and writes, saved registers and
  outputs. The runs visited every word except the unreachable final
  cursor copy at index 467. The alias case overlays the output on the
  segment pointer. Six deliberate mutations were detected.
- The same 194 cases checked SDK command buffers and cursor returns in
  native 32-bit builds at `-O0` and `-O2` with undefined-behavior traps.
  A fixture address originally overlapped the guest stack. Separating
  the list table fixed the fixture and a check prevents recurrence.
- 340 connected caller windows at `0x15030F48` and `0x15031030` verified
  the mode argument and consumption of the returned cursor. Downstream
  providers were modeled for these tests. All five light replay tests
  and seven focused light selector tests also passed. IDO still reports
  warning 712 in unchanged `generated_18A8F0.c` at line 873.
- Both shared tool checks passed. The audit checked 11,336 shared
  helper and fixture fingerprints. Earlier unrelated suites were reused.

## Production result

The ordinary build recompiled one owner. Its complete ELF equals the
independent original-assembly substitution and prediction. Of 1468
changed bytes, 1466 are code and 2 are symbol size. No sections
were excluded. Seven deliberate image changes were rejected. All 1,454
other objects, 5,947 other sized functions and 189,088 protected bytes
across 720 owners stayed fixed. The four conversion CSVs did not change.

| Section | Byte-exact | Address drift | Different |
| --- | --- | --- | --- |
| Total | 5,026 / 5,527 (90.94%) | 0 | 501 |
| Game | 4,353 / 4,854 (89.68%) | 0 | 501 |
| Init | 492 / 492 | 0 | 0 |
| Debugger | 181 / 181 | 0 | 0 |

ELF SHA-256 `f4d3539559ae2265132bee18fd9b191cdaba9757a3541c57ef0ae46920c7191b`

Private evidence archive SHA-256 `03ed57cdb60e1f9f4142ce2f25ee719eba57b44d2a4adb9a4de3d6d77a79ea81`

The read-only host sample still has an empty generated function. Its
active build provenance is unconfirmed. No host files, Release build or
saves changed. These checks do not establish gameplay or hardware behavior.

## Next

225 more matches reach 5,251 / 5,527. In `generated_63A20.c`, start with
the 213-word `func_15036570`. Its only two direct calls go to the exact
`func_150A7960`. Then qualify its 235-word caller `func_150368C4` and
the replay site at `0x15036AF0`. Both targets remain uncredited.
