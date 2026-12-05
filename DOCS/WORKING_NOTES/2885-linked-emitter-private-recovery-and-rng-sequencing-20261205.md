# Linked-emission callback recovery and RNG sequencing - func_150FAAEC

The complete private C recovery now passes finite guest, native SDK32 and real-dispatcher checks. It is **not installed or byte-matched**: the selected routine emits 131 words with a 200-byte frame, versus retail's 126 words and 176-byte frame. Accepted production remains **4,859 / 5,525 (87.95%)**, Game **4,186 / 4,852 (86.27%)**, zero address drift and 666 differences. **114 more** accepted matches reach 90%. This work adds zero matching credit.

## Recovered interface and behavior

The original slot is VA `0x150FAAEC..0x150FACE4`, prepared ROM `0x127F9C..0x128194`, owner `generated_126F60.c`. The real 45-word `func_15149264` dispatcher invokes callback slot `0x57` in `D_8008A4E8`; its entry is VA `0x8008A644`, ROM `0x22F104`. The callback takes one `struct260 *` record and has no consumed result. The preceding `func_150FAA40` constructor installs this callback and its 12-byte payload.

The payload at record+0x28 contains two descriptor pointers and an accumulator. An initial float RNG draw always happens. The callback adds `(D_800A1DB8 + draw * D_800A1DBC) * D_800BE9A4` to the accumulator. While the accumulator is strictly greater than one, it obtains positions from both descriptors, selects a resource by unsigned 32-bit remainder, generates duration and scale, submits the ten-word `func_150F4570` call and subtracts one. Lifetime is `750 + unsignedDraw % 3`; slot/context come from bytes 0xC and 1.

The private source uses the live signed RNG declaration with explicit unsigned casts, the record-pointer callback type and the existing integer-return emission-callee declaration. The emission result is unused; no return-value meaning is inferred. The callee is still a production C placeholder. Its complete declaration and any other C callers still require an adoption audit before installation.

## Two errors caught before adoption

`selection = RNG() % globalCount` does not order the global read after the call in C. GCC O0 actually reads the count first; IDO and retail read it afterward. A callback that changes the count exposes this at the second emission. The selected source sequences `randomValue = (u32)RNG();` before the remainder statement. Captured x86 disassembly proves the read moves across the call, the earlier source is an effective native negative control, and the entire IDO target text/bindings remain unchanged.

The reused corner-quad SSE primitive has no division operation. The initial semantic-v1 receipt therefore used its default-zero arm for the reciprocal and is explicitly revoked. A task-local copy adds only `_mm_div_ss`, with `1/2` and divide-by-zero witnesses under all four rounding modes. The old backend fails these witnesses. The shared fixture is unchanged. An opcode-scope audit confirms the preceding N236 target and its connected angle helper require no division and use supported operations; their completed qualification scope is unaffected.

## Measured private evidence

- Fresh selected-candidate guest screen: 1,536 cases / 3,072 original/raw executions. Public memory, logical call arguments, values, preserved registers and modeled FP status agree at all four rounding modes, both stack phases and zero through four iterations. Live callbacks mutate coefficients, table pointers/count, descriptor links, accumulator and record bytes. Both inclusive-bound and early-table-cache controls fail. Coverage reaches 124/126 original words and 129/131 raw words; the remaining words are the two divisor-break instructions.
- Fresh selected-source native SDK32 screen: 1,536 cases per O0/O2/O3/LTO profile, 6,144 executions. It uses real owned record/vector arrays, direct and volatile callback routes, a provider in a separate translation unit, strict aliasing, trapping UBSan and all four rounding modes. It compares 696 public bytes, call values and modeled status. Six effective controls reject the inclusive bound, reciprocal, duration, lifetime, slot and unsequenced count read.
- Real original dispatcher: 2,312 cases / 4,624 executions with either original or raw target connected. All 45 dispatcher words execute, including callback skips, lifetime updates and cleanup routes. The one-word target interface, unused result and complete modeled public state agree. This machine-only receipt was run on candidate19 and reused for candidate20 only after proving all 18 raw owner payloads, bindings and pools identical. Candidate20 receives fresh guest and native runs.
- The actual ordinary O2/g3/mips2/o32 compiler stage preserves all 17 raw neighbors and owner pools. Twenty complete-source/profile screens are retained. O1 and no-constant-register profiles alter established neighbors and are rejected; no build profile change is adopted.

Downstream services, position/emission helpers and cleanup callbacks are typed opaque contracts in these checks. Private workspace pointer values are abstracted. These results do not establish raw private-frame alias or fault identity, original downstream-helper execution, hardware traps/timing or gameplay acceptance.

## Remaining matching work

- [x] Recover the dispatcher, constructor relationship, record layout and complete candidate behavior.
- [x] Qualify the finite/public behavior, native source order and real dispatcher bridge.
- [ ] Close the 131-to-126-word and 200-to-176-byte-frame differences. The compiler hoists three global **addresses** into saved GPRs and shares the comparison/variation constant one, where retail uses separate FPRs. Caching global **values** before callbacks changes the required behavior and is rejected.
- [ ] Complete any instruction-normalization proof, both whole-owner padders, binding/carry-seam and literal fault/alias qualification. No normalization rows have been written.
- [ ] Audit callee declaration adoption, original helper integration, actual complete Make recipes and strict whole-image prediction. Package and validate the tools in both independent namespaces; then install, build, recount and run the installed/committed gates.

## Custody and review

The task is `conker/build/game-linked-random-emitter-150faaec-n237-private`. Its initial immutable bank contains 7,368 pinned inputs and 7,296 frozen copies from committed N236. Candidate20's full-owner source SHA-256 is `0ced46ae0080ccbcff4aaaea06aaa80158b45cb7137bb198f6c63f200b1fc078`; raw owner SHA-256 is `f1f7bc1816d2bd8e05ae340581e7bb375228e6c35f972c79b13b9388cb0525d3`. The production source, guard ledger and ELF are unchanged. Root README aggregate rows remain valid and are untouched.

One bounded, tool-disabled Claude advisory was attempted and completed for the difficult lifetime question. Its suggestion to cache globals before callbacks was rejected; a constant-qualification control did not close the layout gap. No suggestion was accepted as evidence without local verification. No further advisory call was used.

The dirty standalone tools checkout, parked candidates and previous banks remain preserved. There is no usable sibling host source checkout; no host edit, build or launch is included, and frozen Release artifacts remain untouched. Continue this same target from the private checkpoint; the wider 90% goal remains active.
