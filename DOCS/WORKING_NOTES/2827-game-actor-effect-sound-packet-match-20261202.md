# 2827 - Actor effect and sound packet C match

Accepted 2026-12-02. `func_15138120` in `game_161520.c` replaces its zero-return
placeholder with the complete actor-attached effect and positional sound packet.
Its **112-word /448-byte body and slot** and **136-byte frame** match retail.
**110 words emit directly**; two expected-word guards exchange independent
constant loads into T0 and T9. No insertion, omission, alignment tail, compiler
profile, shared header, layout or converted-function row change.

Production: **4,802/5,525 (86.91%) total**, Game **4,129/4,852 (85.10%)**.
Init remains492/492, Debugger181/181; zero drift,723 still different.
**171 more matches to4,973/5,525 for90%.** The wider90% goal remains active.

## Recovered interface and behavior

VA15138120..151382E0, prepared1655D0..165790. Original body SHA-256
`936643cb91420bbe76035ee01f60bbdd2d60e08a379eb744d694fe96ffcf1052`.
Interface: `void func_15138120(struct102 *actor, s32 type, u8 attached)`.
The original name remains, with typed packet fields and a role comment. The
obsolete placeholder comment is removed. A separately retained one-comment
revision proves every non-comment source byte unchanged; fresh paired replay
qualifies the final source. The earlier qualified bank remains immutable.

Read category byte+14 from the16-byte descriptor at D_800A3FD8[type]. Category2
returns before reading actor fields or making calls. Otherwise construct the
60-byte packet at incomingSP-60 / frameSP+0x4C. Copy owner tag at actor+0x3B
and owner pointer; attachment is12 for a nonzero low mode byte, otherwise1.
Six float parameters are zero except index4=20. Set mode2, active frames40,
restart delay16. The two special descriptors D_800A4058/4068, types8/9, select
lifetime120 when actor word+0x94 has mask0xE, otherwise240; other types use600.
Start callback is5; transform callback is5 for category0 and6 otherwise.
Update and finish sentinels are-1, rate is1, flags are0.

Register sound0x4FE through func_1000FA64 with actor floatXYZ at+0x14/+0x18/+0x1C,
truncated to signed32 then narrowed to signed16. The remaining arguments are
24000,600,300,func_1000EBC4,120,0,0,0 in the existing12-argument SDK32 ABI.
Keep the returned low16 bits in the packet sound handle and submit it through
func_15134DAC(packet,0). All48 initialized bytes and12 untouched padding bytes
are checked in the guest ABI. Native tests read only initialized C fields.

## Callers, owner and scheduling evidence

The complete prepared-image census finds three JALs and no address literals:
func_15138BC0 atROM1660BC (mode1), retained-ASM func_15138C80 at166184 (mode1),
and func_15194B1C at1C1FF0 (mode0). Complete48/134/30-word original caller
windows equal production; all three ignore the result. Their real3/4-word
argument and call windows execute with the target connected in162 cases.
This does not qualify their other opaque providers or full gameplay.

Two local caller prototypes now use the recovered void/three-argument ABI.
The generated caller casts its byte pointer to the existing struct102 type.
All29 functions and every byte of that padded caller object are unchanged.
The separate func_15138BC0 unit also emits identical instructions/bindings.

The actual owner recipe has six stages: asm-processor pre, stockO2/g3/mips2/o32
IDO, asm-processor post, separate effect-unit IDO, pad_c_object with the original
jtbl_800A4350_game owner and function-object override, then GNU assembly.
All63 raw neighbors,64 padded neighbors,24 retained GLOBAL_ASM references,
literal pools and bindings are preserved. Both proposed C and independent
original-ASM substitution produce the same complete padded owner.

The selected declaration order and a32-bit category local recover the exact
136-byte frame and packet address; byte-category screens use frame144 and are
rejected. Explicit float-to-integer casts preserve every instruction.
Only word46/47 remain reversed: ADDIU T9,zero,120 and ADDIU T0,zero,240.
They read immutable zero, write distinct ordinary GPRs, cannot trap, are outside
delay slots, and no edge enters the second instruction. Their exchange preserves
all state at the block boundary. No memory, control, frame or ABI correction.

## Fresh qualification and image audit

- 1,940 guest cases /5,820 executions cover every112 words in original, raw C
  and padded streams. Complete memory, registers, access order and calls agree.
  Cases include all category/mode/tag bytes, flag masks, special descriptor
  selection, signed coordinate and sound-handle boundaries, provider mutations,
  lazy unmapped gates, two stack phases and guest-only overlapping backing.
- 249 fired memory-fault-prefix executions agree; these qualify emitted order.
- 1,301 typed native32 cases /3,903 executions pass O0/O2/O3, strict aliasing
  and trapping UBSan. Seven semantic C mutations fail with checked exit19.
  Native qualification covers valid separate C objects and finite signed32
  float conversion; guest overlap is not a portable effective-type claim.
- Twelve real GNU links across four placements preserve all112 words and
  ten relocation sites (eightHI/LO, twoJAL), including signed-low carries.
- Actual Make explains every fresh compact-owner byte, including44 compiler
  timestamp records, with zero exclusions. The stale expected-word control fails.
- Independent original-ASM and C whole links equal production. Exactly356 bytes
  change:340 target code,16 symbol/string metadata. Two symbol positions move,
  explicitly derived from the original-ASM link. No ELF growth or excluded bytes.
  All720 protected data owners /189,088 bytes retain their prior hash.

Both selected tools roots pass four fresh pre-install tests and four fresh
installed tests, with matching canonical reports. Imported code/data are closed
by5756 frozen input fingerprints,46 independently copied qualified artifacts,
3648 pinned twin dependencies and13 independently copied task files. Shared
tools-check passes. The actual dirty sibling's356 dependency paths and two
additional states remain unchanged. No broad historical suites are called fresh.

Source: `15fe3df39d95a56061de89581ff294df6bd3a04921c22695c27a32d43c070fb7`.
Raw owner: `1a5d50be724fe057e9f0c92eb0df6f68520e18ab9a0f673a17d0271e3cd4f942`.
Padded owner: `0bf9ef4cd02d95deb2aa8eef46e85fc37d41c09411b50c3a7eb53affd4c48411`.
Production ELF: `85e9a83e7fdbcf8be795edcde21a966e0cd0c5ac4f7ad43389a119cc0524c8e2`.
Tools commit: `1a76e0a8ac16bd40d0a7c68f401996e68778f91a`.

Evidence: `conker/build/game-actor-effect-sound-15138120-n177-private/`.
Graphify uses scoped AST reconciliation with complete old-ID retention and
explicit unchanged ASM-reference classification. No full-corpus extraction
claim. Root README changes only two aggregate rows. Host applicability is
retail-only; no host edits, builds or launches, and Release remains frozen.
Claude calls0: compiler, independent execution and image evidence suffice.
Continue the remaining unmatched Game inventory; preserve all parked work.
