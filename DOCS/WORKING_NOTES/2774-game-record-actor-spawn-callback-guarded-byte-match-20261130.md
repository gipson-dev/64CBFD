# Record actor-spawn callback guarded byte match - 2026-11-30

Accepted production is **4,754 / 5,528 (86.00%) total**, **4,081 / 4,855
(84.06%) Game**, Init **492/492**, Debugger **181/181**, zero address drift
and **774 different**. One additional semantic C routine matches. Conversion
rows and denominators are unchanged; **222 more** reach 90% at **4,976/5,528**.
The wider goal remains active. Tools commit `8f142155dacc25616b558946ed93c539dd6074e4` precedes adoption.

`func_150130B4` in `conker/src/game_40490.c` replaces its zero-return stub
with a complete record-driven descriptor and actor/effect payload constructor.
VA `0x150130B4..0x1501370C`, ROM `0x40564..0x40BBC`: **406 words / 1,624
bytes**, no alignment words, original **400-byte frame**, S0/RA lifetime and
unchanged O2/g3 profile. The C compiler emits **405 complete semantic words**;
**211 expected-word guards**, including **30 relocation guards** and **one
inserted stall NOP**, normalize allocation and scheduling. There are no
omissions. This is a guarded byte match, not direct compiler output.

The supported ABI is `s32(DispatchRecord40490 *)`, record stride 52. The sole
aligned literal callback is `D_80082E30[17]`, VA `0x80082E74`, ROM `0x227934`;
there are no aligned direct JALs. The original 45-word dispatcher passes the
record in its JALR delay at `0x1501307C` and ignores the result. Every target
path returns 1, including resource lookup and allocation failure. All 31
owner neighbors and both original GLOBAL_ASM entries remain unchanged.

The callback marks byte +0x16 with mask 4, snapshots kind +0x1C and the high
option byte +0x20, and converts signed XYZ to floats before the matrix helpers.
It transforms `(0,0,-500)` and offsets the endpoint by the saved position.
Signed width and height are duplicated in the source; two option bytes scale
through the backed `D_800965D4`. The top byte of +0x18 selects model and
parameter words, with **unsigned 32-bit parameter +3** before narrowing.
The low three bytes supply the descriptor color. Optional context setup and
spatial lookup use the saved X/Z; the later flag-byte load remains a reload
after those helpers. Common flags are `0x4D2006`, plus option bit 0x10 and
spatial bit 0x01000000. Case 19 clears bit 1 and selects behavior 17.

| Kind | Behavior and payload |
| --- | --- |
| 1..4 | `D_800965B0[kind]`, 96-byte factory copy |
| 5..7 | Local copy of codes 12/13/14, 96-byte copy |
| 8 | 112-byte copy, mode 41, 16-byte extra block copied to result +0x170 |
| 9..12 | `D_800965A0[kind]`, including its intended crossing of a named table boundary |
| 13..18 | Local six-byte IDs 2..7, actual resource lookup, 120-byte copy/kind 37; 24-byte follow block at result +0x170 |
| 19 | Behavior 17 and cleared descriptor flag bit 1 |
| Other unsigned kinds | Behavior 0, 96-byte copy |

The factory has ten arguments, ending `(0,0,-1,255,1)` after kind/mode. Its
original 53-word wrapper sets descriptor mode/flags, calls its underlying
allocator, copies the source, writes result +0x154/+0x169 and increments the
counter on success. The private source view is **92 bytes**, of which **45
are initialized**. Retail copies **96/112/120 bytes**, including **4/20/28
bytes beyond that view into incoming homes**. The descriptor has 74 initialized
bytes in a 76-byte field area and a 12-byte tail gap. Nothing clears or trims
these unwritten regions. Guest tests compare every copied byte; native tests
read only defined source/descriptor bytes and complete 16/24-byte extras.

The recovered lower workspace preserves matrix SP+0x90, spatial byte SP+0xD3,
codes SP+0x68, extras SP+0x80 and follow payload SP+0x4C. IDs remain a separate
six-byte local at SP+0x44. The final factory result reuses the record variable
only after its last input read. Earlier private sources with matching length
but incorrect matrix/spatial addresses remain rejected and uncredited.

Normalization closes all 40 CFG blocks and consumes each C instruction once.
All opcode/immediate/relocation fields derive from C except register allocation,
CFG-preserving branch displacements, one stall NOP, and the proved equivalent
local indexing equation `SP+kind*4+0x54 == SP+0x68+kind*4-0x14`. Three pure setup
values move across unsigned conversion fallbacks within one helper epoch;
memory/floating effects do not cross those blocks. A symbolic MIPS comparison
checks **320 paths**, all nineteen explicit kinds and the full other-u32
domain, independent initial bytes, mutable public input and provider outputs,
complete frame/incoming bytes, call arguments, preserved registers, memory
access multisets and floating operations within each helper epoch. Eight
effective symbolic regressions are rejected. This proves the stated nontrapping
binary32/provider contract; it does not claim instruction fault or FCSR trap
timing for the raw C. Guarded instructions are literally equal to retail.

Acceptance evidence:

- **1,433 independent guest cases / 4,299 executions**, original/raw/guarded,
  all option/spatial/flag/selector byte values, signed limits, provider mutations,
  snapshot/reload distinctions, record/table/follow-output aliases, allocation
  and lookup failures. Full source copies, extras, return and preserved state
  agree; original/guarded complete machine state and traces match. Seven
  effective instruction controls reject regressions. The exact source/code/pool
  fingerprints also close reuse of 8,188 paired call-boundary comparisons.
- **1,337 SDK32 cases per wrapper/profile / 8,022 executions** at O0/O2/O3,
  separate target/caller/provider TUs, strict aliasing, LTO ABI checks, binary32
  SSE and trapping UBSan. Direct and existing C dispatcher calls pass. Seven
  effective source regressions fail. All 256 selectors, defined packet fields,
  staged mutations, negative absolute rates and complete extras are checked.
- **730 connected cases / 2,190 executions**, six empty/null dispatcher runs
  and **1,375 access-prefix pairs** execute original dispatcher 45/45, matrix
  builder 83/84 slot words (one trailing alignment NOP), transform 40/40,
  spatial setter 8/8, spatial query 46/68, resource lookup 28/28, factory 53/53
  and memcpy 11/11. Trig leaves, context provider and underlying allocator
  remain explicit contracts; complete hardware/gameplay paths are not claimed.
- Both complete-owner padders and the actual five-stage Make recipe equal
  independently assembled retail code. All 31 neighbors remain intact.
  **844 stale word/relocation controls** reject corrupt guards in both padders.
  The compact 80-byte pool has exactly nineteen table entries plus alignment;
  all targets account for the inserted word. The scoped `RETAIL_RODATA_SYMBOL`
  rule reuses the original physical `jtbl_800965E4_game` without changing data.
  **16 actual GNU links** cover entry rebases, signed-LO seams and table words.
- Four fresh preinstall and three installed tests pass in both isolated tools
  roots, with exact import/data/report equality and 55 immutable qualified
  snapshots explicitly reused. Installed tests execute the actual ELF/object
  and rerun native checks against the live source. Shared tools checks pass.
- Independent original-ASM and C full images equal a strict prediction with
  **zero exclusions**: **1,468 changed bytes**, consisting of **1,292 target
  code bytes and 176 metadata bytes**. Only target size 12 -> 1,624 and ten
  explicit adjacent symbol/string serialization cycles change. All other named
  definitions, bodies, addresses, extents and string multiplicities, all prior
  guard bytes and **189,088 protected Game-data bytes / 720 owners** are intact.

Production ELF SHA256:
`0eef287af53e6b08786ec5616b1a5be8c6628e6d98b87f2d1f85b47cbe30a8e4`.

Claude calls: **one** packet-only advisory, with tools/MCP disabled. Its useful
reload/scheduling observations were independently tested; unsupported lifetime
inferences were not adopted. No second call was required. Graphify refresh is
scoped, retains all old IDs and reviews current definitions after actual hook
writers exit. The dirty sibling Tools checkout and frozen host Release remain
preserved. Host applicability is sampled read-only, without host builds or
launches. No push is performed; keep `func_1514EECC` parked and continue the 90%
goal from the sealed N123 baseline.
