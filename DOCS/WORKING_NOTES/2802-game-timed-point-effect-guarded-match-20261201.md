# Note 2802: Timed point effect guarded match

Accepted 2026-12-01. `func_15156B54` in
`conker/src/game/generated_183640.c` matches its complete **116-word slot**.
The stock compiler emits all 116 semantic C words: **80 directly**, with
**36 expected-word guards** normalizing private stack layout, register roles
and independent scheduling. No instructions are inserted or omitted.
The raw frame is 136 bytes and the guarded retail frame is 112 bytes.

Production: **4,777/5,525 (86.46%) total**, Game **4,104/4,852 (84.58%)**,
Init 492/492 and Debugger 181/181; zero address drift, 748 different.
**196 more** reach 4,973/5,525, the 90% threshold. Converted rows are unchanged.
The wider matching goal stays active.

## Source and qualified interfaces

The original remains in `conker/asm/183640.s`. The routine occupies
VA 15156B54..15156D24 and prepared offsets 184004..1841D4, with no alignment
words. It is a void callback taking an ordinary public owner pointer in A0.
The allocated `.game_data` reference at 8008A504 is index 7 of D_8008A4E8.
The original 45-word dispatcher, func_15149264, passes its struct260 pointer
through that void callback table and ignores V0. There are no direct JAL
callers in the prepared Game code. A matching value in ELF symbol metadata
is not counted as another loaded pointer reference.

The signed timer at owner+2C is decremented with 32-bit wrap, narrowed to
16 bits, stored and reloaded before the negative test. When it expires,
two unsigned RNG results choose a row modulo 3 and a column modulo 10 in
D_800DCA30. Each entry is 16 bytes. All three coordinates must compare unequal
to zero; either signed zero rejects the point. Successful selection calls
func_15156D24(point, owner[0C]) and ignores its result. The unrecovered helper's
existing body is preserved; its observed two-word ABI is documented locally.

The header sets bytes 0/1 to 3/-1, halfword 2 to RNG modulo 11 plus 5, and
byte 4 to zero. The point's coordinates are reloaded after this RNG call,
then truncated into three signed 32-bit positions. A fourth RNG draw supplies
the value modulo 156 plus 100. The eleven-argument func_151602C0 call receives
the header, positions, that value, four 255 values, two zeros and the freshly
reloaded owner bytes at +0C and +1. Its pointer result is ignored.

The final RNG draw occurs before reloading the signed range bounds at
owner+28/+2A. The new timer is unsigned RNG remainder by `(maximum + 1)`,
plus the signed minimum, narrowed to 16 bits. Nonexpired paths make no RNG
calls; rejected points make three; accepted points make five at this boundary.
Nested RNG use by the opaque point helper is outside this typed-provider count.

Native execution found that an inline RNG expression permits GCC to load a
range bound before the provider changes it. Explicit source statements now
sequence the fourth and final draws before their public field reloads. The
IDO body retains the same 116-word shape. The native mutation corpus checks
both cases, including changes during the fourth draw. This is source behavior
qualification beyond the emitted retail instruction comparison.

## Opaque byte and compiler normalization

Header is six bytes, but only five are initialized by retail. The original
func_1516037C copies **all six** through memcpy. The sixth byte is deliberately
left untouched. Both raw and retail code place Header at incoming SP-20 and
Header2 at SP-32, preserving the physical byte at **incoming SP-15**. It is
neither zeroed nor read as an indeterminate native C scalar by the fixture.
Guest execution observes the complete original six-byte copy.

The guards normalize frame size, private saves/spills, argument object offsets,
FP temporary allocation and conversion scheduling, one commutative integer
address addition and the final integer register cycle. Every guard checks its
expected raw word and relocation set. No guards rewrite a relocation binding.
All 11 target relocation sites retain their original symbols and types.

A symbolic machine enumerates all **nine control-flow paths** using symbolic
initial GPRs, public bytes, RNG results and FP payloads. It checks ordered
public accesses and writes, callback arguments, all six header bytes, position
words, exact argument-object addresses and preserved registers. Providers may
replace public memory and clobber volatile registers. Five changed-instruction
controls fail. This proves the scoped ordinary-object normalization, excluding
asynchronous observers, MMIO, floating exception/fault prefixes and invalid
object aliasing with the active private frame.

The original dynamic zero-divisor DIVU/store/BREAK7 prefix is retained and
compared in guest execution. No portable-C semantics are claimed for division
by zero or floating casts outside the signed 32-bit representable domain.
No dummy locals, arbitrary volatile, compiler profile changes or handwritten
instruction words are introduced into the C body.

## Fresh qualification and production

- All **25 raw and padded neighbors**, their bindings and the literal pools
  remain unchanged. Both complete-owner padders equal independent original
  assembly substitution every byte. Both reject stale expected guard words.
- **3,088 MIPS executions** compare original and selected code across 1,544
  timer, table-selection, signed-zero, RNG and provider-mutation cases. They
  compare all 480 table bytes, all 64 owner bytes, calls and public access order.
  Four altered-instruction controls fail.
- **96 connected executions** exercise the complete original dispatcher and
  original func_151602C0/func_1516037C consumers. Their allocation/record/copy
  leaves are bounded providers. Allocation success, record rejection and header
  allocation failure are covered; the successful copy preserves all six bytes.
- **4,632 native SDK32 executions** run the actual C body under O0/O2/O3 with
  UBSan, strict aliasing, no inline substitution and both ABI structure sizes.
  Every expected row is independently rechecked against original ISA. Seven
  source controls fail. Physical opaque stack passthrough is qualified by the
  guest checks, not by assuming a portable native local-byte value.
- The actual **three-stage Make recipe** compiles, pads and assembles the
  owner. Every compact metadata byte is predicted, including 38 revalidated
  source-record timestamps. There are no comparison exclusions.
- **16 real GNU links** move the original, normalized raw and both padded
  streams through four entry/data placements and HI16/LO16 carries. All 116
  words agree, with all 11 relocation sites preserved.
- The actual production ELF equals the independently linked original-ASM
  image and the predicted C image every byte. Exactly **317 bytes** change:
  **315 target-code bytes and two symbol-size bytes**, from 12 to 464 bytes.
  There is no image growth or other definition/address change. All 189,088
  protected GameData bytes and all 720 data owners remain unchanged.
- Both isolated tools roots pass two fresh tests before installation and two
  after installation. Their seven preinstall and five installed JSON reports
  agree without exclusions. Tool code and data reads stay in the selected root.
  The real dirty sibling checkout is preserved. Shared tools-check passes.

Production ELF SHA-256: `555e63db0fb96719f628ee2a2c1661f85de915c10b71f37d63f377dd313cccd9`.
Selected source SHA-256: `1ff8a170f5638a0a3077314f7615553b34c2c3d5dadeef699762ffa8876f61e7`.
Padded owner SHA-256: `ab426163030ffd01242f1026c88a8a28be040261c04deb628aa39aef67ec7ff0`.

Receipts, sources and independent objects live in the ignored
`conker/build/game-timed-point-effect-15156b54-n152-private/` bank. The focused
replay modules use the prefix `game_timed_point_effect_15156b54`. Tools are
committed before the consumer. Graphify retains every prior node and audits
all 26 current C definitions. Actual commit-hook completion, an immutable
committed bank, fresh committed replays and six effective drift controls close
the checkpoint. Prior banks and unresolved private candidates are retained.

Zero Claude calls were used: the local compiler, symbolic and execution checks
settled the question. The sibling host contains the named function in archived
output and has no current root Git/CMake project. The host audit is read-only;
there is no host edit, build or launch, and Release remains frozen. Retail
matching does not establish host or gameplay acceptance.

Root README changes only the two aggregate byte-match rows. Continue the
remaining Game queue toward 90%; func_15156D24 is the adjacent semantic followup.
