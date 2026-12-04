# 2858 - Sequence resource cleanup directly matched

`func_1501E540` in `conker/src/game/generated_49D30.c` replaces its zero-return
placeholder with the recovered sequence resource cleanup. All **127 words**,
the **80-byte frame**, saved-register lifetimes, branch delays and all **33
relocation sites** emit directly from C. No word guards, insertions, omissions,
profile changes or shared-header edits are required.

Retail span: `0x1501E540..0x1501E73C`, prepared US span
`0x4B9F0..0x4BBEC`. The existing owner profile remains
`-O2 -g3 -Wo,-loopunroll,0 -mips2 -o32`.

## Recovered behavior and interface

The interface is `void func_1501E540(s32 slot)`. The sole original caller,
`func_1501E81C`, passes its saved slot in A0 at `0x1501E900` and overwrites V0
from SP+0x44 before reading it. The unchanged Init service is
`void func_10004074(void *)`; its existing C definition checks null and manages
heap blocks under the interrupt mask. Target tests model bounded releases and
their observable arguments; they do not claim a new complete heap audit.

A null `D_800C3668[slot]` skips all cleanup. Otherwise the first descriptor
provides the cached sequence header. For every active record with a nonzero
u16 gate, release the `items` and `scratch` fields of its 64-byte runtime
record. Reload the runtime table between the paired calls and refresh the
cached active count after the pair. A meaningful explicit count local recovers
the retail frame and private root-slot address home without unused padding.

Release and clear the runtime table and the second allocation, then release
and clear each pointer in the slot's inline 30-entry row using the live header
count. Release the four auxiliary tables in order, keeping all four published
until their calls finish. Clear all four, release/clear the unindexed shared
allocation, then release and clear the current root slot.

The original incoming slot home is reloaded for the inline row; other slot
addresses retain the initial index. Deliberate incoming-home changes remain
guest-only stress. Native fixtures use slots 0/1 and at most 30 row entries;
this is a qualified fixture bound, not a newly inferred runtime range check.

## Fresh qualification

- Complete owner: 57 raw functions, with all 56 neighbors, their bindings and
  all constant pools fixed. Both complete padders equal the independent
  before-C/original-ASM substitution, including the entire padded owner.
- Actual Make: two three-stage private recipes, two compiler invocations,
  matching all raw functions/pools and both padded objects. Existing CRLF
  header diagnostics (320,799 bytes) remain identical. No warning suppression
  or header normalization was added. The initial five-stage fixture
  assumption failed before compiling and is retained with its dry run.
- Guest: 638 cases / 2,552 executions across original/raw/two padded streams,
  every one of the 127 words visited. All literal states, ordered accesses,
  public bytes, release arguments and pointer-publication snapshots agree.
  There are 260 fault-prefix quadruples and six effective semantic controls.
- Guest stress covers null roots, zero/positive counts, zero/high gates,
  null release arguments, live count/table/root/shared/future-row mutations,
  caller-clobbered registers and home writes. A 65,535 initial count is tested
  only with a release service that immediately reduces it; it does not claim
  that a native 30-entry row supports arbitrary counts.
- Native32: 602 cases each at O0/O2/O3 (1,806 executions) plus 602 cases through
  a separate three-translation-unit LTO build. Typed records/tables, strict
  aliasing, trapping UBSan, explicit endian/pointer normalization, release
  snapshots, typed state and record padding agree. Six runtime controls and
  a wrong-return-signature compile control reject. The reversed null-root
  gate control traps under UBSan; the other runtime controls return failure.
- SDK/ABI: 11 width/layout/signature pins pass IDO and native32; both
  wrong-width controls reject. Runtime records retain `items` at +4,
  `scratch` at +0x38 and size 0x40; the inline pointer row is 0x78 bytes.
- Original caller: its complete 127-word body is retained and fingerprinted;
  the authentic five-word call/return window executes 302 cases / 1,208
  target entries. A0 from S0, the V0 kill, F0 reset and following address
  prefix are checked, with two effective corruption controls. This is not
  restoration or execution of the whole caller.
- Object visibility: all 127 word corruptions remain visible in both padders
  (254 checks), as do all 33 changed bindings (66 checks). Twenty actual GNU
  links and 60 guest rebase executions check HI16 carry and JAL regions.
- Strict full image: 386 changed bytes, exactly 384 code bytes and two target
  extent bytes (12 to 508). No exclusions or metadata permutations. All
  5,948 other named functions and all 189,088 protected Game bytes across
  720 owners remain fixed.
- Fresh primary and isolated sibling tool suites pass before and after
  installation. All pinned inputs and 712 production objects are audited;
  the sole production compile changes only source, target object and ELF.
  Guard ledger, conversion rows, original assembly, headers, layout and
  Makefile remain fixed. `make tools-check` passes.

Accepted total: **4,833 / 5,525 (87.48%)**. Game:
**4,160 / 4,852 (85.74%)**. Init 492/492 and Debugger 181/181 remain exact;
zero address drift, 692 still different, **140 more accepted matches** to the
90% threshold of 4,973. The wider goal remains active.

The real dirty `64CBFD Tools` sibling is preserved; tests use an isolated
snapshot overlay. The available `64CBFDOGL` directory has no source/Git/CMake
checkout here. No host build, edit or launch occurred; Release remains frozen.
Root README receives only its two aggregate table rows. Per-function details
stay in this note. Scoped Graphify AST reconciliation retains prior node IDs;
committed replays, hook termination and immutable-bank controls are recorded in
the ignored task checkpoint before another target may be frozen.

## Review and continuation

Codex owns all implementation and validation. Claude attempted/completed:
**0 / 0**; literal proof and independent execution controls suffice.
Source screens, unsuccessful forms, complete diagnostics and original ASM are
retained in `conker/build/game-sequence-resource-cleanup-1501e540-n209-private/`.
No gameplay/hardware acceptance or complete heap behavior is claimed. Continue
the remaining ordinary Game inventory after this checkpoint's custody closes;
preserve parked/shared/handwritten exclusions and frozen host Release.

Baseline consumer: `3582f203f125d514caf755dc8651706510113315`.
Baseline tools: `5ca4c7f89a702a5cec1b059d0f7ce85817251ff1`.
Selected source SHA-256: `b307d7eee1190efd7a20d7910eded4577ccde1ef2fe6b36926817a0c0193e358`.
