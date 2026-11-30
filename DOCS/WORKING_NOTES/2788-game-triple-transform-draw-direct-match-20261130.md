# Triple-transform draw direct match - 2026-11-30

`func_15166D68` in `conker/src/game/generated_193E50.c` now emits all
**129 retail words directly from semantic C**, with its original **48-byte
frame**, **zero new guards**, and no inserted, omitted or alignment words.
It replaces the three-word zero-return placeholder with SDK graphics macros.
The recovered `for` loop places the counter initialization after the constant
setup, resolving the eight scheduling differences in the first private screen.
All four raw and padded owner neighbors and initialized pools are unchanged.

Fresh production is **4,764/5,525 (86.23%) total**, **4,091/4,852 (84.32%)
Game**, Init 492/492 and Debugger 181/181. There is zero address drift,
761 still-different C functions, and **one new exact C function**. **209 more**
reach 4,973/5,525 and at least 90%. The preceding checkpoint is
[Note 2787](2787-game-triple-transform-emitter-byte-match-20261130.md).

## Recovered routine and ABI

The complete routine is VA 0x15166D68..0x15166F6C, prepared code-image
offsets 0x194218..0x19441C: 516 bytes. Its interface is
`Gfx *(Gfx *output, void *record, s16 view)`, matching the actual
`ListRenderDescriptor.draw` slot at offset 8. The view argument is unused
by this mesh; retail still stores its incoming home word. Canonical function
and data names remain, with descriptive local names and a comment explaining
the alias-sensitive countdown reload.

Three groups each emit twelve commands: a model-view matrix load using the
record's matrices at 0x10/0x50/0x90, a six-vertex load from `D_8008B3E0`,
six ST modifications and four triangles. The function always emits 36
commands (288 bytes) and returns the advanced output cursor. The countdown
byte at record+0xD0 is reloaded after the first two commands of each group.
It supplies `0x2800 - ((countdown << 12) / 10)` as the horizontal coordinate;
the other side adds 0x800, with vertical coordinates 0x2000/0x2400. The SDK
macros retain the retail packed-word wrapping through unsigned shifts.
Caching the countdown before command writes breaks valid output/record aliases.

The fresh aligned prepared-image census finds zero direct JAL sites. Loaded
ELF sections contain one literal entry at 0x8008B754: kind 13, offset 8 in
the 52-byte `D_8008B4A8` table. This is a complete prepared-code/loaded-data
census, not a 64MB full-ROM claim. The recovered draw-slot interface is
separate from the table's update slot used by the preceding emitter.

## Qualification

- The actual O2/g3/mips2/o32 recipe, both padders and three-stage Make reproduce
  all 129 words and both original HI16/LO16 data bindings. All four neighbors
  and pools are unchanged. The **complete existing guard CSV is byte-identical**,
  including the preceding emitter's guards. Sixteen GNU links test four entry
  and data placements across HI16/LO16 carries; no code-call relocations exist.
- 1,892 cases through four streams give **7,568 guest executions**. All 256
  countdown bytes, six output/record overlap offsets, stack phases, incoming
  argument-home output and view payloads are covered. The independent contract
  checks all commands, complete public memory and the returned cursor. All
  saved registers and FPRs agree. **576 access-cut quads** compare literal
  modeled registers, FPRs, memory, access traces and control state across raw,
  original and padded streams. Six instruction-error controls fail.
- 125 words execute. Words 49/53/54/55 are the unreachable zero/overflow
  division guards for the fixed divisor 10. Its defining load and both guard
  branch encodings are asserted. All 129 emitted words still match directly.
  The guest model qualifies emitted instruction behavior, not hardware rendering.
- Actual SDK32 C passes **1,792 cases at each O0/O2/O3**, 5,376 executions.
  SDK layouts, all 36 commands, live matrix/vertex pointer bindings and the
  return cursor are checked. A separate little-endian byte model covers all
  countdowns and six aliases; it does not borrow big-endian alias results.
  Every allocation byte outside the 288-byte output remains intact. Anonymous
  allocated storage, strict aliasing, no inlining and UBSan traps are used.
  Seven source controls fail, including premature countdown caching.
- The complete **348-word original `func_151674F8` parent** matches the frozen
  production ELF and executes through both indirect sites, 0x151677F8 and
  0x151678B0. **720 executions / 180 cases per stream** cover two rows,
  nesting depths 0/2, empty/single/two-node lists, all three draw modes,
  budget rollback, signed view arguments and overlapping output that changes
  node links. The cached next node remains authoritative. An independent full
  public-state/cursor contract and fired leaf-return checks pass. Four controls
  reject a descriptor passed as the node, wrong view width, lost cached next,
  and a wrong returned cursor. Only the range selector is opaque; pre/post
  hooks are zero in this fixture. The fifteen unexecuted parent words are
  retained explicitly in the report rather than claimed covered.
- Independent original-ASM and candidate whole-image links agree. A separate
  predictor reconstructs every ELF byte: **382 instruction-byte changes plus
  two extent bytes, 384 total**. Extent changes 12->516, with no growth,
  symbol/string permutations or exclusions. All **189,088 protected data bytes
  across 720 owners** preserve values and addresses. Four image controls fail.
- Both selected tools roots pass four fresh preinstall checks each, with
  eight identical report rows and zero comparison exclusions. Installed checks
  run the actual production object/ELF, live C and full original parent;
  21 immutable snapshots retain explicitly reused qualification. Shared
  `make tools-check` passes. The real dirty sibling remains untouched; the
  second selected root is an isolated dependency overlay.

## Production and continuation

Only `generated_193E50.c` recompiles, with unchanged flags. Production equals
the predicted ELF. All other objects, data, addresses, layout, guard history
and conversion rows remain unchanged. Root README changes only Total/Game
aggregate matching rows. Tools are committed before the consumer source,
documentation and pin. The committed bank is independently replayed with
stale-head, wrong-function and corruption controls.

Evidence is in `conker/build/game-triple-transform-draw-15166d68-n137-private`.
Suites are `tools.tests.test_game_triple_transform_draw_15166d68_match` and
`tools.tests.test_game_triple_transform_draw_15166d68_installed`; the native
preflight supports the verified committed non-code phase. Graphify retains
all prior IDs and accepted constructor/emitter classifications while refreshing
this owner and the focused helpers. This is a scoped refresh, not full-corpus
extraction.

The canonical symbol is absent from the inspected historical host
`recomp_scene/donor_mtx.c`; broader host applicability remains unverified.
No host edits, Release build or launch occur. Codex is the sole writer and
uses zero Claude calls. Preserve the private 151895F4 renderer and other
unfinished candidates. Next screen `func_1517F564` in `generated_1AC2F0.c`; the wider 90%
matching goal remains active.
