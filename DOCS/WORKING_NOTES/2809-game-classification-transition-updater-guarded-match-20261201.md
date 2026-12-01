# Note 2809: Classification transition updater guarded match

Accepted 2026-12-01. `func_15158D2C` in
`conker/src/game/generated_185560.c` matches all **158 retail words** and
the **80-byte retail frame**. Semantic C emits **148 words directly**.
Ten expected-word guards normalize only its private frame and byte snapshot
locations, from the compiler's 72-byte frame. No instruction insertion or
omission, compiler-profile change, public instruction rewrite or relocation
change is involved.

Production: **4,784 / 5,525 (86.59%) total**, Game **4,111 / 4,852 (84.73%)**;
Init 492/492 and Debugger 181/181. Zero address drift, 741 different, and
**189 more** to the 90% threshold of 4,973/5,525. Conversion rows stay unchanged.

## Registered ABI and behavior

Original VA `15158D2C..15158FA4`, prepared `1861DC..186454`, SHA-256
`9fb08def87636b0ed10bc5e22cfcb741d0b52127df757f93b97a4e75b4272a1f`.
No direct Game JAL references exist. Its sole aligned pointer is prepared
2308C0, VA8008BE00: offset0 of type46's 52-byte D_8008B4A8 descriptor.
The measured ABI is **`void func_15158D2C(OwnerEffectRecord15158BD0 *)`**.
The old `s32` zero-return stub was misleading: the original dispatcher
ignores V0, and this routine leaves provider/temporary values there without
defining a return. The existing struct115 offset0 callback is also typed void.
The original 65-word constructor15158BD0 allocates type2E and initializes
the same 0x58-byte record. It and the full74-word dispatcher151670C0 remain
byte-exact. The registered dispatcher window15167168..15167178 executes
against both original and selected streams over16 cases.

Five old classification bytes at +2C..+30 are captured before any helper.
Class0 uses15159084; class1 uses15159120 only when refreshed class0 is zero,
otherwise2. Class2 uses1 for the class0/class1 zero case,15159184 for the
remaining class0-zero case, otherwise0. Class3 uses15159230 with the retained
position and prior class3. Three float words are copied from the reloaded
owner's +14/+18/+1C into record +20/+24/+28. The final state uses151592B8;
the existing record member named `zero` is this fifth classification byte.

When enabled bit0 is set, the refreshed five states form a bitmask with group
offsets0,3,6,9,13. The routine scans all28 transition rules. A signed-byte
handler of -1 skips a rule. Otherwise all saved-state bits must be contained
in the first D_800A6200 mask, and all refreshed bits in the second, before
D_8008AFD0 dispatches the handler. The selector at +1D and table entries reload
on each iteration; callbacks can change later decisions. The refreshed mask
and the five saved states retain their original lifetimes across callbacks.

The initialized code bounds are2,2,2,3,4, giving shift counts at most17.
Portable C/native qualification uses that domain and valid selectors0..4.
The original constructor and classifiers establish those values. Additional
arbitrary-byte shift cases qualify emitted MIPS low-five-bit behavior only;
they are not claims about portable C shifts outside the initialized domain.
All140 retail selector-row bytes are -1 or valid indices into23 handlers.

## Private storage proof and validation

The ten guards change prologue/epilogue frame deltas and eight SB/LBU offsets.
All other156 positions apart from those frame words have the same instruction
operation/register roles; all public/control/FP instructions and eleven
relocations are identical. The checker builds an injective, in-bounds mapping
for saved-register/outgoing-home bytes and the four spilled snapshots. Every
snapshot is initialized before any branch or loop read. SP never escapes and
no other instruction writes it. All saved GPRs restore their original values;
no target instruction writes F20..F31 or FCSR control registers.

This is a step-induction proof, including every loop iteration and arbitrary
o32 provider step. Identical predicates, public reads/writes and call arguments
follow without enumerating a finite subset of the 28-iteration paths. Scope:
valid ordinary public objects disjoint from callee-private storage, normal
o32 providers preserving saved registers, and no observation of unescaped
private bytes. Asynchronous/MMIO/fault-prefix behavior is not qualified.
Six effective proof controls reject private-slot, public-field, branch,
SP-escape, frame and saved-register defects.

- 520 differential guest executions cover260 independent model cases,
  disabled/enabled states, no/all/selective handlers, exact and missing-bit
  rule masks, and provider changes to owners, classifications, live selectors,
  rule masks, row pointers and handler pointers. All public bytes, arguments,
  record snapshots and public access order agree. Another128 executions use
  all five original classifiers, including sentinel-height/type cases;
  64 arbitrary-byte executions are guest-only. Six defective guest variants fail.
- Extracted SDK32 C passes **780 executions** at O0/O2/O3 with UBSan, strict
  aliasing and no inlining. Complete record, both actor, rule, selector, row
  and handler bytes are checked, with exact record snapshots before providers.
  Float copies include signed-zero, subnormal and NaN bit patterns. All seven
  defective C variants fail, including changed old/new masks and a cached selector.
- Both complete padders equal an independent original-ASM substitution.
  All **36 neighboring functions**, their bindings and literal pools remain
  unchanged. Both padders reject a stale expected guard word. Six GLOBAL_ASM
  neighbors remain in the owner.
- Actual five-stage asm-processor/IDO/postprocessor/padder/assembler Make
  passes at stock O2/g3/mips2/o32. Every compact byte is predicted, including
  40 source timestamp records. Sixteen actual GNU links qualify all eleven
  relocations, including six HI16/LO16 sites and five direct calls.
- Original-ASM and actual-C complete links are identical. The production ELF
  equals the independent every-byte prediction, with **zero exclusions**.
  Exactly **523 bytes** change:499 target-code bytes and24 derived symbol/string
  bytes. Three symbol positions move; every definition except this function's
  extent is preserved. No growth, unrelated code/address, conversion-row or
  data change. All189,088 protected GameData bytes and720 owners stay exact.
- Both primary and isolated tools roots pass pre-install and installed suites:
  four fresh tests per phase, seven/five equal reports and zero exclusions.
  Selected-root dependency closure and shared tools-check pass. Unchanged
  neighbor receipts are reused by fingerprint, not claimed as fresh broad suites.
  Fresh committed replays and six drift controls close the final bank.

ELF SHA-256: `1343a076a79416b777e5acd3e0b9fbf1e7aa35092624684540975ec7afa4a96e`.
Source SHA-256: `2816a883095ac36397c2980de8555ea22ca817d278960e96650b94e17a752a9f`.
Padded owner SHA-256: `44f0332e9128e92dc95d91e3d3bad2c924e59b9723e916eb95e56d6fb8ae5fc7`.
Tools commit: `167ef68bcb4b2a2db03363bdbfb9dc4d075f277f`, before consumer.
Evidence: `conker/build/game-classification-transitions-15158d2c-n159-private/`.
Replay prefix: `game_classification_transitions_15158d2c`.

Graph refresh preserves every prior ID and reconciles all31 current C
definitions, including the K&R constructor. It is a scoped refresh, not a full
corpus extraction. Earlier banks and the real dirty tools sibling remain
preserved. No Claude call was needed. The host archive was checked read-only;
no host edits/builds/launches, Release frozen. Retail matching is separate from
host/gameplay acceptance. Root README receives aggregate rows only.

Under the existing old-build cleanup authorization,94 large native probe files
from seven completed ancestor checkpoints were NTFS-compressed. Their hashes,
sizes and timestamps are unchanged; no deletion/move or active-candidate change.
The audit records182,116,352 more free bytes, about174 MiB.

Next qualify the167-word/frame48 `func_15158684` in this same owner. Its opening
copies a three-word state and uses the tick remainder plus an unrolled update
loop. Recover the full suffix and ABI before choosing a body; preserve all
parked candidates. The90% goal remains active.
