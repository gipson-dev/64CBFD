# Linked-emission callback guarded byte match - func_150FAAEC

`func_150FAAEC` is installed as complete semantic C and matches all **126 retail words**, including its **176-byte frame**. The production ELF recount is **4,860 / 5,525 (87.96%)** overall and **4,187 / 4,852 (86.29%)** in Game, with zero address drift and 665 differences. **113 further accepted matches** reach the established 4,973-function threshold for 90%. Init remains 492/492 and Debugger 181/181. Conversion rows are unchanged.

This closes the matching/adoption work left in [Note 2885](2885-linked-emitter-private-recovery-and-rng-sequencing-20261205.md). Its sealed checkpoint and earlier private candidates remain unchanged. The wider 90% goal remains active.

## Recovered behavior and ABI

The original function occupies VA `0x150FAAEC..0x150FACE4`, prepared ROM `0x127F9C..0x128194`, in `conker/src/game/generated_126F60.c`. Original dispatcher `func_15149264` invokes it through slot `0x57` of `D_8008A4E8`, with one `struct260 *` and no consumed result. Constructor `func_150FAA40` attaches its twelve-byte payload at record+0x28: two descriptor pointers and a floating accumulator.

An initial float RNG draw always happens. The accumulator gains `(base + draw * spread) * step`. While it is strictly greater than one, the callback obtains both positions, selects a resource with unsigned 32-bit remainder, generates duration `25 * draw + 30`, reciprocal duration and scale, submits a ten-word emission call and subtracts one. Lifetime is `750 + unsignedDraw % 3`; record bytes 0xC and 1 supply slot and context.

The integer draw and resource-count read occupy separate C statements. This preserves retail's post-call count reload even when a callback changes the count. The live RNG declaration stays signed, with explicit unsigned casts at the two modulo sites.

`D_80088B2C` is a twelve-byte resource record: a byte count, three reserved bytes, a `u16 *` identifier table and an `f32 *` scale table. The linker aliases `D_80088B30` and `D_80088B34` are the fields at offsets four and eight. SDK32 size/offset assertions, endian-aware identifier fixtures and coupled GNU rebases qualify this layout. The `u8` emission parameter preserves retail's low-byte identifier selection, including fixtures with nonzero high identifier bytes.

## Compiler layout and guarded transformation

Forty-three complete-source screens are retained. The selected ordinary O2/g3/mips2/o32 body is **127 words/frame 184**, with 24 identical words at the same raw index. Declaring the variation unit before the vector arrays and assigning integer one in the active branch recovers both separate constant-one FPRs, all six saved FP pairs and the exact exposed vector addresses: entry-SP minus sixteen and minus twenty-eight. No profile change, dummy local or global-value cache is adopted.

The remaining raw differences are compiler bookkeeping and scheduling. The checked derivation maps the six saved GPR roles, reduces the frame by eight bytes while preserving the exposed buffer addresses, folds three equivalent accumulator addresses and reconstructs the separate resource-field address loads. It omits the cached address's save, restore and ADDIU, and inserts two pure HI16 materializations. A permutation selects the retail schedule only after the complete multiset of derived instructions and bindings agrees. Branch displacements are recomputed from mapped source targets. Every output word has an explicit derived-atom provenance entry.

**83 target guards**, with two insertions and three omissions, implement this derivation. One guard preserves retail's commutative floating-multiply operand order. The source correspondence is a finite, masked-FP contract; it does not equate raw hardware NaN payload choice, trap PCs or private frame images. Original and normalized literal instructions/bindings are identical, including exceptional modeled cases.

Raw compiler register metadata changes explicitly: GPR mask `A301FFFE -> A37FFFFE`, FPR mask `000F07D5 -> FFFF0FF5`. Nonmetadata pools and all seventeen raw neighbors stay fixed. Both complete padded owners, including all assembled metadata and labels, equal independent substitution of the original assembly.

The ten-word declaration of `func_150F4570` is adopted in `generated_121A20.c` with its existing `s32` return type. Its body remains the zero-return placeholder. IDO emits four unused private incoming argument-home stores for that declaration; four additional expected-word/binding guards omit them. Both complete padded callee owners remain identical to production's prior object, and all five other raw functions remain fixed. This callee receives **zero recovery or match credit**. Its original 216-word service remains unfinished.

## Qualification evidence

- A symbolic entry/loop-induction proof covers ten terminal path/stack-phase combinations, arbitrary public aliases and arbitrary ABI-compliant helper effects on public storage and exposed vectors. It proves the preserved logical roles across any number of iterations, the strict test, live reloads, call words and saved-register restoration. The immutable modulo-three break is unreachable; count-zero is checked only as a guest prefix, outside defined portable C modulo behavior. Six effective controls reject wrong threshold, reciprocal, lifetime, table field, decrement store and a count read before the RNG effect.
- Each full public namespace replay runs 1,536 guest cases / 4,608 original/raw/normalized executions, with all four rounding modes, both stack phases, zero through four iterations and live callback mutations. Native SDK32 runs 1,536 cases at each of O0/O2/O3/LTO: **6,144 executions per namespace**. It uses real owned record/vector arrays, a separate provider translation unit, direct/volatile callback routes, strict aliasing and trapping UBSan. It compares 696 public bytes, argument values and modeled FP flags; all six native negative controls fail.
- Original connected helpers run 256 cases / 768 executions: both 18/25-word RNG routines, the 218-word position helper, 216-word emission service and eleven-word copy loop. **484 / 488 helper words execute**. The four missing instructions are duplicated position/emission setup and branches for a disabled emission or zero lifetime; this callback enables emission and supplies lifetime 750 through 752. Independent seed evolution and draw counts agree. All four descriptor modes, emission early exit, and allocation success/failure are covered. The raw finite fixtures have zero public-padding differences; three unspecified emission-payload padding bytes remain outside a universal raw-C contract. Original/normalized checks compare every physical byte and register. Normalization, trigonometry, rotation and factory allocation remain typed bounded services.
- The complete original 45-word dispatcher runs 2,312 cases / 4,624 executions per namespace. All its words execute, including callback skips, lifetime updates and cleanup routes. The callback pointer/result interface and complete modeled public state agree.
- Literal original/normalized checks include **222 access cuts, 117 sparse boundaries, sixteen additional alignment/private-alias pairs and 240 exceptional IEEE cases / 480 executions**. All modeled register/memory/access/call/FP-status/PC prefix states agree. Hardware R4300 exceptions, timing and gameplay are not asserted.
- Both complete-owner padders and stale-word/binding controls pass, including four controls for the typed placeholder's unused homes. Sixteen actual GNU links cover all ten symbols and all four HI/LO carry seams, keeping resource fields coupled at offsets zero/four/eight.
- Four qualified compiler invocations execute the actual twelve Make stages for the two before/after owners. A rejected unprotected typed-placeholder recipe is retained separately. All **712 production objects** are audited. Independent baseline relinking reproduces the prior ELF; independent original-ASM substitution equals the proposed C link.
- The strict predictor reconstructs **every ELF byte with zero exclusions**: 497 changed bytes, consisting of 392 target code bytes and 105 metadata bytes. Nine symbol/string permutation positions come only from the independent original-ASM link, with every definition preserved except the target extent `12 -> 504`. All **5,948 other named functions**, all **189,088 protected bytes** and all **720 protected owners** remain fixed. Production rebuilds exactly two owners and produces the predicted ELF; its actual recount supplies the accepted numbers above.

The public package contains fourteen task files in `64CBFD-Tools`. Full suites pass in the embedded checkout and an independent frozen tools namespace, before adoption and after installation; committed bytes are rechecked at closure. The real dirty sibling checkout is preserved. The first packaged run exposed a unittest argv/label bug; the corrected fresh runs supply the accepted receipts. Earlier finite native/guest receipts are kept as separate evidence.

## Reproduction and custody

The task is `conker/build/game-linked-random-emitter-150faaec-n237-private/matching-v4`. Its `baseline`, sealed predecessor and old private banks are preserved. The initial audit rereads 7,369 live inputs, 7,297 frozen copies and 364 previous private artifacts. The independent namespace uses 372 identical files from the real sibling and 3,968 frozen dependency fallbacks; it does not overwrite that checkout.

From the prepared consumer root in WSL, use a new output child for each run:

```sh
CBFD_CONSUMER_ROOT="$PWD" \
CBFD_LINKED_EMITTER_OUT="$PWD/conker/build/game-linked-random-emitter-150faaec-n237-private/matching-v4/replay-manual-new" \
python3 -B -m unittest tools.tests.test_game_linked_emitter_150faaec -v
make tools-check
```

The focused replay requires the pinned local frozen baseline and licensed private input; an existing output directory is rejected. The tools repository does not contain those inputs.

The installed owner source SHA-256 is `3568bd5b38afad133d089263d577cfbf5df3e87f8a749f0581eb10c187bac21e`; padded owner `00954d8df1b947873226ff1ee51eed0b51cdd99cbd35936ab998a55ca9ea40e8`; adopted guard ledger `c726e5758b7bd7161c9235ea79f1ca09732ba758c7932f8857acbe35eaf64b4d`; production ELF **`d5797f3c43b8cd5d866fd3cb1478dbec56d2a08a9138d1a3b0f6c30dbeefc68f`**. Old guard bytes are preserved as a prefix. No additional Claude call is used; the previous address/value-cache advisory remains rejected.

Graphify is refreshed with scoped AST reconciliation and retention of all prior IDs and annotations. This is not a full-corpus extraction. The main README changes only its two aggregate matching rows. No remote push or host edit/build/launch is included; frozen host Release and parked candidates remain protected. Continue with the next ordinary unmatched Game routine after banking this baseline.
