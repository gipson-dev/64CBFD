# Radial burst emitter update direct match - 2026-12-11

`func_151B9CB0` now matches all **147 instructions directly from semantic C**,
with its original **120-byte frame** and **one alignment NOP**. No new guards,
compiler profiles, shared headers or helper changes are required. The two
coordinate/timer captures restore the final ten source scheduling/allocation
differences; the complete source is readable and uses recovered emitter fields.

The actual production recount is **4,946 / 5,527 (89.49%)**, Game **4,273 / 4,854
(88.03%)**, Init 492/492 and Debugger 181/181, zero address drift, 581 different.
**29 more** accepted matches reach 4,975 / 5,527 and the current 90% goal.
The previous baseline is consumer `dbfca094dbf34016690d08190e8b3407d91669df` /
tools `e01e7cebbf66aa00a98f9176f4bde27539e73ee5`.

## Recovered behavior and actual callback

The owner is `conker/src/game/generated_1E6B40.c`, original `conker/asm/1E6B40.s`.
The function occupies VA `151B9CB0..151B9EFC`, ROM `1E7160..1E73AC`, followed
by the alignment word through `151B9F00` / `1E73B0`. Its 148-word original
slot SHA-256 is `3a6eb248abe52e2c8f341a900a6dc94db7e5fac4b28602501667d27c6e23dae6`.

`D_8008B4A8` contains 101 descriptors of 52 bytes. Type 7's primary update slot
is `8008B614`, ROM `2300D4`, and points literally to this function. Its actual
SDK interface is `void(struct102 *)`. The complete currently linked 74-word
`func_151670C0` dispatcher is byte-identical to retail and forwards that record.
This is the update-table base, distinct from the later cleanup-table alias.

The 44-byte `RadialBurstEmitter1E6B40` shares the existing constructor's layout.
It names the owner/view bytes, position-address word, texture/orientation bytes,
three signed coordinates, vertical base/range, speed base/range, packed upper
half, size, burst count and remaining timer. The constructor's field and argument
names are updated; its emitted instructions remain fixed. Unknown header bytes
retain explicit storage rather than inferred meanings.

The callback captures the position source once. A nonzero address supplies three
floats, each truncated to a signed word then narrowed to a signed halfword.
Otherwise it captures the stored three signed coordinates. Those coordinates
remain fixed across every later call even if a provider changes the record or
position memory.

The first loop emits while its signed index is below the current signed burst
count, rereading that count after calls. Texture/orientation, vertical/speed
parameters, size, packed upper half and owner/view are also reread for each call.
The second loop always emits four times. Its vertical base is `base*3/2`, with
negative odd values divided toward zero; its vertical range is doubled.

Both calls use seventeen O32 words and ignore the return. The scaled vertical
parameters are full signed words at this boundary: narrowing doubled -32768 to
zero, or 32767*3/2 to a signed halfword, would change the original call. Other
constant arguments are the unused -80 slot, heading 0.0f, heading range 360 and
spawn distance 15. The still-unrecovered callee performs its own halfword reads.

After all emissions, the callback captures the signed remaining halfword and
subtracts the current SDK signed-word `D_800BE9E4` with explicit unsigned
low-word arithmetic. A negative signed result calls the actual typed
`func_1516972C(struct102 *)`; otherwise its low half is stored back. Cleanup's
internal allocation/list effects are a bounded provider contract in these tests.

## Whole-owner ABI repair and matching boundary

The local seventeen-argument declaration of unfinished `func_151B9690` causes
IDO to emit four incoming A0..A3 home stores before its existing zero-return
body. Its symbol size therefore changes from 3 to 7 words. **It remains a
placeholder, unmatched and uncredited.** Its original complete 181-word private
recovery remains held by the measured RNG2 speed-snapshot counterexamples in
[Note 2982](2982-game-radial-sprite-emitter-private-recovery-and-lifetime-hold-20261211.md).
Historical return/unused-parameter types are not inferred from ignored values.

All seven neighbor words are explicitly accounted for: the four standard O32
home stores plus the prior unchanged 12-byte zero-return body. The two other
raw and padded owner functions and all pools remain fixed. Independent reference
assembly substitutes the retail callback and exactly that declared ABI prefix;
both complete owner padders agree with it. No function/object exclusion hides
the neighboring change, and the guard manifest remains byte-identical.

Selected source `candidate-v10.c` SHA-256:
`66c802cf83a380e448dc635ce18d6396b2b10a32541f4337750e69155e1c38c6`.
Raw complete-owner SHA-256:
`2e82712fc8eb03a8b38108375e91794b726f9fa834e8b3da433f041f86721db7`.
Both complete padded routes SHA-256:
`b15f8039b75ae8b389c10a22ba79b95a2e4c8e74a909f97414db2c0c959fc4f6`.

## Fresh checks and independent image evidence

- **495 guest cases / 990 executions**, including both legal stack phases,
  all 256 input bytes, changing counts/parameters, captured coordinates,
  signed scaling, full-width arguments and modular timer boundaries.
  145 of 147 words execute; duplicate words 19 and 135 are unreachable and
  still compare literally. **425 fired access cuts** compare complete states.
- **28 SDK/layout pins and 80 incompatible-declaration/layout rejects** across
  actual IDO and native32. SDK `s32/u32` are long32, not `int` aliases.
- **480 native32 cases per O0/O2/O3 profile**, with undefined-behavior traps,
  strict aliasing and LTO at O2/O3. All 44 record bytes, position/global values,
  calls and observations are checked. Eight effective wrong bodies are rejected.
  Fifteen invalid float-conversion cases remain guest-only, as do argument-home
  interference probes. The C test entry explicitly realigns the kernel stack:
  GDB traced the failed preliminary O2 run to an unaligned entry-point MOVAPS,
  not to a change in the recovered MIPS body. Failed probes remain available.
- **186 complete dispatcher cases / 372 connected executions**, covering empty
  heads, both rows and repeat-record paths. 73 of its 74 pinned words execute;
  wrong registration and missing node forwarding are independently rejected.
- Both complete owner padders, the separate 4-byte tail, all three named
  relocation bindings and **16 actual GNU links** across signed HI/LO carries.
- Ordinary private Make executes the real **three-stage recipe / one IDO**.
  Its full link, independent reference link and literal complete-image
  prediction agree. All **1,455 objects** are audited; the other **1,454
  objects** and **5,946 named functions** are byte-identical.
- **189,088 protected bytes across 720 owners** are exact. The full image has
  **461 changed bytes: 458 code and 3 symbol-size metadata bytes**, zero growth,
  zero symbol permutations and zero exclusions. Five corruption controls fail.
- All six focused public tests run freshly in each tools namespace before and
  after adoption: **four passing six-test runs**. The real tools sibling's
  **358 dirty states** remain preserved. Shared checks pass in both namespaces;
  all **10,400 older Python/JSON helpers and fixtures** are freshly fingerprinted.
  Unchanged broad-suite results are reused explicitly, not reported as new runs.

Production Make uses **one IDO invocation**, no forced-old dependency overrides,
and then reports zero additional compilations when ready. Its ELF SHA-256 is
`503eb01a3e8b4dd7fc91a4064abac84a54f28dcd8d13f31dc508468952031c4c`.
The final audit verifies all **14,508 prior inputs**; exactly the selected source,
its object and the ELF change before documentation/graph publication. Original
assembly, headers, profiles, layouts, symbols, progress CSVs and linker map stay
fixed. Only the two aggregate exact-match rows change in the root README.

## Ownership, graph and continuation

Ignored evidence is under `conker/build/game-next-function-151b9cb0-n340-private/`.
The independently read-back 1,093-file / 514-blob `private-bank-v34.zip` is
5,867,740 bytes, SHA-256
`807f0dcc9d602d21d95a98e1b831e03b81d64c48e8815cc9199cce442bed9e57`.
The protected baseline and 2,006-file compiler context remain separate.

The local Graphify query was used before source fitting. Graph publication must
retain every old ID and all 33 N327 audit annotations; use the final graph
receipt for its measured scoped reconciliation. This is not a claim of a new
full-corpus extraction. Routine N340 work used **zero Claude calls**; N339's
single packet-only advisory and its unresolved allocator hypotheses remain
documented separately.

The legacy `64CBFDOGL` sibling path was audited read-only. It contains generated
scene outputs and is not a current Git checkout. The sampled callback there is
a scene stub; its configuration reads ROM words, not this decomp C owner.
No host patch or regeneration follows from this source match. Active host build
provenance and runtime/gameplay acceptance were not established; Release and
saves were untouched.

Continue ordinary Game matching at same-owner `func_151B9964`. N339/N332/N330
remain private and uncredited, and the final27 assembly inventory stays closed.
Keep all failed probes, private candidates, baselines and banks. No push is
performed by this checkpoint. The 90% goal remains active.
