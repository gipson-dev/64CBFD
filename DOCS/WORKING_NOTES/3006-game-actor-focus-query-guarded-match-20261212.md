# Game actor focus query guarded match

Verified: 2026-12-12. Target `func_15021DB8`, VA
`0x15021DB8..0x15022024`, ROM `0x4F268..0x4F4D4`, owner
`game/generated_49D30`, source `conker/src/game/generated_49D30.c`.

The three-word zero-return placeholder is replaced by the complete channel
focus/output query. Its six-argument API is
`s32(f32 *first, f32 *second, f32 *third, f32 *focus, s32 actorIndex, s32 group)`.
The original address name preserves cross references. The source names its
minimum eight-byte key view and three observed direct-output float fields;
the latter replace bytes in the existing local retained area without changing
the 0x44-byte record layout. No shared header or other C owner changes.

## Recovered behavior

The enabled byte must equal one. The routine captures the unsigned channel
count, then scans two-byte gates and eight-byte descriptors. The first active
type-two descriptor whose unsigned argument equals the SDK actor's unsigned
identity byte wins. Actor records retain the 812-byte stride and byte 0x3B.
No match, no channels or a disabled group returns zero without output writes.

Header byte two selects a preferred key unless it is 255. That key's signed
byte reference chooses XYZ from the applied-value bank; its signed halfword
height is converted to float and added to Y. The focus triplet is written in
XYZ order, retaining the actual value-bank reloads after the preceding stores.
This path returns zero and leaves the three scalar output arguments alone.

Otherwise header byte one selects the fallback key unless it is 255. A zero
fallback reference writes the three scalar outputs from record offsets
0x28, 0x24 and 0x2C, respectively, then returns one. A nonzero fallback
reference writes camera fields 0x2F8, 0x2FC plus signed key height, and 0x300
to the focus triplet, then returns zero. If both header selectors are absent,
all three focus coordinates become -99999.0f. The recovered SDK camera
definition and full unsigned/signed widths are retained.

The tables keep their actual 120-byte row stride. The two applied-value
pointers at `D_800C3958` precede `D_800C3960` by eight bytes; both retain
their measured offsets 0x2D0 and 0x2D8 from `D_800C3688`. The immutable
literal at `0x80096A10` is `C7C34F80`, exactly -99999.0f.

## Natural shape, owner and guarded matching

A standard counted `for` loop naturally emits all 155 words and the original
eight-byte frame under the existing main O2/g3 MIPS2/O32 no-unroll profile.
The saved S0 slot at SP+4 and incoming A0 home store agree directly. There
is no source padding, invented frame field, frame replacement, inserted or
omitted instruction, profile change or slot growth. The existing FFE8 and
20878 auxiliary selections stay in place.

Twenty-five raw words remain untouched and 130 expected-word/binding guards
normalize register scheduling, loop layout and the literal binding. All 1,981
previous owner rows remain an identical prefix, producing 2,111 owner rows.
The complete function fits its original slot. Seventeen effective instruction,
ABI and access controls reject wrong inputs, including three additional gate
width witnesses. The captured count is measured as one read on enabled paths.

Both raw profiles preserve all 56 other function payloads and bindings. The
old 48-byte pool prefix stays fixed; the new compiler literal matches existing
protected data and is not appended to the image. Both real owner padders
equal an independent original-function substitution, including the whole
padded object and pools. Ten bindings and 24 relocations pass sixteen GNU
links with independent rebases and the real table offsets/HI carries retained.
All 262 stale expected-word/binding checks and three replacement/stub controls
reject bad inputs. Twenty actual SDK layout pins pass quiet IDO and native32
full-owner compiles; 46 wrong-layout/interface controls fail. Cold runs freshly
recheck all twenty pins and explicitly reuse those unchanged rejection receipts.

The first typed screen was 154 words/frame16. Shared address expressions
closed the frame; the accepted `for` form also closes the word count. Another
155-word form changed the following function's register allocation and was
rejected by the complete-owner check. The accepted form leaves that neighbor
fixed. The m2c projection also expressed a two-byte gate step as `u16 * += 2`;
the literal recovery uses `active++` to preserve the actual two-byte step.

## Execution evidence and limits

The independent bytewise model passes 188 cases and 376 original/raw runs.
Every one of 105,228 public bytes, float bits, return values, ordered output
stores and saved ABI values agrees. Cases include empty/disabled groups,
counts through 255, gate/kind/identity exclusions, both groups, unsigned header
extremes, signed references -128..127, full signed heights, overlapping outputs,
source-field aliases, signed zero and quiet-NaN copies. They reach 154 of the
155 retail words; instruction index 147 remains covered by complete literal
body checks rather than a runtime coverage claim.

Independent expression tags cover public floats and signed height inputs on
bounded concrete pointer/control paths. Signed-halfword-to-float conversion,
FP association, final symbolic bytes and each byte's write sequence agree.
Only finite two-operand ADD commutation is allowed. This does not enumerate
arbitrary pointer/control inputs or prove all-input FCSR behavior.

Original/fitted execution fires 124 actual access cuts and compares complete
literal state. Another 260 private output/gate aliases produce 248 returns
and twelve identical assertion outcomes. These aliases are binary-only VM
evidence, not portable C or hardware-fault claims. The first expression
fixture lacked four bytes before its value bank for one alias; the fixture
was extended with canaries and the full model/proof rerun. Both the failed
diagnostic and corrected evidence remain retained.

The repeated full-ROM census finds one aligned direct caller and no aligned
pointer literals. All 1,293 words of `func_15038620` agree with ROM. Its actual
28-word setup/return window passes 36 cases and 108 original/raw/fitted runs.
All six full-word O32 arguments, the group-zero stack argument, actor-index
delay store, return branch/store and direct-output copies are checked. Entire
window memory and saved ABI agree. The nonzero parent RA temporary is an
explicit entry precondition; full parent execution and its return ABI are
not claimed.

Fresh retail vectors supply 63 native cases and 567 calls. Root, typed
direct/indirect caller and driver are three actual SDK32 translation units
at O0, O2-LTO and O3-LTO. Strict aliasing, UBSan traps and fatal LTO type
errors remain enabled. Codecs compare all 105,228 public bytes and the return
without output or NaN masks, using real actor arrays, 30-element table rows,
float output arrays and contiguous typed canaries. Defined scalar-output
aliases to actual float fields are included. Guest extended-row indices and
cross-field focus aliases remain separate binary evidence. The complete SDK
camera object is allocated; its tail beyond the 1,024-byte guest observation
is additionally checked unchanged. Six defined C mutations fail with mismatch
codes. Hardware, gameplay and native physical guest-stack correspondence are
outside this qualification.

## Whole image, adoption and continuation

Actual isolated Make executes two IDO invocations and four owner recipe
stages in 23.19 seconds. Its linked ELF equals both an independent original
substitution link and an independent complete-image prediction: 477 changed
bytes, comprising 475 code bytes and two symbol-size metadata bytes. There
are zero symbol permutations, no image growth and no exclusions. All 5,947
other named functions, all 1,455 objects (other 1,454 whole-byte fixed), and
189,088 protected bytes across 720 owners are audited. Five corruption
controls reject undeclared image changes.

Normal production retains all 705 previous compiler commands, with no new
profile or force-old override. It executes in 392.62
seconds, reproduces the selected raw profiles and padded owner, and matches
the complete prediction. The map and conversion rows stay fixed; the next
ordinary build needs zero compiles. A fresh ELF recount confirms the result.

The final fifteen-file `game_actor_focus_query_15021db8_match` family passes
eight tests in both namespaces before and after installation. Each cold setup
executes nine real qualification roles. One packaging attempt omitted a
required fresh source-shape receipt; its task files, replay and logs are
retained, and the revised runner measures that receipt before continuing.
Installed source roles run against the pinned compiler context while production
builds; the eighth exact image function runs only after production passes.
Shared checks pass, with 10,735
unchanged helpers/fixtures freshly fingerprinted. Prior unchanged broad suites
are explicitly reused. The isolated sibling namespace uses
2,972 independent
identical-sibling copies and 7,936
frozen dependency links. All 358 real sibling dirty states remain preserved.

The independently read-back private bank is `private-bank-v35.zip`, SHA-256
`57efbeec7a00e4deb7d301bb7f0fbead41c18a988641fdf0396aad87b615426a`. Every planned overwrite is detached from frozen
backings before atomic installation. Final source SHA-256:
`a2374012b4b4fff155375267eadbd0ca7d45ad4c7f505f5bbfe8315dc706b14a`. Padded owner: `bb84406734953cc1a8cc7a9b183ea78a15bbacb0f6e1e093eb75024bddeae7ca`.
Production ELF: `778c0afa4151454a3ba6c33b3defc6b4f6bf03b9044aede9b19a9bba98594ce2`. The closing checkpoint records
graph publication, tools-first local commits and a final read-back archive of
every fresh post replay file and final task file.

Fresh production recount is **4,967 / 5,527 (89.87%)** overall and
**4,294 / 4,854 (88.46%)** in Game. Init is 492/492, Debugger 181/181,
address drift zero, and 560 converted functions remain different. The
intermediate 90% threshold needs eight more; the active 95% threshold of
5,251 needs 284 more. The wider goal remains open.

The sampled sibling-host routine is an empty stub without established active
build provenance. Automatic transfer is not applicable. Host files, Release
and saves remain unchanged. Routine evidence settled this function with zero
Claude calls. No remote push is made.

## Continue the wider goal

- [x] Recover, qualify, bank, adopt and recount `func_15021DB8`.
- [ ] Query and qualify `func_15022BA4`, then continue ordinary Game matching.
- [ ] Keep N330/N332/N339/N344 private and uncredited; retain final27 ASM boundaries.

Preserve banks, baselines, failed screens, contexts and sibling work. The next
candidate receives no credit before its complete acceptance gates pass.
