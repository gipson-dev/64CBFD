# Segment child constructor guarded match - 2026-11-30

The semantic C implementation of **func_151C8FCC** in
conker/src/game/generated_1F4650.c replaces its zero-return placeholder.
Its full **115-word / 460-byte slot** is exact at
0x151C8FCC..0x151C9198, prepared offsets 0x1F647C..0x1F6648.
**22 words emit directly; 93 expected-word guards** normalize the closed
call-frame, register-allocation and scheduling differences. There are no
inserted, omitted or alignment words, instruction literals in C, inline ASM,
dummy stores or artificial padding.

Accepted production is **4,769/5,525 (86.32%) total**, Game
**4,096/4,852 (84.42%)**, Init 492/492 and Debugger 181/181, with zero drift
and 756 different. This earns one exact C function. **204 more** reach
4,973/5,525 and at least 90%. Conversion rows and denominator are unchanged.
Previous checkpoint: [Note 2793](2793-game-owner-segment-sphere-query-guarded-match-20261130.md).

## Source and interface

The ten-word interface returns a created byte pointer or null. Inputs are an
opaque owner pointer, two 12-byte point vectors, three unsigned color bytes,
an opaque 32-bit descriptor word, an unsigned flag byte, channel byte and
32-bit context. Canonical names are retained, with a concise semantic comment.
The factory and SDK memcpy declarations agree with their existing definitions.
No shared header or compiler-profile changes are needed.

The descriptor selects model 0x15, parameter 0x3403 and lifetime 300. It copies
both points, sets unit scales, colors, fixed channel/kind fields and
0x424D2006 flags, adding 0x01000000 for a nonzero flag byte. The partially
initialized source carries the original 30.1, 40, 1, 0.3, approximately 1e-6 and
zero fields. The call to func_151407D0 preserves its literal 100-byte transfer,
fixed argument words and selector 1. On success, a separate four-byte memcpy
attaches the owner at created+0x170. The function returns the factory pointer.

The raw compiler frame is 248 bytes; retail is 240. Crucially, the real local
owner snapshot and all transferred objects have identical absolute addresses
in both streams:

| Object | Address relative to entry SP |
| --- | ---: |
| Owner snapshot | -188 |
| 88-byte descriptor | -184 |
| Source transfer | -96 |
| Saved factory result | -4 |

The extra raw frame bytes affect private call-frame bookkeeping. Checked
normalization restores retail's frame and offsets, three FPR roles, closed
GPR lifetimes and instruction ordering. After frame/register mapping the
instruction multisets agree exactly. That multiset result alone is not a
scheduling proof; the separate symbolic and guest checks establish the
observable contract.

The earlier parameter-home experiment is not selected. It stores the owner
in an incoming home and changes the last copied source word. The selected
local snapshot preserves every copied byte, including when a provider mutates
that passed tail. The lower constructor copies all 88 descriptor bytes, so
shrinking the descriptor would change transferred data.

The typed source is 92 bytes. Retail's100-byte guest transfer includes an
unwritten result-spill word and an incoming home word. They remain uncleared.
This records the original guest ABI transfer; native tests observe initialized
fields and do not claim portable-native behavior for the over-copy or its
unwritten bytes.

## Caller, behavioral and native evidence

The prepared Game direct-JAL census finds exactly two sites,
0x151C7DAC and 0x151C7DF8, in the complete 587-word func_151C756C. No aligned
loaded ELF target-literal entries were found. This is not a complete census of
arbitrary dynamically computed indirect targets.

A conservative fixed-point analysis covers the complete caller's instruction
units, call clobbers, possible store aliases and likely-delay paths. Both sites
have unique origins for all ten arguments. Arguments3/4/5/7/8 originate in LBU,
arguments 0/6/9 in LW. The point pairs lie at parent SP+A0/SP+94 and SP+88/SP+7C.
Both 12-byte extents are outside outgoing homes and the 240/248-byte child
frames. This qualifies the static ABI and buffer boundary; it does not claim
execution of all unrelated caller providers or full caller gameplay behavior.

- **2,752 cases / 5,504 target executions** compare original and raw C with
  original 53-word func_151407D0 and original 11-word memcpy connected.
  All 115/53/11 words execute in both streams. Every passed argument,
  all 88 descriptor bytes, all 100 source bytes, return and public final bytes
  agree. Cases cover all 256 values of each narrowed color/flag/channel axis,
  failure/success, valid point/output aliases, two stack phases, arbitrary
  vector bit patterns and mutable public-input/counter effects.
- **48 additional source-tail mutation pairs /96 executions** show that
  changing the passed source tail leaves the owner's separate snapshot intact.
  The underlying allocator remains an explicit provider. No raw fault-prefix,
  hardware or full-gameplay acceptance is claimed.
- A structural byte-expression proof executes all 115 target words on four
  control paths with opaque 32-bit input words and arbitrary initial private
  bytes. All arguments and passed buffers, final owner bytes, return,
  preserved registers, entry SP and return address agree. It permits equal
  provider effects on passed buffers and public memory with normal o32
  clobbers. Five effective controls reject wrong copy size, owner home, flag,
  destination and an isolated incorrect frame adjustment.
- **2,752 SDK32 cases at O0/O2/O3 /8,256 executions** compile the actual
  selected body using declared typed points/objects, strict aliasing,
  no inlining and UBSan traps. All initialized descriptor/source fields,
  argument widths, aliases, failure behavior and the owner copy agree.
  Five source controls fail at runtime. Native does not compare guest
  private addresses, unwritten bytes or the full100-byte guest transfer.

The provider contract uses mapped records outside active private frames and
incoming homes. Providers do not inspect unpassed private registers,
instruction PCs or private SP values. Arbitrary input bit patterns are copied
without floating arithmetic; no R4300 floating-exception semantics are claimed.

## Owner, relocations and strict linked image

The actual five-stage O2/g3/mips2/o32 owner recipe passes with unchanged
flags. Both padders and independent original-ASM target substitution produce
the same entire owner object, including symbols, strings, relocations and
seven original jump-label definitions. All 45 raw/padded neighbors and
literal pools remain unchanged. The old guard prefix is byte-preserved;
only93 target rows are appended. An incorrect expected word fails closed.

The raw ECOFF debug section records source names, the cc command including
its output path and 39 decimal compilation timestamps. Fresh replay keeps
canonical input/output paths and reconstructs every raw-object byte using
exactly those39 timestamp substitutions bounded by the fresh process epoch.
All 46 functions and bindings are identical. Nothing in .mdebug is masked or
excluded. The padded object is byte-identical to the independent reference.

Sixteen actual GNU links cover four code/data placements, eight relocation
sites and six HI16/LO16 relocations, including moved constants and carry cases.
Original assembly, checked raw derivation and both padders match all 115
linked words.

The independent original-ASM and C full links equal an every-byte predictor
with **zero exclusions and zero growth**. Exactly **430 bytes change**:
358 target-code bytes and 72 metadata bytes. The only canonical definition
change is this target's extent 12->460. Seven symbol positions and the finite
string serialization derive solely from the independent original-ASM link.
Every other loaded byte, definition and address is preserved. All 189,088
protected GameData bytes and 720 data owners remain exact. Four image controls
reject target, neighbor, extent and unrelated-header corruption.

Predicted/production ELF SHA-256:
e7b3fe52dda7c2f6a638be05408462b985f686f9902b70ee40381d02ddeae5d0.

## Replay, documentation and continuation

The15-file tools packet runs in the primary root and a separately populated
sibling overlay. Fresh pre-install suites have four tests total and nine
identical report rows, with closed import/data roots and zero comparison
exclusions. Per-run debug timestamps are validated as provenance, rather than
claimed identical between runs. Installed suites verify actual production
words/object/ELF, source, native behavior and the retained strict-image proof.
The unchanged strict-image qualification is explicitly fingerprinted reuse
where applicable. Shared tools checks pass.

Tools commit precedes consumer commit. Root README changes only aggregate
matching rows; detailed recovery stays here. The scoped graph refresh retains
prior IDs and unchanged definitions; it is not full-corpus re-extraction.
The final committed bank and replay remain the continuation authority.

The host sibling has only .codex and archived recomp_scene output, with no
active root Git/CMake project. Both inspected archived func_151C8FCC outputs
have SHA-256 2c8a1d80f4dede2037d0326e4b4b6c8041f1ed8c2e4b0870a074d587f2e04c68.
They are references; no host transfer or runtime parity is qualified. No host
edit, Release build or launch occurred. The dirty real tools sibling and all
private banks are preserved. No Claude call was attempted or completed.

Continue the Game matching queue toward 90%, retaining unresolved
func_1517F564, func_151895F4 and every other private candidate. Keep the wider
goal active.
