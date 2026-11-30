# Actor timed motion direct byte match - 2026-11-30

`func_150E0BE0` in `conker/src/game/generated_10DD20.c` now emits all **106
retail body words directly from C**, with its original **32-byte frame** and
two separate alignment NOPs. No word guards, profile overrides, inserted
instructions, omitted instructions or shared-header changes are needed.

Accepted production is **4,759/5,527 (86.10%) total**, **4,086/4,854 (84.18%)
Game**, Init **492/492** and Debugger **181/181**. Address drift remains zero;
768 C functions are still different. This adds exactly one C match.
**216 more** reach 4,975/5,527 and the active 90% goal. Previous accepted
checkpoint: [Note 2779](2779-game-attached-matrix-effect-byte-match-20261130.md).
The intervening [linked-flag compiler audit](2780-game-actor-linked-flags-private-compiler-audit-20261130.md)
adds no match credit and remains private/uninstalled.

## Recovery and interface

The original body is VA `0x150E0BE0..0x150E0D88`, ROM
`0x10E090..0x10E238`; its slot ends at VA `0x150E0D90` / ROM `0x10E240`.
The recovered interface is `void func_150E0BE0(TimedMotionActor *actor)`.
The original does not establish a result contract and its caller ignores V0.
Canonical address names remain intact. A local, 0x32C-byte actor view names
positions, headings and movement fields; unknown bytes retain offset-based
names. SDK32 assertions qualify every used field and the complete extent.
This avoids changing shared `struct127`, whose 0xBC member has an unrelated
integer interpretation while this routine stores a float there.

The routine writes status byte 0xB0=15 and counter byte 0x80=10. With byte
0x87 set, it adds the global unsigned tick byte to timer 0x83 only below 100,
wraps the result to eight bits, then tests against five. For variant 0x251
other than three, it copies the pool heading to 0x78, clears pointer 0x218,
and sets mode 0x232 to four; variant two selects mode two instead. Without
the trigger, a timer of at least 61 sets command `0xFF020133`, temporarily
selects `D_800CC2D0` through `D_800D154C`, calls `func_1506E8D8`, restores the
current actor context, and clears the timer. The context restore follows the
call even if the provider changes that global.

Mode four optionally refreshes the desired heading from 0x76 when the timer
is zero, then calls `func_150599C8(actor,3,heading)`. The trigger is cleared
before selecting ordinary movement or `func_150585F0(actor,0.05f)` from the
stunned byte. Facing 0x7A is read after that call, biased by 0x4000, narrowed
to signed 16 bits and scaled by 360/65536 into float 0x40. `func_15059140`
runs before the position/previous-position reloads and horizontal deltas at
0xBC/0x148. A false collision result requests `func_1502178C(actor,0,-1)`.

The initial natural body already reproduced 106 words/frame32 with 99
literal words. Placing the desired-heading assignment first lets ordinary
IDO scheduling reproduce retail's early global load, later heading store,
and temporary registers, closing all seven differences. A named halfword
local instead yielded 107 words and was rejected. Both forms are preserved
privately; only the direct match is installed. The selected source is LF,
UTF-8 without a BOM; its actual Make compile has no diagnostics.

The ROM-wide aligned J/JAL/exact-pointer census finds no direct calls and
one pointer, ROM `0x22AB3C` / VA `0x80086054`, kind 16 in `D_80086014`.
The original 14-word window `0x1504AB00..0x1504AB38` checks actor flags 0x25C
bit 0x200, loads the kind-indexed callback, passes the actor in A0 via JALR,
and reloads the actor kind without consuming a callback result. The other
known table consumer, `func_15022998`, restricts execution to kinds 4 and 27.
This is bounded caller evidence, not complete-parent execution or proof
that no computed references exist.

## Qualification and production

- The full raw owner preserves its one other function, `func_150E0870`,
  exactly as the existing placeholder. No initialized data or literal pool
  is added. Both padders preserve that neighbor and reproduce target code,
  relocations, extents and two alignment NOPs. Independently assembled
  original-target injection yields the same complete padded owner. The
  actual three-stage Make recipe retains O2/g3/mips2/o32 and matches it.
- **600 guest cases per four streams / 2,400 executions** compare original,
  raw C and both padded outputs against an independent ordered contract.
  All 106 words execute. Timer boundaries/wraparound, variant exclusions,
  byte gates, signed-angle boundaries, provider clobbers/mutations, global
  context restoration, the physical pool-heading alias, stack phases and
  four modeled rounding modes are covered. Full physical states and access
  traces agree across all four identical instruction streams. **131 access
  cuts**, each across four streams, also agree. Six effective semantic
  controls fail by observable mismatch, not an unsupported instruction.
- **48 executions** connect the original callback-load window to the target,
  including skip/null-pointer paths, helper mutation and physical aliasing.
  Wrong flag bit and wrong kind stride fail effectively.
- The actual typed C passes **592 allocated-object cases at O0/O2/O3 /
  1,776 executions**, with strict aliasing, no inlining, trapping UBSan and
  float-cast-overflow checks. Call order, arguments, boundary observations,
  context and output fields are independently predicted. Six compiled source
  controls fail. Physical guest addresses and hardware FCSR are excluded
  from this portable native contract.
- **16 actual GNU links** cover four independent entry/helper/data rebases,
  including HI16/LO16 carry boundaries. All 19 relocation positions agree
  across original, raw C and both padded outputs.
- Independent assembly and C complete-image links agree. A separate predictor
  reconstructs every byte from the old ELF by replacing the original
  432-byte target slot and changing the target symbol extent from 12 to 424.
  **342 bytes change: 340 code bytes and two extent bytes**, zero exclusions,
  no ELF growth, and no symbol/string reordering. Protected game data remains
  exactly 189,088 bytes across 720 owners at its original address.
- Both selected tools roots pass four fresh pre-install tests, followed by
  three fresh installed tests each. Their reports, imported tools code and
  opened tools data agree exactly; the isolated sibling overlay has one
  explicit empty namespace shim. The dirty real sibling is untouched. The
  installed checks execute production object/ELF code, the original caller
  window and actual live C; earlier owner/image/rebase receipts are reused
  explicitly under unchanged fingerprints. Shared `make tools-check` passes.
- Production Make compiles only this owner. The linked ELF equals the strict
  prediction and independent original-ASM image. All other tracked build
  inputs/objects, guards, layout, conversion rows and original ASM agree
  with the frozen baseline. Fresh linked recount establishes the figures
  above. README changes only aggregate match rows; this note holds details.

Provider contracts remain opaque here. In particular, `func_15056B08` and
`func_1502178C` still have unrecovered production placeholders; this callback
match does not qualify those implementations, whole gameplay, hardware
floating behavior, or host-port acceptance. `64CBFDOGL` Release stays frozen.

## Reproduction and handoff

The private Windows runner supplies and verifies the fresh native preflight
receipt before each WSL suite. From the consumer root in PowerShell:

```powershell
& 'C:\Users\grego\AppData\Roaming\uv\tools\graphifyy\Scripts\python.exe' -I -B -X utf8 conker/build/game-actor-timed-motion-150e0be0-n130-private/run_pair_native.py installed
```

The four-test pre-install module targets the recorded before phase; the
three-test installed module targets the accepted source/object/ELF. A bare
unittest call without a preflight intentionally rejects later docs/graph
drift. After banking, the native checker accepts the exact committed six
documentation files and verified decoded graph archive from that checkpoint.
It checks the recorded consumer/tools HEADs and committed source/doc blobs;
compiler, ABI, source, guards, data and every object pin remain strict. This
is a narrow non-code phase advance, not an input exclusion. Both roots are
replayed again after the final commit/bank to qualify that continuation path.

The packet and immutable baseline are under
`conker/build/game-actor-timed-motion-150e0be0-n130-private`. Its graph
snapshot is an explicitly described gzip archive: validate both archive and
decoded logical digest when preparing another baseline. Neither phase
silently ignores missing archived inputs. Shared `make tools-check` is run
under prepared WSL.

Codex owns implementation and validation. This routine required **zero
Claude calls**; the single completed review of the separate linked-flag
compiler question is recorded in Note 2780. Tools are committed before the
consumer; commit receipts and hashes are stored in the private checkpoint.
No push is performed. Continue the remaining Game functions under the same
matching gates; keep unresolved linked flags and decoder candidates private.
