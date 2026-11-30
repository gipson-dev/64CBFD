# Ground-effect preset dispatcher direct match - 2026-11-30

`void *func_151925C4(u8 *owner, s16 lifetime, u8 priority, s32 context)`
in `conker/src/game/generated_1BF090.c` now replaces its zero-return stub with
all **110 retail words directly from semantic C**, the original **80-byte
frame**, zero new guards and no inserted/omitted/alignment words. Its entire
440-byte slot is exact at VA0x151925C4..0x1519277C, prepared offsets
0x1BFA74..0x1BFC2C. Canonical names remain; locals and the function comment
describe the recovered preset selection and complete constructor packet.

Fresh production is **4766/5525(86.26%) total**, **4093/4852(84.36%) Game**,
Init492/492, Debugger181/181, zero drift and759 still different. This earns
**one new exact C function**; **207 more** reach4973/5525 and at least90%.
Conversion rows and the denominator are unchanged. Previous accepted result:
[Note2790](2790-game-scene-resource-start-direct-match-20261130.md).

## Recovery and coordinated inputs

Null owners and unsupported owner+4 tag bytes returnNULL. Tags0..4 select
preset0,16 selects1,88 selects2 and121 selects3. Every other byte is rejected.
This map comes from all17 entries of the immutable `jtbl_800A811C` plus the
two sparse cases, not a guess based on the number of switch destinations.
The selected row forwards all18 arguments to the already recovered
`func_15191BE0`: owner, position, channel, float settings, signed lifetime,
signed table halfwords, fixed100/155 bytes, final table byte, unsigned priority
and full32-bit context. Its original allocation pointer passes through.

Moving the preset/result initializations after the null guard recovered the
retail branch-delay schedule and the one missing word in the109-word first
screen. No dummy padding, instruction literals, semantic guards or inline
assembly were added. The raw owner gains the genuine17-entry compiler table;
the Makefile now anchors this owner's `.rodata` references to its existing
retail table. The full original GameData bytes are unchanged.

The two existing C handlers in `game_981E0.c` now declare the exact interface
and cast their actor view to `u8 *`. Both actual five-stage mixed-ASM recipes
produce an object **byte-identical to the frozen production caller object**.
All raw code, functions, bindings, pools and non-debug sections also agree.
Temporary320400-byte `.mdebug` records differ with source/prototype provenance;
their per-run fingerprints are retained separately. That temporary section is
not linked. This is a section-level audit, not an exclusion of the dependent
object. Existing caller and target-owner diagnostics remain unchanged after
source/line normalization.

## Qualification

- Actual O2/g3/mips2/o32, three-stage target Make, both padders and independently
  assembled retail code agree across all110 words and27 relocation sites.
  All seven other owner functions remain unchanged. The symbolic compiler
  table has exactly the original17 destination offsets. Sixteen GNU links
  test four independent code/data placements and HI16/LO16 carry boundaries.
  The complete guard CSV is byte-identical. The generic emitter's omission of
  three exported jump-label symbols is explicitly audited; code, bindings and
  function extents agree, and actual generated padding matches independently.
- 8192 cases through four exact streams give32768 guest executions: all256
  tags, present/null owners, narrow argument widths, outcomes, mutations and
  both stack phases. The actual93-word constructor executes with an independent
  all18-argument/table contract and the previously qualified bounded surface,
  factory and copy effects. All108 natural wrapper words execute; words9/40
  are retained unreachable duplicates.180 positively fired access-cut quads
  compare literal private/public memory, registers, calls and ordered traces.
  Five instruction controls fail. Guest-only incoming-home mutations are not
  portable native C behavior claims.
- The prepared-code census finds four direct calls and no loaded literal
  entry. Both complete13-word C script handlers and both query-engine windows
  (7/9 words) run8192 cases across four streams:32768 executions. Sites
  0x15027A28/0x150295BC/0x1506F078/0x1506F0AC all forward the correct signed
  lifetime, unsigned priority, owner and context. The two query windows are
  bounded call/return evidence, not full sequence-engine acceptance.
- Actual SDK32 C passes73728 cases at each O0/O2/O3,221184 executions with
  strict aliasing, no inlining and UBSan traps. Six lifetime boundaries,
  three priorities, four contexts, all tags, outcomes and nullness are checked.
  The constructor's recording contract checks all18 arguments against four
  original rows, including exact float bits, signed halfwords, live pointer
  identities and unchanged owner/output storage. Seven source controls fail.
- Independent original-ASM and C links agree with a predictor reconstructing
  **every ELF byte with zero exclusions**. There is zero image growth. Only
  349 target code bytes and304 metadata bytes change:653 total. Canonical
  symbol changes are limited to this target's12->440 extent. The finite
  symbol/string ordering is derived solely from the independent original-ASM
  link, preserving all names and all other values/extents;34 symbol positions
  change. All other loaded code and189088 protected GameData bytes across720
  owners remain identical. The rebuilt C caller object remains byte-identical.

The14-file packet runs through the primary tools root and isolated sibling
overlay before and after installation, comparing selected-root imports/data
and report rows without exclusions. Shared tools-check passes. Tools commit
precedes consumer source/typed caller/Makefile/docs/pin; actual production
Make, recount, old-ID graph retention and committed replay bank the result.
The real dirty sibling checkout, private candidates and all old banks remain
intact. Zero advisory/model calls are used for this routine. Codex is sole
writer. No host edits, Release builds, launches or gameplay acceptance occur.

Evidence: `conker/build/game-owner-ground-effect-dispatch-151925c4-n140-private`.
Suites: `tools.tests.test_game_ground_effect_dispatch_151925c4_match` and
`tools.tests.test_game_ground_effect_dispatch_151925c4_installed`. Hardware,
full allocator/surface-engine behavior and host parity are not claimed.
The unresolved pulsed overlay and151895F4 renderer remain private/uncredited.
The wider90% objective remains active; qualify another unmatched Game routine.
