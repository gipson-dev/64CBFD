# Game staged coordinate transition: `func_1511F4D0`

Date: 2026-12-06. Accepted after production and installed replay gates.

The zero-return placeholder in `conker/src/game/generated_142560.c` is replaced
with the semantic four-record coordinate transition. The linked function is
byte-exact across all 166 words. Total matching is **4,885 / 5,525 (88.42%)**,
Game **4,212 / 4,852 (86.81%)**, zero address drift, 640 still different.
**88 more** matches are needed for the active 90% goal: 4,973 / 5,525.
Init and Debugger remain fully matched.

## Recovered routine and ABI

VA `0x1511F4D0..0x1511F768`; ROM `0x14C980..0x14CC18`. Body and layout:
166 words / 664 bytes, no extra alignment. Callback
`void func_1511F4D0(u8 *record)` is registered at `D_80088C90[64]`,
VA `0x80088F90` / ROM `0x22DA50`, and receives four adjacent `0xA0` records.
It reads scale `+0x30`, signed size `+0x3C`, flags `+0x73`, cached origin
`+0x7C` and packed progress `+0x84`.

Flags' low two bits select the mode. With bit 2 set, mode 2 becomes 0 and
mode 1 becomes 3. A zero origin captures signed coordinates at `+0x10/+0x12`;
mode 3 initializes both progress values to 13, other modes to 0. Zero remains
a sentinel even when both captured coordinates are zero.

Opening advances the first stage, starts the second when the first reaches 9,
and clamps both at 13. Closing advances the second down to zero, then closes
the first when the second falls below 4. Signed ticks come from `D_800BE9E4`.
Explicit unsigned arithmetic preserves retail word wrapping. Three signed
divisions by 13 produce halfword outputs at `+0x12/+0xB2/+0x150/+0x1F0`;
the second uses inclusive span `span + 1`. Packed progress masks both halves,
and the two flag stores retain their order.

## Complete source-to-machine correspondence

The selected source emits 166 words with four binding instances: both tick
HI/LO pairs at their original sites. **61 direct words and 105 relocation-aware
expected-word guards** recover register allocation, schedule, frame allocation
and initialized private coordinate homes. Raw frame 32 corresponds to retail
frame 40. No insertion, omission, optimization attribute, invented padding,
volatile field or inline assembly is added.

The certificate explores 32 symbolic paths and requires both exact 153-word
reachable sets internally. Other words and ordered FP environments remain
symbolic. The other 13 instructions are a static dead instruction and
constant-divisor trap/overflow arms; every original word remains linked.
All private coordinate reads follow in-bounds initialized stores; private
addresses never escape. A fresh frame is disjoint from valid public objects.
Versioned public reads retain uncertain aliases and cannot forward past an
unresolved overlapping store. Public write values/order, saved GPR/FPR/SP/RA,
ordered FP operations/environment and HI/LO agree.

The original integer-to-binary32 conversion, multiply and truncation retain
literal operand order. No FP commutation is used. Raw private-frame bytes,
raw fault prefixes and all volatile return registers are not claimed identical.
Complete dispatcher CFG liveness proves that both real sites ignore volatile
results. Native checks cover defined finite casts; guest bit-pattern checks
use a masked reference backend without console NaN/denormal/trap claims.

One tools-disabled packet-only Claude advisory was independently reconciled.
It found no semantic C defect and recommended enforcing coverage inside the
certificate and making concrete-offset assumptions explicit. Both checks were
added; fresh full replays passed in both tools namespaces. A test preparation
dependency was corrected before these final replays; candidate C was unchanged.

## Validation and linked scope

- Guest: 1,408 cases / 4,224 runs; all 153 reachable words, all 256 flags,
  four rounding modes, two guest stack phases, wrapping/clamp boundaries and
  zero origins. Ordered FP operations and all 644 public bytes agree.
- SDK32 native: 1,180 unique defined finite inputs / 9,440 direct and volatile
  calls, O0/O2/O3/LTO, four typed records, strict aliasing, UBSan traps and LTO
  type checks. Complete transcript 1,548,160 bytes/profile, SHA-256
  `04673d79ce8784aad08a220b29ba0b14fffeafcdfe20e03897a3dcb79caf3c97`.
  Five normally returning source controls and 64 FP known-bit checks pass.
- Full original `func_15113E54` dispatcher: all 127 words, 192 scenarios /
  576 runs, both `0x15113EE8/0x15113FC0` sites, 570 child calls and 34 skips.
  Public state, FP, HI/LO and call sequence agree.
- Literal padded fault prefixes: 26 access cuts, 39 sparse byte faults and
  six invalid record/stack pairs; complete register/memory/access prefixes agree.
- Both complete owner padders equal independent original substitution.
  All 83 neighbors, ten GLOBAL_ASM references and other pools stay fixed;
  register metadata and stale expected words/bindings are checked.
- 32 actual GNU links exercise both tick HI/LO pairs across signed-carry seams.
- Actual five-stage recipes and three independent full-image links reproduce
  the baseline and the original substitution. Production rebuild uses one
  IDO invocation for one owner; all 712 production objects are audited.
- Strict complete ELF prediction: **451 changed bytes = 449 target code +
  2 symbol-size bytes**, zero exclusions/growth/symbol-string permutation.
  All 5,948 other named functions and 189,088 protected bytes / 720 data
  owners stay fixed.
- Six public test groups pass before/after installation in both namespaces;
  shared tools smoke checks pass. The real dirty tools sibling stays untouched.

Root README changes only Total/Game matching rows. Scoped Graphify AST
reconciliation retains all old IDs and all 83 neighbor qualifications; it is
not full-corpus extraction. Detached hook producers are observed through exit.
No host edits/builds/launches, frozen Release changes or gameplay acceptance.
Tools commit precedes consumer commit/pin; no remote push.

## Fingerprints and next function

- Selected source: `90230168bad3aad818529d7639d5e9ab1f311e5bd8cf45784be457d70825b4a3`.
- Raw owner: `c19e61d2966c9f368a12ebaaa149b95b9671269d2efeb7385953b93f38410def`.
- Padded owner: `ba3331d920d52661970cf1c842c0a4955cbca60d5c6a6044b7bd8a18f46fc7f5`.
- Guards: `c6668a1558134ce015c0f9ef29c8ba373923de0599967a7269c5b610e0feae0e`.
- ELF: `1accba04a76c907de6785778da244085615e3e2c9392454fa66ab6f54afc1235`.

Private bank: `conker/build/game-next-function-1511f4d0-n265-private/`.
Public suite: `tools/tests/test_game_staged_coordinate_transition_1511f4d0.py`.
Next read-only lead: `func_1511F990` in `generated_14CE30.c`, 162 body words /
164-word slot with two alignment words, no frame or calls. Body
`0x1511F990..0x1511FC18`, layout through `0x1511FC20`, ROM
`0x14CE40..0x14D0C8`. Original/ROM/Graphify census is banked; no candidate or
credit yet. Fresh freeze in `game-next-function-1511f990-n266-private` next.

## Material helper remains private and uncredited

`func_1511A494` has 27 source screens, including v38/v39/v40. Its full
162-word resource resolver leaves extent unwritten for invalid IDs and both
allocation failures. With a second FD index, original reads old `SP+0x60`;
raw C reads `SP+0x3C`, producing different secondary addresses in three failure
scenarios. Successful-write guest/native results do not close that physical
lifetime. Do not initialize extent to zero or exclude failures to claim a match.
All 471 independently banked N264 artifacts remain unchanged in
`game-next-function-1511a494-n264-private/progress-bank-v43`.
