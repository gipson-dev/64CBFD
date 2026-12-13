# Game sequence-sound callback guarded match

Verified: 2026-12-13. Target `func_150238D8`, VA
`0x150238D8..0x15023BB0`, ROM `0x50D88..0x51060`, owner
`generated_50D80`, source `conker/src/game/generated_50D80.c`.

The zero-return placeholder is replaced by the complete sequence-driven
positional sound callback. Its retail address name is retained. Three local
typed views describe the 16-byte callback state, 48-byte audio record and
68-byte applied-value row. Shared headers, all other C bodies, the Makefile
and the existing `func_150241B4` no-unroll override remain unchanged.

## Behavior and actual interface

The recovered API is
`s32(record*, s32*, s32* volume, s32*, s32*, s32*, u16* soundId)`.
The complete 826-word original command dispatcher `func_15029BB8` materializes
the callback address with LUI/ADDIU at ROM `0x57378/0x57384`, then passes it
as constructor word eight and the state as word nine to `func_1000FA64`.
There are no aligned direct JALs, tail jumps or complete pointer literals.
The constructor stores them at record offsets 0x14 and 0x18. The complete
109-word constructor and 357-word audio dispatcher `func_10011624` are frozen
with independently checked ROM hashes. The latter supplies the seven callback
arguments and interprets nonzero as removal. Four unused output pointers keep
that real seven-word ABI; unused formal types are supported by the dispatcher,
not inferred from argument homes alone.

When requested, reaching the end of the selected sequence releases the state.
Record flag 0x80, an expired finite lifetime and completion of the global fade
also release it. Each release clears volume and the halfword sound ID, calls
the actual `void func_10004074(void*)` API with the state, and returns one.
The stale record state pointer is left for the removing dispatcher; this
callback does not clear it or access the freed state afterward.

A matching sequence ID and nonnull applied-value table update signed
halfword XYZ from float X, vertical-offset-plus-Y, and float Z. Channel and
table cells reload before the later coordinates. The producer explicitly
assigns `D_800C35E8[slot] = sequence`, so the descriptor byte is named
`sequenceId`, not an assumed generation counter. Float conversion truncates
to a signed word before the halfword wrap.

Lifetime 0xFFFF bypasses decrement and the global fade. Otherwise a signed
frame step below the remaining halfword decrements it with retail SUBU/SH
wrapping; explicit unsigned subtraction avoids C signed overflow for negative
extreme steps. The full volume is published before timer/ramp reloads. The
fade-out path preserves its nonzero guard and unsigned product/division. The
fade-in path retains duration-minus-remaining wrapping. Global fade scales
the current output by its live byte over 30, then reloads that byte and the
signed frame step before deciding whether to release. Compatible output
aliases and guest-only cross-width aliases are tested separately.

## Guarded match and owner audit

The complete C naturally emits 181 words with the original 24-byte frame,
saved RA home and opening six words. All ten raw neighboring functions and
their bindings are fixed in both compiler profiles. There is no source padding,
invented local, new literal pool, retired guard or slot growth.

Fifty-eight expected-word/binding guards reproduce all 182 retail words;
123 raw words are untouched. One insertion restores original index 112,
`OR t8,t5,zero`, a pure register copy. It adds no public access, floating
arithmetic, call or predicate. The existing 136 owner rows remain an identical
prefix, for 194 owner rows. This is a guarded compiled-C match; the raw
compiler output is not claimed to be byte exact without normalization.

Both padders match the independent original substitution in their own output
format. The generic padder omits 82 original jlabel exports, including one
without the `_game_data` suffix. Their complete names, values and attributes
are explicitly audited. The actual generated-padder recipe preserves all 82
and its complete object equals the independently substituted original. No
production linker alias is dropped, no shared padder is changed, and the
whole-image audit has zero exclusions. Sixteen independent GNU links qualify
all eight external bindings and 19 relocations across HI/LO carry boundaries.
All 118 stale expected-word/binding controls fail; replacement/stub,
insertion and overflow controls are effective.

## Qualification and evidence

- The independent byte model passes 143 cases / 286 original-and-raw runs,
  checking all 37,152 public bytes, ordered writes, release arguments, return
  values and saved ABI. It includes unsigned byte/halfword boundaries, all
  lifetime/ramp paths, extreme signed steps and nine output-alias layouts.
- Independent expression tags qualify halfword and finite-float calculations
  on 147 measured control paths. Control/address values remain concrete; no
  all-pointer or hardware/FCSR proof is claimed. Additional effective controls
  and witnesses reach 179 original words. The unreachable fallthrough at
  index 32 and both protected division BREAK slots remain present.
- Sixteen SDK layout pins compile quietly through actual IDO and SDK32 GCC.
  All 40 negative pin/API compiles fail. The sequence-ID naming correction changes
  no emitted function, binding or pool in either complete owner profile.
- Forty-eight authentic indirect-dispatch cases / 144 runs check the JALR
  delay, all seven arguments, actual volume/sound-ID stack outputs, parent
  frame and remove/continue branch. The 11-word registration and 26-word
  constructor-store windows check callback/state transport in both stack
  phases. Complete parent images are pinned; full audio parents are not run.
- Native SDK32 C passes 70 original-derived vectors / 630 calls across O0,
  O2 LTO and O3 LTO in separate root, caller and driver translation units.
  Explicit endian/pointer codecs check all 37,152 bytes and actual bank
  canaries. Strict aliasing, UBSan traps and fatal LTO type mismatch are
  enabled. Seven defined C mutants fail. Cross-width/private aliases remain
  guest-only, with no native undefined-alias claim.
- The fitted binary and original have identical complete literal states at
  325 actual instruction-access cuts and 160 private aliases. These are
  binary observations, not raw-C physical fault or hardware acceptance.

The 14-file tool family is
`game_sequence_sound_callback_150238d8_match`; its eight tests perform nine
real cold qualification roles in each tools namespace before and after
installation. The independent overlay copies 2,972
identical real-sibling files and links 7,966
frozen dependencies while preserving all 358 unrelated dirty states. Shared
checks pass in both namespaces, with 10,765
old helpers/fixtures freshly fingerprinted. Unchanged broad suites are
explicitly reused, not reported as fresh tests. Routine work used zero Claude
calls. Failed diagnostic/template probes and fixture corrections are retained;
none required changing production behavior.

The actual two-IDO/four-stage private Make equals an independent original
substitution link and the complete image predictor: 487 changed bytes,
comprising 485 code bytes and two symbol-size bytes. All 1,455 objects are
audited; the other 1,454 whole objects and 5,947 named functions are fixed.
All 189,088 protected data bytes across 720 owners remain exact. Ordinary
705-invocation production Make passes in 430.44 seconds,
matches the prediction byte for byte, retains every conversion row and leaves
zero ready compiler invocations.

Selected source SHA-256: `3dd22a89edcfd52e4b10d6d6b1f945a89d06487c772666a52ddcdadefd319592`.
Padded owner SHA-256: `0c088ab97aa203ba0a8bedbf0a122005aab31e3b5e2d416fe73d98a00d08b798`.
Production ELF SHA-256: `b78a82304e63057bb946824feb68bfd78e0f02d668469ad0136ab455b6bcfdf5`.
The deduplicated pre-install bank `private-bank-v37.zip` is independently read
back: SHA-256 `ee81a37c2b7f3eb1e5d746ed5a97bf049de711cfb5a3397cf62546778ed68320`. Frozen baselines, contexts and all
post-install evidence remain owned and are included in the final checkpoint.

Fresh totals are **4,969 / 5,527 (89.90%)**, Game
**4,296 / 4,854 (88.50%)**, Init 492/492 and Debugger 181/181, with zero
address drift and 558 converted functions still different. Six more matches
reach intermediate 90%; 282 more reach the active 95% threshold of 5,251.
The sampled host function is an empty stub without established active-build
provenance. Host, Release and saves remain untouched. N330/N332/N339/N344
stay private and uncredited; the final 27 ASM boundaries remain open.

## Continue the wider goal

- [x] Recover, qualify, bank, adopt and recount `func_150238D8`.
- [ ] Query and qualify `func_150242F8` from a fresh committed baseline.
- [ ] Continue ordinary Game matching, private holds and the ASM inventory audit.

Preserve all banks, frozen baselines, failed probes, contexts and sibling work.
The next candidate gets no credit before the complete acceptance gates.
