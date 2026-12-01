# Note 2804: Paired packet constructor direct match

Accepted 2026-12-01. `func_151568F8` in
`conker/src/game/generated_183640.c` emits all **151 words directly from C**,
including its original **224-byte frame** and both call relocations. There
are **zero new guards**, insertions, omissions, profile or shared-header changes.

Production: **4,779/5,525 (86.50%) total**, Game **4,106/4,852 (84.62%)**,
Init 492/492 and Debugger 181/181. Zero address drift, 746 different;
**194 more** reach the 90% threshold of 4,973/5,525. Converted rows are
unchanged. The wider Game matching goal remains active.

## Interface and recovered behavior

The original is retained in `conker/asm/183640.s`, VA 151568F8..15156B54,
prepared offsets 183DA8..184004. The sole original direct caller is
func_15156D24 at 15156F7C. It supplies a descriptor pointer and an unsigned
slot byte, then ignores the return. No aligned prepared function-pointer
literal refers to this helper. The original 18-word forwarding helper
func_15130374 passes through func_15130280's pointer or null return, and this
constructor preserves that V0 unchanged through its epilogue. The recovered
signature is `void *func_151568F8(PointEffectDescriptor15156D24 *, u8)`.

The routine first fills a **72-byte wide packet** and calls func_151539B4.
It then reads the live input again to fill a **112-byte radial packet**, and
calls func_15130374 with the current mode, zero, the saved slot byte and zero.
The first provider can change the input through an ordinary shared reference;
the radial fields reflect that change. Moving their reads before the wide
call is rejected by the native controls.

The wide packet contains count, origin, paired angle/value, byte, short,
float and kind fields. Exactly 70 of its bytes are initialized; bytes 31 and
47 retain their stack provenance. The radial packet receives command, packed
model, duration, color, position, value, flag and signed/unsigned tail fields.
Its 84 initialized bytes include four positive-zero float fields at 48..57;
28 bytes at 3C..47, 5C..5F and 64..6F remain uninitialized. Guest checks compare
every byte, including retained bytes, at the original physical addresses:
wide at incoming SP-72 and radial at incoming SP-184.

The input remains 144 bytes, with 127 distinct bytes read. Its thirteen
retained bytes from Note 2803 are never read. The descriptor typedef moves
before this definition; its layout and both prior recovered function bodies
remain unchanged. Struct assignments copy the position and paired float
payloads with integer loads/stores, preserving special FP bit patterns. The
two-float partial view has the existing conditional GCC may-alias annotation
for native strict-aliasing builds; IDO receives the original plain struct view.

## Qualification and complete-image evidence

- The complete raw instruction bytes and both R_MIPS_26 bindings equal an
  independently assembled original routine. All 151 words, the frame,
  saved-register lifetime, copy order, calls and delay slots are identical.
  Three controls reject changed copy/return words and a wrong call binding.
- **608 guest executions** cover 304 cases. Both full packets, public and
  input access order, input mutations, all 256 slot bytes, upper incoming
  register bits, return pointers/null, special FP payloads and two stack phases
  agree with an independent field map. Four instruction controls fail.
- **48 connected executions** run the original 18-word forwarding helper
  with null and non-null allocator results. **96 further executions** run
  the full original 156-word descriptor helper, 116-word timed callback,
  memcpy, both RNG routines and forwarding helper with the new constructor.
  All 43 RNG instructions are reached; independent seed checks verify five
  or ten transitions. Wide-emitter, allocator and outer-event leaves remain
  bounded providers; complete gameplay is not claimed.
- **912 native SDK32 executions** run the actual C under O0/O2/O3 with
  UBSan, strict aliasing and no inline substitution. Static checks establish
  descriptor/packet sizes and key offsets. All 70/84 initialized packet bytes
  and all 144 public input bytes are checked against rows revalidated with
  original ISA. Native retained padding is not read. Eight source controls
  fail, including an early radial read and discarded pointer return.
- All **25 other raw/padded functions**, bindings and literal pools remain
  unchanged. Both complete owner padders equal an independent original-target
  assembly substitution every byte. The entire guard CSV stays byte-identical,
  including N152/N153's 52 combined rows. Prior unaffected neighbor receipts
  are reused by fingerprint; they are not described as fresh suites.
- The actual three-stage Make recipe matches every compact metadata byte,
  including 38 validated source timestamps. **16 real GNU links** across four
  placements agree for original assembly, direct C and both padders. The two
  call relocations move correctly; this function has no HI16/LO16 sites.
- The complete production ELF equals both the independent original-ASM image
  and predicted C image, with zero exclusions or image growth. Exactly **448
  bytes** change: **446 target-code bytes and two symbol-size bytes**. The
  target size changes from 12 to 604 bytes. Symbol order and all other loaded
  bytes, definitions, addresses and extents are preserved. All **189,088
  GameData bytes and 720 data owners** remain exact.
- Both isolated tools roots pass two fresh pre-install tests and two installed
  tests each, with seven pre-install and five installed reports equal without
  exclusions. Observed code/data reads remain in their selected roots. Shared
  tools-check passes and the real dirty tools sibling remains preserved.

Production ELF SHA-256: `4a33f0b86f401056937c430b5325730dfa7392abbbcd6556dba01a7fcb3e2c23`.
Selected source SHA-256: `3292fbf7285e5e06ad73ca431316c281530d2f69b014f1b35fa1f6c090de5638`.
Padded owner SHA-256: `d253e43a1a8cac284ac2aadee0d6a7f6b4cd996c29dfeb2217bf880e0998358c`.

The evidence bank is
`conker/build/game-paired-packet-constructor-151568f8-n154-private/`; public
replays use prefix `game_paired_packet_constructor_151568f8`. Tools are committed
before consumer source. Graphify retains all prior IDs and audits all 26 current
C definitions. Actual hook completion, immutable committed inputs, fresh
committed replays and six effective drift controls close the checkpoint.

Zero Claude calls were needed. The sibling host archive contains the named
routine; its current root has no Git/CMake project. That audit is read-only:
no host edits/builds/launches, Release frozen, and no host/gameplay acceptance.

Root README receives aggregate rows only. Continue the remaining Game queue;
inspect adjacent func_151564F8 next and leave parked candidates uncredited.
