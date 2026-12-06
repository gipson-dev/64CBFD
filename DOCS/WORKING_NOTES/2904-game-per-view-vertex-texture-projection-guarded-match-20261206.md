# 2904 - Per-view vertex texture projection guarded match

Verified 2026-12-06. `func_15109120` in `generated_135D00.c` replaces its
zero-return placeholder with the complete per-view matrix and texture-coordinate
updater. Its linked **185-word body** and **264-byte frame** match retail.
The retail layout slot contains **188 words**, including three unchanged
alignment NOPs after the body. The C compiler produces 185 words, 84 at their
retail indexes; **101 proved guards** normalize scheduling, SSA register
allocation and the corresponding relocation positions. No words are inserted
or omitted. Every raw word, including all seven body NOPs, has unique provenance.

The fresh production recount is **4,877 / 5,525 (88.27%)** total and **4,204 /
4,852 (86.64%)** Game, with zero address drift and 648 still different. Init is
492/492 and Debugger 181/181. Conversion rows and denominators are unchanged.
The 90% threshold remains 4,973 accepted matches: **96 more** are required.

## Behavior, types and caller

The callback takes `u8 *resource, s16 view` and returns `s32`. It captures the
resource state using offset 0x50, builds a 64-byte rotation matrix, retains the
live height and scales nine matrix entries. It publishes the selected bank's
fixed matrix, obtains the signed view's vector, and derives a horizontal axis.
It then transforms exactly 16 vertices, writing two truncated low-halfword
texture coordinates per vertex. Its one return enables the caller's drawing.

The original threshold tests **abs(X), then abs(Y)**, while the normalization
uses **X/Z**. That unusual Y test is preserved. The global constants are:

| Symbol | Bits | Role |
| --- | --- | --- |
| `D_800A2498` | `3E20C49C` | Matrix scale |
| `D_800A249C` | `38D1B717` | Axis threshold |
| `D_800A24A0` | `3E5A1CAD` | Horizontal texture scale |
| `D_800A24A4` | `3EB74BC7` | Vertical texture scale |

The texture biases are 26 and 81, followed by multiplication by 32. Matrix
storage is SP+0xC8; the retained projected vector is SP+0x94..0x9F. Each loop
iteration reloads the live bank and vertex-array pointer, then keeps that
vertex pointer across the transform call. The state, derived axes and loop
scales have their recovered captured lifetimes.

The complete aligned ROM census has no directJ/JAL reference and one pointer
at ROM 0x22E6F8: `D_80089C28[4]` of seven entries, VA 0x80089C38. The complete
75-word `func_1513B83C(Gfx *, u8 *, s16)` renderer calls it at 0x1513B8BC. A
zero result suppresses three graphics commands; a nonzero result emits the
banked matrix, vertex segment and display list, returning the advanced cursor.

All four original provider slots are already byte-exact in the frozen image:
rotation 84 words, `guMtxF2L` 116, view-vector 13 and point-transform 40. The view
leaf returns `D_800DBFF0 + 0x9A0 * signedView + 0x2F8`. These static byte checks
are separate from the bounded provider contracts used to qualify this target.

## Word transport, objects and metadata

The existing owner uses three stages: IDO, generated-object padding and GNU
assembly. Its retail `-O2 -g3 -mips2 -o32` flags are unchanged. Both complete
private baseline and selected routes were run; production compiles this owner
once. The five earlier source screens and uncredited 80-file screening bank
remain preserved. No blanket slice regeneration or rodata override is used.

The transport is a bijection over all 185 raw words. It changes only the
independent schedule, SSA FP use/definition fields, three commutative integer
adds, finite FP commutative operands and branch displacements derived from the
bijection. All16 relocations retain their binding identities: four ordinary
JALs and twelve HI16/LO16 entries. The two independent complete padders produce
the independently assembled original substitution, including the unchanged
three-word slot tail. Four stale-word/binding controls fail closed.

All ten raw and padded neighbors remain unchanged. This owner has eleven C
definitions and no GLOBAL_ASM definitions. Raw register metadata is fully
accounted for: the GPR mask changes `A303DFFE -> E3FFFFFE`, and the CP1 mask
changes `000F5FF1 -> FFFF7FFF`. Decoded target instructions explain the actual
new uses. IDO additionally marks odd companion bits 1,3,13 without corresponding
explicit instructions; these conservative declarations are pinned separately
and are not described as runtime uses. Every other raw allocatable pool and
metadata field is unchanged. **All padded pools and register metadata remain
unchanged**, so the raw compiler declaration changes are not image exclusions.

## Behavioral qualification

The closed symbolic comparison covers **six terminal segments**: all three
axis paths at both stack phases. It compares all 264 frame bytes and 16 incoming
bytes at all 19 helper calls and return, ordered public memory effects, arbitrary
ABI-conforming provider mutations, retained matrix/projected storage, returned
one and restored GPR/FP20..31 state. The FP model keeps rounding control, sticky
flags, last-operation causes and condition state at observation boundaries.
Finite non-NaN add/multiply commutativity permits independent operations to
commute between those boundaries. Seven wrong-source controls are rejected.
Raw intermediate trap order and caller-saved FP scratch identity are not claims.

The independent concrete contract passes **608 cases / 1,824 executions** across
retail, raw C and padded code. It executes all184 reachable words; word105 is
an unreachable duplicate. Coverage includes all axis paths, four rounding modes,
both stack phases, signed16 view promotion with poisoned high bits, positive
and negative signed-short inputs, and large texture coordinates that wrap when
stored as halfwords. Providers change live banks, pointer tables, state offsets,
heights, constants, vertex inputs and retained buffers. Literal normalized
state/accesses agree; raw ABI-visible memory, calls, FP status and return agree.

Separate native SDK32 resource, provider and typed-caller translation units
pass **4,096 direct/volatile executions at O0/O2/O3/LTO**. Full public state,
all initialized retained bytes, argument values and FP flags agree in every
63,299,584-byte profile transcript. Strict aliasing, trapping UBSan and LTO type
checks are enabled. Eight wrong-source controls are effective, including the
Y/Z threshold substitution and re-reading a loop scale after provider changes.
The native oracle never reads uninitialized or expired automatic storage.
Its masked SSE backend passes 80 known-bit checks. This is not R4300 hardware
exception or NaN-payload acceptance.

The native domain is valid disjoint SDK32 objects, live views, finite arithmetic
and signed32 coordinate-conversion results. The original Y-triggered branch can
divide by zero when X/Z are zero; it remains unchanged in the retail stream.
Undefined native conversions and that exceptional domain are outside the native
claim. No silent behavioral fix is included.

The complete original renderer passes **128 scenarios / 576 executions**:
96 callback cases, 16 skipped callbacks and 16 view-filtered cases. Positive runs
reach 72 of 75 caller words; zero/nonzero result controls reach 74. Caller word 20
is an unreachable duplicate. The tests check forwarding, child ABI/state, all
three exact graphics commands, live bank/pointer use and returned cursor.

Literal retail/padded prefix tests cover **305 cut pairs, 305 sparse pairs and
32 invalid guest pointer/stack pairs** at 77 access sites. Thirty invalid pairs
reach faults. Raw invalid-C fault order is not claimed. **Sixteen actual GNU
links** test five globals and four helpers through HI/LO carry and JAL seams.

## Linked acceptance and continuation

The independent original substitution and selected candidate equal a complete
zero-exclusion ELF prediction. Exactly **660 bytes** change: 570 target code
bytes and 90 metadata bytes. The function extent becomes12->740 bytes, with
twelve closed symbol/string permutation positions. All **5,948 other named
functions**, all **189,088 protected data bytes** and all **712 production
objects** are audited. Only the intended owner object changes; there is no
ELF growth, and the existing guard-ledger prefix is preserved.

Production ELF SHA-256:
`5c3b7c572ae46ba1f1bfde35b265657a8556a976d7a11044dba158d7d45af26d`.

The twelve-file `game_vertex_texture_projection_15109120` packet passes its
five-group suites before and after installation in both embedded tools and an
independently resolved frozen sibling overlay. The real dirty sibling checkout
is preserved. ROM census reuse requires its exact live fingerprint. The first
native staging attempt caught a generator-packing fixture error before any
binary ran; the successful final native-v2 artifacts are retained. No Claude
call was needed. `make tools-check` passes.

Commit tools before consumer and its pin. The retaining scoped Graphify refresh
audits eleven C definitions, ten unchanged neighbor annotations and eleven task
Python files, retaining every old ID. Observe detached hook producers before
final publication. This is not a full-corpus extraction. Keep predecessor banks
immutable and seal an independent committed baseline and private-artifact bank.
Committed checks reuse installed receipts only with exact committed bytes.

The root README changes its two aggregate matching rows and verified date.
Function details stay in this note and concise linked DOCS indexes. No remote
push, host-port edit/build/launch or gameplay acceptance is part of this match;
the frozen host Release is untouched. The next uncredited lead is
`func_151094FC` in `generated_1368C0.c`. The **90% total** goal stays active.
