# Radial effect burst match - 2026-12-13

`func_1514AB5C` now replaces its zero-return placeholder with the complete
144-word radial particle burst at VA `0x1514AB5C..0x1514AD9C`, ROM
`0x17800C..0x17824C`. Its 208-byte frame, saved-register lifetime, signed
halfword count and twelve-argument O32 interface match retail. The result is
**4,979 / 5,527 byte-exact C functions (90.09%)**, Game **4,306 / 4,854
(88.71%)**, Init **492 / 492**, Debugger **181 / 181**, zero address drift,
and 548 different C functions. The active goal is **95%**: 5,251 exact functions,
**272 more**; the earlier 90% milestone is complete.

The recovered routine samples a byte angle, its quarter-turn partner and three
float RNG values for each particle. It combines the caller's X/Y/Z, radius,
scale/drift bases and ranges, then submits a 72-byte descriptor to
`func_15149550` with `(10, 0, 0, 255, 1)`. Lifetime is the unsigned integer
draw modulo the sign-extended lifetime range plus one, offset by the signed
minimum. A nonpositive signed count performs no RNG or creator calls.
Descriptor header, Y and coefficient fields initialize once per burst;
provider mutations persist between submissions. Seven original unwritten
bytes remain unwritten: `0x35..0x37` and `0x3C..0x3F`.

Of 144 words, **139 emit directly from C**. Five expected-word guards exchange
the independent resource halfword stores at words 32/33 and normalize the
three-word RNG byte setup at 57..59. The preceding MOVE establishes `A0=V0`;
both schedules leave `S0=V0&255`, `A0=V0-64` modulo 32 bits and `T4=A0&255`.
The frame, word count, original 154 owner guards and compiler profile remain
fixed. There are no insertions, omissions or forced frame/padding changes.
All 35 other owner functions remain fixed, including its GLOBAL_ASM neighbor.

The compiler emits the seven original float words for `0.045f`, `0.7f`,
`22.6f`, `13.786f`, `57.969f`, `42.714f` and `118.763f`. Their 28 bytes match
both ROM `0x24A270..0x24A28C` and retained data `0x800A57B0..0x800A57CC`.
The new fail-closed checker verifies the complete 32-byte compiler pool,
including four alignment bytes, all 36 raw function bodies and bindings, and
exclusive target ownership of pool references before binding to `D_800A57B0`.
Only the original 28 literal bytes are reused; compiler alignment never
overwrites the next retail constant. Six effective controls reject changed
literals, alignment, writable data, target/neighbor code and relocation kind.

The sole direct caller is the complete 117-word `func_151A743C`, with its
72-byte frame and JAL at ROM `0x1D4A50`. Correcting its Z formal to `f32` and
the callee's count prototype to `s16` preserves every physical instruction and
all seven functions in `generated_1D43B0`. Its aligned callback pointer is at
ROM `0x22E404`; arbitrary computed dispatch beyond the bounded census is not
claimed. The complete original parent executes into raw, original and fitted
target streams in **64 cases / 192 runs**, including ground/disabled gates,
optional animation cleanup, variant choice and genuine argument marshalling.

Qualification passes **2,192 independent-reference guest cases / 4,384 runs**,
all 72 descriptor bytes, provider mutation/reuse, signed boundaries, four
rounding modes, sticky flags, GPR/FPR restoration and canaries. Normal cases
reach 143 words; twelve explicit guest runs exercise original break 7 at the
remaining word for a zero divisor. That trap uses an explicit private DIVU
state choice; native division by zero is excluded. Twenty real GNU links test
five low-half layouts including `0x7FF8`, `0x7FFC` and `0xFFF8` while preserving
the seven literal-slot relations. Ten stale guards reject; 192 literal
original/fitted access cuts agree. Raw interior fault-prefix identity is not
claimed across independent schedules. Both padders equal an independent
pooled-original substitution in the complete owner.

SDK32 cross-TU native validation runs **436 guest-checked vectors / 2,616
calls** at O0, O2-LTO and O3-LTO, with strict aliases, UBSan and fatal LTO type
checks. It compares 65 defined descriptor bytes and avoids reading the seven
unwritten bytes. Eight semantic source controls fail as expected. Four quiet
SDK/type compiles and sixteen effective wrong-layout/API rejections cover
the two recovered functions. Existing unrelated owner native diagnostics
remain outside that focused type gate; actual IDO Make still compiles and
audits both complete owners.

All seven packaged tests and six roles replay freshly in the embedded tools
and independent sibling overlay, with four actual IDO compilations per replay.
The overlay retains 2,972 independent matching sibling files and 8,115 frozen
dependency links; all 358 real sibling dirty states remain intact. Shared
checks pass in both copies with 10,914 unchanged helper/fixture fingerprints.
Fresh installed input/object/full-image checks run in both namespaces;
qualified semantic and Make receipts are explicitly reused under exact hashes.
Routine work used zero Claude calls.

Private actual Make uses the target's six-stage route, including both ASM
processor passes and the new literal check, plus the caller's three-stage
route. The independent full-image prediction accounts for **468 changed bytes:
452 code and 16 metadata**, with two closed symbol-order moves, zero image
growth and zero exclusions. All 1,455 objects, 1,454 other complete objects,
5,947 other functions and 189,088 protected bytes across 720 owners are fixed.
After detaching reachable outputs from frozen hardlinks, ordinary production
Make performs **705 planned IDO calls**, no forced old targets, in
**452.55 seconds**. The complete ELF, map and conversion rows
agree with the prediction; remaining compiler jobs are zero.

Selected C SHA-256: `506467f84636ff9770416b2bc93685bc26ebc68741ab645f2772a3fb9cc8c225`.
Padded owner SHA-256: `04a2d723913819670559a8722ead0a28fff8d31ceb8465b047b30b53a6d44f3f`.
Production ELF SHA-256: `ade784b9f467a8c894b7c3c38b4021375b39bf4f2d89efb5564e685d1ffbaa0e`.
Native vector SHA-256: `4b85857b93ba6619674b5ae072e1e4a77fe456340ca787d5af8726edca084e65`.
The read-back bank `private-bank-v25.zip` has SHA-256
`ae2305a9fe172053e9eac3fb971a92573496c2b955e4c31e89cc125104b04043`. Final committed evidence also banks production,
documentation and Graphify receipts. Graph refresh retains prior IDs and
annotations; full-corpus re-extraction is not claimed. Root README changes
only its two aggregate rows. The creator and sampled host remain placeholders;
full gameplay rendering is not established. Host source, frozen Release and
saves remain untouched. Six private holds, C deferrals and the 27-function
original assembly boundary audit remain open.

- [x] Qualify, bank, adopt and recount `func_1514AB5C` with its caller ABI repair.
- [ ] Qualify the next ordinary Game function toward active 95%.
- [ ] Continue private holds, C deferrals and the original ASM boundary audit.
