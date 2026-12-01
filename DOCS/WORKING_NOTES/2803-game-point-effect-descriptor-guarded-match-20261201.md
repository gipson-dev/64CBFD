# Note 2803: Point effect descriptor guarded match

Accepted 2026-12-01. `func_15156D24` in
`conker/src/game/generated_183640.c` matches its complete **156-word slot**
with the original **168-byte frame**. Its complete semantic C body emits
**140 words directly**; **16 expected-word guards** restore a proved constant
initialization schedule. No instructions are inserted or omitted. Arithmetic,
calls, branches, frame and all 17 relocation sites remain unchanged.

Production: **4,778/5,525 (86.48%) total**, Game **4,105/4,852 (84.60%)**,
Init 492/492 and Debugger 181/181. There is zero address drift and 747 different.
**195 more** matching functions reach the 90% threshold of 4,973/5,525.
Converted rows are unchanged. The wider Game matching goal stays active.

## Recovered interfaces and descriptor

The original remains in `conker/asm/183640.s`, VA 15156D24..15156F94,
prepared offsets 1841D4..184444. Its sole direct caller is func_15156B54 at
15156C20. That complete original caller passes the selected point and an
unsigned byte from owner+0C, then ignores V0 before its next RNG call. No
prepared aligned function-pointer literal refers to this helper.

The recovered ABI is `void func_15156D24(ResourceEffectPoint15156B54 *, u8)`.
The old local unprototyped declaration is repaired. The complete owner compile
preserves all 25 other raw functions and bindings, including the just-adopted
116-word timed callback and its existing 36 guards. No shared header changes
or neighboring instruction repairs are needed.

The local descriptor is **144 bytes**, with its address at **incoming SP-144**
in both raw and retail code. Its final initialized byte is at descriptor+8C,
not +8B. The original writes 131 descriptor bytes and retains 13 others:
31, 4A/4B, 56/57, 69/6A/6B, 7A/7B and 8D/8E/8F. These remain uninitialized
in C. Original func_151568F8 reads 127 source bytes and does not read any of
those retained bytes. Guest checks nevertheless compare all 144 bytes and
preserve their physical incoming-stack provenance.

The first call copies the point's 12 coordinate bytes with memcpy, preserving
their payload bits. Five shared float constants at D_800A6040..6050 are then
read before any RNG provider. They supply the wide packet's paired value
bases/ranges. The descriptor also initializes its count, angle, short, byte,
color, command and packed fields with the original widths and values.

There are **four integer draws and one float draw**, in this exact order:

1. Unsigned integer modulo 3 plus 7 initializes the duration halfword at +54.
2. A second integer result is deliberately discarded; its seed update matters.
3. The float result is multiplied by 150.0f and then added to 196.0f, with
   single-precision rounding at each step. The result fills both +6C and +70.
4. The next integer's low bit optionally adds flag 40 to the base flags E01.
5. The final integer's low bit independently adds flag 80.

The trailing signed/unsigned bytes are initialized, then the original
func_151568F8 receives the descriptor and the saved unsigned slot byte. Its
return is ignored. Its 151-word body constructs a wide packet, invokes
func_151539B4, constructs the radial packet and submits it through
func_15130374. That helper and the two original RNG bodies are retained as
qualification inputs; they are not bundled into another source conversion.

## Sixteen initialization guards

Every difference is within raw/retail instructions 14..44. They reorder
constant assignments and their temporary integer registers. The block has
no intervening call, branch, public write or FP arithmetic. A symbolic machine
starts with arbitrary GPR/FPR values and private stack bytes, executes both
blocks, and compares the complete register, memory and ordered public-read
state. Every result agrees. The prefix and suffix are otherwise identical,
so this proof applies to every later flag path and all RNG return values.

Four proof controls reject a changed count, tail-byte address, color value
and relocation binding with the same current high literal. Both complete
owner padders also reject stale expected words. Guards use no insertions,
omissions, frame adjustments or arithmetic substitutions. The scope is ordinary
valid stack/global storage; no asynchronous, MMIO or fault-prefix equivalence
is claimed. There are no dummy locals or arbitrary volatile declarations.

## Execution, owner and complete image evidence

- **1,912 guest executions** cover 956 cases against an independent descriptor
  model. All 144 bytes, calls, public effects and access order agree. Cases cover
  every slot byte, three point/constant alias layouts, public mutations, all
  four FP rounding modes and copied special FP payloads. Four instruction
  controls fail. FP status checks retain sticky flags between the two operations.
- **96 connected executions** run the original 18-word integer RNG, 25-word
  float RNG, 11-word memcpy, 151-word constructor, 18-word forwarding helper
  and complete 116-word caller. An independent seed reference verifies five
  transitions from the helper entry and ten through the outer caller. All 43
  RNG words are reached. The wide-emitter, allocator and outer event leaves
  are bounded providers; their complete internals and gameplay are not claimed.
- **2,799 native SDK32 executions** run the actual C body under O0/O2/O3 with
  UBSan, strict aliasing and no inline substitution. Each of the 933 native
  rows is independently rechecked against original ISA. All 131 initialized
  bytes and public point/constant bytes are compared. Native retained padding
  is not read as an indeterminate scalar. Ten source controls fail, including
  removal of the discarded draw, signed slot/modulus and a point copy after RNG.
- All **25 raw/padded neighbors**, literal pools and previous guards remain
  unchanged. Both complete padders equal independent original-target assembly
  substitution every byte. The actual three-stage Make recipe agrees with
  the compact metadata prediction, including 38 verified source timestamps.
- **16 real GNU links** compare independent original assembly, normalized raw
  C and both padders across four relocated placements. All 156 words and 17
  relocation sites agree, including ten HI16/LO16 sites and their carries.
- The production ELF equals the independent original-ASM image and predicted C
  image every byte, with zero exclusions and no image growth. Exactly **617
  bytes** change: **487 target-code bytes and 130 symbol/string bytes**.
  The target extent changes from 12 to 624 bytes. A finite symbol/string
  permutation, including 19 symbol positions, is derived from the independent
  original link. Every other definition, address and loaded byte is preserved.
  All 189,088 GameData bytes and all 720 protected data owners remain exact.
- Both isolated tools roots pass two fresh tests before installation and two
  after installation, with seven preinstall and five installed reports equal
  without exclusions. Code and data reads stay in their selected tools root.
  Shared tools-check passes. The real dirty tools sibling is preserved.

Production ELF SHA-256: `f1aff87232626253f1fc6658865851f4688b1e18d3d4100130e2c7cb2c5f608a`.
Selected source SHA-256: `1b04ded65c751f451a62fe985c04052f3fc4f41336f2e6da775bf0f70632cc61`.
Padded owner SHA-256: `f682faffef476b59dd4a8b72472c0080a932213eaacea402c09465643f990a3e`.

Receipts, sources and independent objects are retained in
`conker/build/game-point-effect-descriptor-15156d24-n153-private/`. The public
replay prefix is `game_point_effect_descriptor_15156d24`. Tools are committed
before the consumer. Graphify retains all prior IDs and audits all 26 current
C definitions. Actual hook completion, an immutable committed bank, fresh
committed replays and six effective drift controls close this checkpoint.

Zero Claude calls were needed; local compiler, symbolic and execution evidence
settled the task. The named function exists in the sibling host's archived
output. Its current root has no Git/CMake project. That audit is read-only:
no host edits/builds/launches, Release frozen, and no host/gameplay acceptance.

Root README receives only the two aggregate status-row updates. Continue the
remaining Game queue; the adjacent func_151568F8 constructor is the next
candidate to qualify. Other unresolved private candidates stay uncredited.
