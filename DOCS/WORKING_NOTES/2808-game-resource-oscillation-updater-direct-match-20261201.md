# Note 2808: Resource oscillation updater direct match

Accepted 2026-12-01. `func_151596BC` in
`conker/src/game/generated_185560.c` now emits all **117 words directly from C**,
with its original **56-byte frame**, eight relocation sites and **zero guards**.
No inserted/omitted words, compiler profile or build-tool changes.

Production: **4,783 / 5,525 (86.57%) total**, Game **4,110 / 4,852 (84.71%)**;
Init 492/492 and Debugger 181/181. Zero address drift, 742 different, and
**190 more** to reach the 90% threshold of 4,973/5,525. Conversion rows and
the denominator stay unchanged because the replaced body was a C stub.

## Interface and recovery

Original VA `151596BC..15159890`, prepared `186B6C..186D40`; SHA-256
`c8b740ff70aecb11d978a9e1dddc1b3f7ea34e75e42ff8db74f92f3a7344fd00`.
The recovered ABI is `s32 func_151596BC(u8 *owner, u8 *workspace)`.
Retail homes the second argument but does not read it. The result is an
initialized/conditionally cleared byte, returned as zero or one in V0.

The direct caller is the original 74-word `func_15159594`, at JAL 151595B4.
The complete aligned-pointer census also finds entry 4 of `D_80089760`,
VA 80089770/prepared 22E230. The original dispatcher window
15130A0C..15130A50 indexes this table with the signed owner byte at +72,
passes owner and SP+48 workspace, and consumes the returned status. Both
original caller paths are executed against retail and selected C streams.

Two phase bytes at AC/AD advance with signed rates at AE/AF and repeated
32-bit tick reads from D_800BE9E4. Their wrapping low-byte results select
`func_151423D8`, a 256-step cosine lookup over the original 65-entry
D_8009A220 quarter-wave table. Subtracting 64 produces the shifted wave.
The recovered payload type documents its actual 0x28-byte layout at +A8.
Its center and two radii update owner scalars at +38/+3C.

Positive +5C is clamped by payload +10, then scaled by payload +14. Two
further phase bytes at payload +18/+19 use unsigned rates +1A/+1B; their
scaled waves update owner +4C/+54. Flag 2000 enables a comparison of payload
+24 with owner +44 plus +50 and can clear the returned status. Field names
describe these observed scalar/offset operations; broader gameplay meaning
has not been established. The distinct existing MotionPayload1515A11C is
preserved because its tail has a different layout.

The useful source discriminator was forming the byte-offset payload pointer
before the first lookup, which recovers its saved-register lifetime. A final
expression order change also recovers retail's floating add operand order.
The complete raw bytes and relocation bindings are identical; there is no
instruction-rewriting proof to substitute for that identity.

## Qualification

- All 117 raw instructions and all eight relocations equal independent
  original assembly. An exhaustive destination audit finds no writes to
  F20..F31 or FCSR control registers. The original calls/branches/delay slots
  and floating operation order are preserved. Six word-corruption controls
  reject drift. Native/guest IEEE-single screens do not emulate full FCSR.
- 1,030 guest executions cover 515 independent state-model cases, all phase
  seeds, signed/unsigned byte rates, low-word products through INT_MIN and
  FFFFFFFF ticks, wrapping, provider changes, zero/negative/positive and
  subnormal heights, clamp boundaries and threshold equality. Full public
  memory, call arguments/results, pre-provider snapshots, access order and
  saved state are checked. Another 512 executions connect the original
  27-word cosine routine. The original direct and registered caller windows
  each cover 16 cases against both streams. Six defective guest variants fail.
- Actual extracted SDK32 C passes **1,545 executions** at O0/O2/O3 with
  UBSan, strict aliasing and no inlining. All owner bytes, tick state and
  pre-provider snapshots are checked against independently ISA-validated
  rows. All six defective C variants fail. The native entry realigns its
  stack, and guest fixture objects are explicitly disjoint from private stack.
  Signed versus unsigned first rates alone cannot be distinguished after a
  modulo-256 update; instruction identity establishes the recovered LB ABI.
- Both complete object padders equal an independent original-ASM
  substitution. All **36 neighboring functions**, their bindings and literal
  pools remain unchanged. This owner retains six GLOBAL_ASM functions.
- The actual five-stage asm-processor/IDO/postprocessor/padder/assembler
  recipe passes at stock O2/g3/mips2/o32. Every compact-object byte is
  predicted, including 40 source timestamp records. Sixteen GNU links over
  four placements qualify all eight relocations and four HI16/LO16 sites.
- Independent original/C complete ELF links are identical. Every production
  ELF byte equals the independent prediction, with **zero exclusions**.
  Exactly **356 bytes** change: 354 target-code bytes plus two derived symbol
  extent bytes. No ELF growth, symbol reorder, unrelated definition/address,
  data or historical guard change. All 189,088 protected GameData bytes and
  720 owners remain exact. Four image-defect controls fail.
- Both primary and isolated tools roots pass pre-install and installed
  suites with four fresh tests per phase, seven/five equal reports and zero
  exclusions. Dependency closure proves the selected tools root. Shared
  tools-check passes. Unchanged neighbor receipts are reused by fingerprint,
  not described as fresh broad tests. A fresh committed replay and six drift
  controls close the continuation bank after graph producers terminate.

ELF SHA-256: `00f6c32ec3ef109665467ffb921932019569f1a1833de6894b466fa745483cce`.
Selected source SHA-256: `9bde266703485f92207c9b40ab02339ca9f840e4cd24fd22a3208c45c742295b`.
Padded owner SHA-256: `0157d16c3476b8fa027d2530deafc95e3aca4069ace3863244b62bdd3c3ac4a1`.
Tools commit: `32ed79ac2dc25176f1def297783cb3dd81648cc2`, before consumer.
Evidence: `conker/build/game-resource-oscillation-151596bc-n158-private/`.
Replay prefix: `game_resource_oscillation_151596bc`.

Graph refresh retains every previous ID and reconciles all 31 current C
definitions, including the original K&R constructor. This is a scoped refresh,
not full-corpus extraction. Prior banks and the real dirty tools sibling are
preserved. No Claude call was needed. The host archive was checked read-only;
no host edits/builds/launches, Release frozen. Retail matching is separate from
host/gameplay acceptance. Root README receives aggregate rows only.

Next qualify the 158-word/frame80 `func_15158D2C` in the same mixed-assembly
owner. Its initial instructions snapshot owner bytes +2C..+30 before calls to
15159084/15159120/15159184 and update the classification bytes. Recover the
complete remaining body, helper/caller ABI and snapshot lifetimes before
installation. Parked candidates remain uncredited; the 90% goal stays active.
