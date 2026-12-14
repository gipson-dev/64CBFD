# Script sound dispatcher natural match

Date: 2026-12-13. Consumer baseline `41a3d9dd48a0dbdccb5697f8711def7bb058b953`;
tools baseline `5e64d05a0010cad563c4341cc2ec8ee331f70c04`.

`func_1509EFF0` is installed and naturally byte-exact across its complete
**150-word / 600-byte body**, VA **0x1509EFF0..0x1509F248**, ROM
**0xCC4A0..0xCC6F8**, with its original **48-byte frame**. There are no new
guards, insertions, omissions, alignment words or compiler-profile changes.
All **16 raw and padded neighbors**, **41 existing owner guards**, shared
headers and original assembly remain fixed. Owner:
`conker/src/game/generated_CBDB0.c`.

Fresh production recount: **4,983 / 5,527 (90.16%)** total, **4,310 / 4,854
(88.79%)** Game, Init 492/492 and Debugger 181/181. Address drift is zero and
544 functions remain different. Converted rows and denominators are unchanged.
The active 95% threshold is 5,251: **268 further matches** are needed.

## Recovered behavior and real interfaces

The root returns `u32` and accepts the full signed sound word and a pointer
to the script record. Signed global `D_800D3840 == 1` selects the fixed
volume 32767/pitch 0/pan 64 wrapper without reading the record. Otherwise the
original five-entry table selects record word 1:

- Kind 0 dispatches by the high nibble of record word 5. 0x2000 returns the
  full sound-mask result directly; 0x3000 submits positional sound and returns
  zero; 0x4000 returns the range/record sound handle directly. Other nibbles
  select a random sound and then tag its ordinary handle.
- Kind 1 forwards volume word 2. Modes below 4 force pitch 0; other modes use
  word 3, and mode 5 alone takes pan from word 4 rather than fixed 64.
- Kind 2 submits actor sound with the low12-bit sound/actor identifiers and
  forces playback only for signed modes >= 7 with nonzero word 6; it returns 0.
- Kind 3 forwards the object-position sound handle for ordinary tagging.
- Kind 4 constructs actor sound and returns fixed 0x7000, independent of its
  void provider. Invalid kinds return0.

An ordinary nonzero handle becomes `(handle << 16) | 0x7000`; zero stays0.
The unsigned result makes the shift defined for handles with bit15 set.
Physical argument words remain full until each real provider performs its
byte/halfword narrowing. Seven existing definitions use their authentic
promoted K&R parameter interface; their named parameter types and all
nonroot emitted words are unchanged. This avoids three caller masks emitted
by the modern narrow-prototype probe, without introducing a casted function
pointer or a mismatched native interface.

`func_1509F5A8` and `func_1509F6B0` now explicitly return the playback handle
already preserved by their original epilogues. Their source return type is
u16, consistent with `func_10010F30`; both complete wrapper bodies still
emit their previous raw bytes. The latter's seven old schedule guards remain.
Existing RNG arithmetic in the former is unchanged; native wrapper cases
use its defined signed-arithmetic domain. This is no new all-input claim for
every transitive audio provider.

The single aligned function-pointer literal is ROM 0x22CEF8, table
`D_80088420 + 0x18`. There are no aligned direct entry JALs or tail jumps.
Arbitrary computed pointers are not ruled out. The 484-word handwritten
VM parent is pinned; only its named 39-word table/JALR window is exercised,
with 22 words visited and its explicit S7/return-address contract retained.
The original delay slot strips the type nibble before entering the root.
This does not convert or qualify the complete handwritten VM.

## Natural emission and original table

Reusing the actual result variable for the switch selector recovers V1;
the original >=4/else arrangement recovers the case-one schedule. Every
instruction and canonical relocation then equals independently assembled
original code. The Makefile adds only the original `jtbl_8009F480_game`
binding. The compiler's 20-byte switch payload and 12 zero alignment bytes
are fully checked; its five destinations equal the unchanged retail table.
The generated complete owner equals an independent original-function
substitution. The layout padder independently agrees on every function's
payload and bindings; all 41 original labels remain in the generated owner.

The initial source had kind 0/1 reversed. Literal table validation rejected
it even though all 150 instruction words agreed. The case ordinals were
corrected before installation and every final suite was run with the fixed
table. Earlier typed-interface, case-order and parser probes remain private.
No discarded probe receives matching credit.

## Focused evidence

- **2,699 guest cases / 8,097 runs** compare original, raw C and padded C
  against an independent contract, full physical arguments/results, memory,
  saved registers and private state. They cover all command routes, signed
  mode boundaries, all 256 low-byte patterns, provider effects, global/record
  aliases and guest-only incoming-home writes. All 149 reachable words are
  visited. Unreachable retained word 88 is checked literally, not omitted.
- **259 access cutsets / 777 runs** agree in complete literal guest state.
  Portable C fault behavior and hardware exception state are not claimed.
- **2,692 independently guest-checked portable vectors / 16,152 native
  entries** pass SDK32 O0, O2-LTO and O3-LTO across five translation units,
  strict aliasing, UBSan and fatal LTO type checks. Both real handle wrappers
  run against controlled RNG/playback services. Eight source controls fail
  at every profile,24 effective failures. Public state and canaries match;
  guest-only stack/global aliases are outside this native fixture.
- **192 original VM-window cases / 576 runs**, plus **112 original wrapper
  chain cases / 336 runs**, pass through every 19/14 wrapper word and every
  22 Init-forwarder word. Seven playback argument words and the late Init
  byte are checked. RNG and the inner sound engine remain bounded contracts.
- **12 GNU links / four layouts** cover low halves0,7FFC,8000,FFF8, comparing
  all600 bytes and every binding. Two quiet SDK definition compiles and
  **76 hard type rejections** qualify root and all seven named parameter lists.

The first native harness entry left the x86 stack misaligned; GDB identified
an O2 MOVAPS fault in the fixture. An assembly entry now aligns the stack
and retains the used run function. Production C was unchanged. A local
typedef-use diagnostic was fixed in the contract fixture; final positive
and negative contracts were rerun. Failed probe artifacts are retained.

Both tools namespaces pass **seven tests / five fresh roles / two fresh
IDO calls** each, from independently compiled source. The isolated sibling
overlay has 2,972 independent matching copies and 8,163 frozen links, while
all 358 real sibling dirty states remain unchanged. Shared checks pass with
10,962 unchanged prior helper/fixture hashes. Routine Claude calls are zero.

## Complete image, production and checkpoint

All 15,117 live inputs and 15,074 frozen copies are checked before adoption.
The private actual Make, independent original-substitution link and complete
prediction agree on **460 changed bytes: 458 code / 2 size metadata**. Symbol
permutations, image growth and exclusions are zero. All 1,455 objects, the
other 1,454 complete objects, 5,947 other named functions and 189,088 protected
bytes across 720 owners are audited.

After independent archive readback and output detachment, ordinary production
Make performs **one planned IDO call / three owner stages**, with no forced
old targets, in **95.68 seconds**. It reproduces the complete
predicted ELF, map and conversion rows; ready compiler work is zero. The
Makefile's original timestamp is retained because all other recipes are
unchanged; the fresh target source forces the sole changed owner.

Source SHA-256: `801815998232a23caa8e6c65e16d7c446af34ca6a9110d6afe4f29db22e751d3`.
Padded owner SHA-256: `482b0ef9745eaf6d6e6fcbaf904210fcb52b19e886e99d5ec80d0e697aa7347c`.
ELF SHA-256: `1bfd0c702204b4a7c652c4a40eac213f912223054f681590d18514bf292083a2`.
Read-back private bank SHA-256: `d836d8e99179614628202231cb442c62c967fd30b650268d2f44caf81a8c8a34`.
The final bank records production, tools, documentation and scoped graph
evidence. Every old graph ID and all 33 N327 annotations are retained;
full-corpus extraction is not claimed. Root README changes two aggregate
rows only. Host active-build provenance remains unestablished; sampled
source, frozen Release and saves are unchanged. All seven private holds,
C deferrals and the 27-function original ASM boundary audit stay open.

- [x] Qualify, bank, adopt and recount `func_1509EFF0`.
- [x] Qualified `func_15149838`; see [Note 3024](3024-game-timed-billboard-updater-natural-match-20261213.md). Active 95% continues.
- [ ] Continue private holds, C deferrals and the original ASM boundary audit.
