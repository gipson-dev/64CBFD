# Game four-channel view callback match

Verified: 2026-12-13. `func_150E1860`, owner `generated_10ED10`,
VA **0x150E1860..0x150E1AB0**, ROM **0x10ED10..0x10EF60**.
The body is **147 words / 588 bytes**, followed by one original alignment
word in its 148-word slot. The original frame is **104 bytes**. Complete C
replaces the zero-return placeholder using **void (struct108 *)**.

Fresh production totals are **4,978 / 5,527 (90.07%)**, Game
**4,305 / 4,854 (88.69%)**, Init 492/492 and Debugger 181/181, zero address
drift and 549 different. Intermediate 90% is complete; **273 more** reach
active 95% at 5,251 matches. Conversion rows remain unchanged.

## Recovered behavior and interface

The existing SDK `struct108` supplies flags at 0x84 and timestep at 0x7B4,
size 0x9A0. The callback sets flag 0x10, then walks four entries in five
parallel arrays: current `D_80088990`, target `D_800889A0`, velocity
`D_800889B0`, query keys `D_800889C0` and output keys `D_800889D0`.
Native arrays are independent complete C objects; tests assume no physical
adjacency between them.

For each channel, `func_1509BE40(1,key,6,0x9000)` selects target 192 or 255.
A nonzero query sets flags 0x80021010 and records that at least one channel
is active. `func_150495B0` smooths current/velocity with strength 4, damping 6
and a freshly loaded timestep. `func_1509BFB0(1,key,0x12,byte)` publishes
the freshly loaded current value after unsigned 32-bit conversion and byte mask.
If all four queries were zero, flags 0x80021000 are cleared. A final query
`(1,0x403D,6,0x2000)` clears bit 31 on nonzero or sets it on zero. Flags are
reloaded after this last provider call too.

Retail's unsigned conversion saves FCSR, selects truncation, handles the
unsigned range and invalid fallback, and restores FCSR. Ordinary
`(u8)(u32)` emits that complete compiler sequence. This is distinct from
the deferred naked-CVT.W.S rounding case in Note 2916; no intrinsic or
compiler profile change is introduced.

The legal loop limit is `&D_800889D0[4]`. Retail names the same address
`D_800889E0`; both original and current linked data establish the +16-byte
relation. Independent GNU rebases preserve this one required relation while
rebasing the other arrays and helpers independently. Eight additional private
GNU links put the array base/end across 0x7FFF and 0xFFFF. Both guarded routes
still equal the original. The raw object shares a pending D0 HI16 group, so
its D0+16 low half can compute the wrong end at a signed-low carry. The
separate E0 binding guard is therefore significant. The certificate derives
the intended high half from the legal C array end and explicitly limits raw
rebase identity to layouts where its grouped end is correct. Retail satisfies
that condition; native C needs no global adjacency. Failed probes are retained.

## Compiler output and checked normalization

The existing O2/g3/mips2/o32 plain three-stage recipe remains IDO,
generated-object padding and assembly. **131 of 147 bound words emit
directly**. Seventeen expected-word rows cover 16 instruction differences
and one additional end-symbol relocation binding:

- A closed S6/FP saved-register allocation cycle affects six computational
  sites. Original saved-register homes, saves and restores remain literal.
- Two complete instruction permutations affect indices 33..41 and 56..59.
  Their instruction multisets, GPR/FPR dependencies and memory effects are
  checked. The latter requires an ordinary O32 private frame disjoint from
  the complete view object and static globals.
- One numerically equal HI16 word changes only its end-symbol binding.
  Relocation lists are checked explicitly, including the legal array end.

No operation, value, branch target, call, frame, latency word, source header
or Makefile profile is inserted or omitted. The historical CSV byte prefix
is retained with exactly 17 appended rows. Raw private fault state/order is
not claimed identical; fitted output equals the original complete slot.

Both owner padders equal an independent original-assembly substitution,
including the alignment word. Sixteen exact-VA GNU links exercise nine
bindings and four HI16 carry layouts. Code, frame, size and binding controls
reject changes. All 17 guarded source words are mutated through both routes,
giving 34 effective stale-input rejections. This owner has one function and
no pre-existing guard rows; its pools remain unchanged.

## Original callers, execution and native C

The full aligned-ROM census finds no direct JAL/tail J and one pointer at
ROM 0x22E1BC / VA 0x800896FC: slot 35 in the 36-entry callback prefix of
`D_80089670`. The rest of that assembly symbol includes graphics words.
The complete original/current dispatcher `func_15130230` has 17 words plus
12 alignment bytes. Its selected callback path passes incomingA0 unchanged
and ignores the return. Eighty cases / 240 raw, original and fitted runs
cover its complete epilogue, saved registers and zero-index gate. An actual
missing-view control fails. Arbitrary computed callers remain outside this
bounded census.

- Independent reference: **1,712 cases / 3,424 runs** agree in final
  GP/FP/RAM, all 13 ordered calls and complete boundary snapshots. Cases
  include all query combinations, non-1 truth values, mutable providers,
  both stack phases, all four rounding modes, sticky flags, signed zero,
  fractional and large values, and invalid conversion fallbacks.
- All 145 reachable target words execute. A branch/delay-slot CFG proves
  duplicate instructions 94 and 127 unreachable; effective branch controls
  break each obligation. Original/fitted streams agree at 202 actual access
  cuts, including attempted accesses and private state.
- The actual 92-word query wrapper, 92-word submission wrapper and 54-word
  scalar smoother execute in **1,440 cases / 2,880 runs**. An independent
  float32 reference covers overshoot, zero timestep, velocities and rounding.
  Another 36 wrapper cases cover payload counts 0..8 and both stack phases.
  All 92+92 wrapper words and 52/54 smoother words execute; its two known
  duplicate instructions remain unreachable. Selected script leaves are
  contracted at `0x150A04D8` and `0x1509E900`; full script internals are not claimed.
- Actual SDK32 compilers pass eight layout and four function-type pins,
  with two quiet profiles and 24 hard negative checks. Native **515 vectors /
  4,635 calls** pass O0, O2-LTO and O3-LTO across four separate TUs, direct,
  typed-table and volatile calls. Strict aliasing, UBSan, float-cast traps
  and fatal LTO type diagnostics remain enabled. Every global word, all 13
  snapshots and complete view canaries are checked. Pointer tokens require
  actual object identity. Ten compiled semantic controls reject changes.
  Native conversions use only finite -1 < value <2^32; invalid cases are
  guest-only. No hardware exception, arbitrary FCSR or gameplay proof is claimed.

The first connected fixture wrongly expected full wrapper coverage from
count-1-only target calls; standalone 0..8 cases supply the missing real paths.
The first public replay looked for the private ROM in the compiler-only
snapshot. It now uses the fully fingerprinted consumer ROM path. Failed
trees/packet and corrected results are retained; production C was unchanged. The image-only harness
also explicitly copies and validates its two reused reference inputs after a
retained missing-context failure. No public tool, C or guard change was needed.

## Adoption and evidence

The 14-file `game_view_channels_150e1860_match` family supplies eight checks
and nine executable roles. Both clean namespaces freshly pass all roles. After the carry certificate
was strengthened, both namespaces repeat all roles against the installed state.
The owned overlay uses 2,972 independent matching sibling files and 8,101
frozen dependency links, preserving all 358 real sibling dirty states.
Shared checks pass twice with 10,900 unchanged helper/fixture fingerprints.
Post-adoption source/CSV/object/full-image checks run freshly in both copies;
the strengthened semantic roles are explicitly reused under exact source, compiler-input,
raw-runtime, padded-object, task and vector identities. These final image-only
checks do not rerun those semantic cases. Routine work used zero Claude calls.

Private actual Make, original substitution and complete independent prediction
agree on **605 changed bytes: 452 code and 153 metadata**, with nine closed
symbol-order moves, zero image growth and zero exclusions. All 1,455 objects,
1,454 other complete objects, 5,947 other functions and 189,088 protected bytes
across 720 owners are audited. After detaching every reachable output from
frozen hardlinks, ordinary production Make performs **705 planned IDO calls**
with no forced old targets, in **450.53 seconds**. All conversion rows and
the complete ELF agree with the prediction; remaining compiler jobs are zero.
Existing ordinary legacy diagnostics are retained in build logs.

Selected C SHA-256: `25db44afb8b558a71d2a317eae74892955d1ae15d71d7f57bec283b29732610e`.
Padded owner SHA-256: `0730b24eb422cddec22bdafc42c00157d6bf6d9946adafb94c5d73aba2c357c6`.
Production ELF SHA-256: `2679b1c5e10ca95575b78a74f38be8d356c51d8801218a0521414635e24b0708`.
Native vector SHA-256: `3a6ed27590ddf3ac0cb7c58a160204ff91accafd6f4d34028d0e175666778be8`.
The independent read-back bank `private-bank-v31.zip` has SHA-256
`8c9fd27f26dbe3cd8bf457e8925d582a1d0d163a0b6057ad66052cd61bda915e`. Final committed evidence also banks installed checks and terminal
observations. The Graphify checkpoint uses scoped retention of prior node IDs;
full-corpus re-extraction is not claimed. Root README changes only its two
aggregate rows. The sampled host remains a stub with unestablished active-build
provenance; host files, frozen Release and saves remain unchanged. Six private
holds, C deferrals and the 27-function original ASM boundary audit stay open.

- [x] Qualify, bank, adopt and recount `func_150E1860`.
- [x] Qualified `func_1514AB5C`; see [Note 3018](3018-game-radial-effect-burst-match-20261213.md). Active 95% continues.
- [ ] Continue private holds, C deferrals and the original ASM boundary audit.
