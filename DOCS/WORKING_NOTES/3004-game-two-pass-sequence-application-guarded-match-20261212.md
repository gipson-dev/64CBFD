# Game two-pass sequence application guarded match

Verified: 2026-12-12. Target `func_15020EC4`, VA
`0x15020EC4..0x1502178C`, ROM `0x4E374..0x4EC3C`, owner
`game/generated_49D30`, source `conker/src/game/generated_49D30.c`.

The zero-return placeholder is replaced by the complete live-channel and camera
application routine. The recovered interface is `void(s32 group)`: inactive
retail paths do not define a return value and all four C/assembly callers ignore
it. The original address name remains useful for cross references. Local types,
field names and comments describe the channel behavior. Both owner forwards
become typed void declarations. The separate `game_45B80.c` owner changes only
its corresponding forward declaration.

## Recovered behavior

The enabled byte must equal one. The routine then clears the dispatch gate,
selects a camera channel when the cached byte is 255, and traverses the live
channel count twice. Pass zero processes non-camera descriptors; pass one
processes cameras. Two unsigned 16-bit channel gates must both be nonzero.
Eight-byte descriptors and 0x44-byte applied-value records retain their literal
strides. Count reloads remain on their original paths.

The selected camera can receive command five and the preparation call before
its packet is updated. Three parameters use -9999.0f as an absent sentinel;
other values are clamped in place to [-20,40]. Camera modes support a signed
channel reference, an unsigned actor lookup, an unsigned linked-object lookup,
and direct rotation. The linked focus-height sum uses integer addition before
float conversion, while actor/channel modes retain their original float
association. Null focus lookups skip command seven. Unknown modes preserve
their stale packet fields and still follow the original command gate.

Linked-object channels clear the status byte and perform both literal 0x7F
flag-mask stores. They write truncated halfword coordinates, three rotations,
optional scale values multiplied by 0.01f, and a clamped intensity byte. Actor
channels retain the three-argument call even when lookup returns null. Type
four keeps the three actual private word stores, without inventing a published
effect. Type five submits signed truncated coordinates and two integer scale
arguments only when its parameter is at least one. Completion sets the global
dispatch gate to one.

Checking literal assembly exposed an m2c HI/LO label projection error: actor
focus X, Y and Z are distinct writes at `D_800C3620`, `D_800C3624` and
`D_800C3628`. The recovered C uses those three addresses. Their offsets from
`D_800C3600`, and the gate/count overlap within its existing retained tail, are
verified against the actual ELF. The native fixture uses real shared alias
storage rather than separate globals for those overlapping addresses.

## Source shape and guarded matching

The complete C naturally emits 562 words and the original 200-byte frame under
the existing main O2/g3 MIPS2/O32 no-unroll profile. Removing two redundant
named address holders closes the first complete screen's 564-word/208-byte
shape. No source padding, invented frame field, volatile workaround or frame
replacement is used. The Makefile stays unchanged. Both existing profiles and
the previously qualified coordinate-helper/cache selections remain intact.

There are 146 unchanged raw words and 416 expected-word/binding guards. The
bound raw image already agrees at 147 positions; one equal word still needs
its original relocation identity restored. All 1,301 previous owner rows form
an identical prefix. The fitted body matches all 562 retail words, with no
insertions, omissions, retired guards or slot growth. Closed private captures
map raw homes 0x78/0x7C to retail 0x7C/0x80, the real triplet
0xAC/0xB0/0xB4 to 0x94/0x98/0x9C, and pass 0xC4 to 0xC0. Incoming
argument and saved-register slots agree naturally.

The four new compiler pool words exactly reproduce the immutable sentinel and
three 0.01f words at `0x800969F0..0x800969FC`. No data is appended. Both full
owner padders equal an independent original-function substitution. All 56
primary neighbors stay fixed in both raw profiles; the secondary owner's 16
payloads and pools agree, and its whole padded object is byte-identical.
Twenty-six external bindings and 70 relocation records pass 16 GNU links.
Rebases preserve true packet-member offsets and their shared HI carry while
other binding groups move independently. All 834 stale-word/binding controls
and three replacement/stub controls reject bad inputs.

Twenty-three SDK pins and three wrong interfaces produce 52 hard compiler
rejections. Seventeen effective instruction/access controls also pass. The
positive full owner compiles quietly. Existing secondary-header CRLF warnings
remain present and unchanged; shared headers are not normalized incidentally.

## Execution evidence and limits

The independent bitwise reference passes 352 ordinary guest cases and 704
original/raw runs. All 87,612 public bytes, float bits, command snapshots and
saved registers agree. Cases include both groups, counts through 255, all
descriptor kinds and camera submodes, signed reference extremes, null lookups,
provider mutations, sentinel/clamp boundaries, quiet NaNs, infinity and signed
zero. The cases reach 546 of 562 retail words. The other 16 are duplicate
fall-through instructions around branch-likely paths; literal body checks
retain them.

Shadow expression checks treat initialized public float inputs independently
along bounded concrete control paths. FP associations, symbolic comparisons,
integer casts, call arguments, packet snapshots, final expression bytes and
each byte's write sequence between calls agree. Only the two operands of
finite add/multiply may commute. Disjoint writes can reorder within one call
epoch. This is not arbitrary-pointer/control enumeration, FCSR or raw complete
fault-state proof. The first fixture's global-store total-order assertion was
too strict for independent scheduling; the corrected byte/call observations
preserve each actual byte obligation, including both idempotent flag stores.

Original/fitted execution fires 360 actual access cuts and compares complete
literal states. Another 224 private descriptor/value/gate aliases produce 210
returns and 14 identical assertion outcomes. These aliases are binary-only.
The complete four parent images match ROM. Their authentic JAL-delay windows
pass 156 cases and 468 original/raw/fitted runs, including the selected-group
and three zero-group argument assignments. Full parent execution is not claimed.

Fresh literal retail runs supply 85 complete native vectors. Root, typed caller
and driver compile as three actual SDK32 translation units at O0, O2-LTO and
O3-LTO. All 765 calls pass strict aliasing, UBSan traps and fatal LTO type
errors. Explicit scalar/pointer codecs compare every initial/final public byte
and command snapshot, with contiguous typed-bank canaries and real packet
aliases. No NaN or pointer masks are used. Eight defined C controls fail with
mismatch codes. Providers are explicit opaque interfaces; their complete
behavior, asynchronous access, hardware and gameplay remain outside this proof.

## Complete image, adoption and continuation

The isolated actual Make executes three IDO invocations and seven owner-recipe
stages for the two affected owners. The independent original substitution and
complete ELF predictor account for exactly 1,749 changed bytes: 1,678 target
code bytes and 71 metadata bytes, with ten closed symbol-order changes. There
is no ELF growth or section exclusion. All 5,947 other named functions and
189,088 protected bytes across 720 owners remain fixed. Five corruption controls
reject undeclared changes.

The normal production plan retains exactly 705 compiler commands and no
force-old overrides. Actual production executes them, audits all 1,455 objects
and finds every other 1,454 whole-byte identical, including the secondary owner
and debugger metadata. The map and conversion rows stay fixed. The linked ELF
equals the independent prediction, and the next build requires zero compiles.

The sealed 15-file `game_sequence_apply_15020ec4_match` family passes all eight
roles in both tools namespaces before and after installation. Every cold setup
executes all ten real qualification modules. Installed source roles run against
pinned contexts during production; the unchanged eighth image check runs only
after production passes. Shared checks pass, with 10,702 unchanged helpers and
fixtures freshly fingerprinted. Previous unchanged broad suites are explicitly
reused. The isolated sibling namespace uses 2,972 independent copies of
identical real-sibling files plus 7,903 frozen dependency links; all 358 real
sibling dirty states remain preserved.

The independently read-back private archive is `private-bank-v39.zip`, SHA-256
`237af4c1cfad94582e293d873d0726f328c769b36e10136859bc5fe26492c6db`. All planned overwritten outputs are detached from
frozen hardlinks before installing the two source files and guard suffix.
Primary source SHA-256: `2aaea74f5160982aa45b43b2b3faf5b3d8262a0ace7172ce85f4e41bb73811b1`. Secondary source:
`b0d4f79b7902c9d2ba65d3c09e0ec78031137d89e00d527d0e6bf0c2b81275f2`. Padded primary owner:
`09096e38ab2fb3a04ce739316360767b8760ac7f78337122436742f0568e32ae`. Production ELF:
`1b907199c763c56a6d8d527bdb70b0c9c5a6acf3a69685c0b8f31b035c812d8f`. Graph publication, tools-first local commits and
the final independently read-back archive accompany the checkpoint.

Fresh production recount is **4,965 / 5,527 (89.83%)** overall and
**4,292 / 4,854 (88.42%)** in Game. Init is 492/492, Debugger 181/181 and
address drift zero. There are 562 converted functions still different. The
intermediate 90% threshold needs ten more matches; the active 95% threshold
of 5,251 needs 286 more. This checkpoint keeps the wider goal open.

The sampled sibling-host routine remains an empty stub without active build
provenance. Automatic transfer is not applicable; host files, Release and saves
remain untouched. Routine local evidence settles this function with zero
Claude calls. No remote push is made.

## Continue the wider goal

- [x] Recover, qualify, bank, adopt and recount `func_15020EC4`.
- [ ] Query and qualify `func_1502178C`, then continue ordinary Game matching.
- [ ] Keep N330/N332/N339/N344 private and uncredited; retain final27 ASM boundaries.

Preserve banks, baselines, failed screens and live sibling work. The next
candidate receives no credit until all its acceptance gates pass.
