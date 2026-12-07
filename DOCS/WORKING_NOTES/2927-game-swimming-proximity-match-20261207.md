# Swimming proximity callback matched - 2026-12-07

`func_150B10F0` now has a complete semantic C body in `conker/src/game/generated_DE5A0.c`. Both standard padders reproduce **all131 retail words with the original88-byte frame**. C emits139 words:83 retained words,48 replacements and eight omitted float-representation spills, checked by56 expected-word/relocation guards. No instruction is inserted; the compiler profile is unchanged.

The actual production recount is **4,898 /5,527 (88.62%) exact C**, Game **4,225 /4,854 (87.04%)**, Init492/492 and Debugger181/181. Address drift is zero and629 converted functions differ. **77 more** reach the current4,975/5,527 threshold. Conversion rows and denominators remain fixed; final inventory qualifications remain open before90% acceptance.

## Recovered behavior and interfaces

The routine occupies VA `0x150B10F0..0x150B12FC`, ROM `0xDE5A0..0xDE7AC`. Its API is **`void(struct127 *actor)`**. It snapshots actor X/Z in the existing integer representation fields at+0x174/+0x178, sets immunity100, and converts the wrapped16-bit heading to the actor's angle field. It makes two separate `func_1505A6F8` distance calls, first `(player0, actor)` and then `(actor, player0)`. The second call is retained even though an immutable pure distance calculation would be symmetric.

The first distance must be below `D_8009F8A0`. The second must be below a height-dependent limit:1000 when the actor is below player0, otherwise `D_8009F8A4 - height*D_8009F8A8`. Player0's water byte must equal1. The angle helper receives reloaded saved coordinates relative to player0 and a zero integer mode. The routine computes remaining reach, conditionally lowers player0's Y using the runtime time scale, and calls the vector helper with wrapped `angle-0x3000`, the derived magnitude, zero pitch and three distinct float output pointers. Its X/Z outputs replace player0's `unk164`/`unk168`. The final seven-argument `func_1505E650(actor,0,1,0,0,0,0)` call occurs on every path.

The seven existing pool words at `0x8009F8A0` are pinned; their SHA-256 is `2325cc841cd4d90b460b844b064abe713c6f67cf38ac63f8db7c1dc830821a29`. `D_800D1550` and `D_800CC2E8` are runtime BSS inputs, with no invented file initializers. The latter is exactly `D_800CC2D0[0].y_position` at player0+24. The native harness uses the same object for this alias.

The existing header qualifies the four direct helper signatures: distance returns f32; angle takes f32,f32,s32 and returns u16; vector takes u16,f32,f32 and three f32 pointers; the final helper takes actor*,u16,four f32 values,s32. All four production helpers remain literal retail, at13,50,51 and95 words. The guest connects the actual13-word distance leaf and reaches all13 words. Other helpers use typed hostile contract models here; their complete recursive semantics or hardware behavior are not claimed.

The sole aligned retail pointer is **`D_80086014[16]`**, VA `0x80086054`, ROM `0x22AB14`; there is no aligned direct JAL. The full43-word registry matches ROM and ELF. The original424-word `func_1504A730` parent dispatches at `0x1504AB2C`, passing A0=S0 in its real delay slot. The current production parent is nonmatching and receives no new credit. The second registry reference, `func_15022998`, only selects4/27 and cannot invoke slot16.

Complete original-parent GPR/FPR liveness, under the explicitly recorded ordinary GP-only o32 formal contracts for its other calls, shows that no volatile GPR/FPR result from this callback is consumed. No guaranteed FP clobber is assumed at those calls. This is a typed interface/dataflow qualification, not recursive semantic recovery of the parent's other callees. The root has one incoming GP argument and no semantic incoming FPR argument. Current source headers and the existing typed callback registry corroborate the void callback ABI.

## Source representation and normalization

The SDK declares the saved-coordinate fields as integers. The C uses local unions to transfer float representations, preserving defined alias behavior without changing shared SDK types. IDO materializes four redundant local stores/reloads for the two initial snapshots and four more for their later reloads. The normalizer folds those eight words, with exact expected words and empty relocation sets. Remaining guards close the entry/load schedule, integer/FPR allocation, local output/distance stack offsets and commutative FP multiplication order. Raw C must independently pass behavior tests; guards do not supply a missing semantic body.

The previous guard ledger is an identical byte prefix. Both full padded owners equal an independent original-body substitution using only the old ledger. The four neighboring raw/padded functions, relocations and complete literal pools remain fixed. Both padded owners have SHA-256 `c16b0eb11a0b91078c196c772933d7b8a0bb3d3d9d00c3e51c139307fab9867a`. Selected source SHA-256 is `333cfdab707efd0c0c9e917a79289322a66adbfe0005d578b4a73b9ce54d2160`.

## Validation

- **Guest:**1,209 cases /3,627 executions compare original, raw and normalized output with an independent model, reaching all131 target words. Cases cover distance/height/reach equality and adjacent floats, wrapped headings/angles, water bytes, signed zero, NaN/infinity branches, runtime time scales, both stack phases and callback mutation. Helpers poison all volatile GPR/FPR values, HI/LO and outgoing homes. Ordered arguments and complete public-state snapshots are checked at every call.64 additional guest-only actor/player alias cases pass192 executions; these overlaps are excluded from native claims.
- **Native SDK32:** the unchanged target body and actual distance C pass1,209 cases at each of O0/O2/O3,3,627 executions, with strict aliasing, trapping UBSan, LTO and ABI size assertions. Typed helpers check all scalar and output-pointer widths. Six compiled negative controls detect first/inner equality, the water byte, angle wrapping, reversed second-call arguments and runtime time scaling.
- **Caller:** the original14-word registry-dispatch window passes36 configurations /432 executions. It covers the0x200 skip gate, a real null registry entry, slot16, both stack phases and four independent sets of poisoned volatile GP/FP returns. Every window word executes. Wrong A0 and parent mutations that read V0/F0 are effective controls. Full-parent runtime execution is not claimed.
- **Object/relocation:**352 controls corrupt/remove every guard or disable each omission in both padders. Twenty actual GNU links cover four external binding sets and signed HI16/LO16 carries, preserving player-Y aliasing and constant spacing. Raw remains honestly139 words; original, normalized and both padder routes remain131 words.347 memory-access cut pairs compare complete original/normalized states; the largest case has49 tracked accesses.

The oracle does not model FCSR. No hardware, gameplay, exception portability or arbitrary NaN-payload acceptance is asserted. The first ABI script imported a constant from the wrong module; the corrected fixture defines the established volatile set locally. Two callee-inventory probes encountered an Init ROM mapping and a switch-JR boundary and remain preserved as failed inventories. None changed production code to fit a test.

## Linked image, production and repositories

The unchanged three-stage actual Make recipe performs one IDO compile, standard generated padding and assembly. All1,454 link inputs /712 C objects are audited. Independent baseline linking reproduces the previous ELF exactly. Original substitution, candidate linking and complete independent prediction agree, with **zero exclusions and no growth**. The full ELF changes **422 target code bytes and 99 metadata bytes**, with **15 named-symbol record permutations** explicitly reconstructed. All **5,947 other named functions**,189,088 protected bytes /720 owners, addresses and progress rows remain fixed. The single production compile reproduces the exact predicted owner/image and actual recount.

Six fresh checks pass in each of two tools namespaces before installation. Four installed interface/ABI, guest, caller and native checks pass in each. Unchanged guard/rebase/fault/image receipts are reused only after exact production source, owner and ELF checks. Thirteen new task files publish the focused suite. The owned sibling overlay contains 478 independent matching copies and 4445 immutable fallbacks; the actual dirty sibling is untouched. Two shared-wrapper checks pass. Raw text, function extents, relocations and all non-debug sections are pinned; raw .mdebug path strings may differ between replay directories. Full padded objects and ELF use whole-file comparisons.

Graphify receives scoped AST reconciliation, retaining all historical IDs and neighboring annotations. No full-corpus extraction is claimed. Claude calls:0. Host applicability is cache-only: no host source edits, builds or launches; Release stays frozen. Tools are committed before the consumer pin/source/docs. No remote push.

Production ELF SHA-256: `f1402dfc855157ccc548080c2d51f465df2d91b83b54ce842ac1fd75cdf62efc`.

Evidence: `conker/build/game-next-function-150b10f0-n284-private/`, particularly `abi-v13.json`, `selection-v14.json`, `guest-v15.json`, `native-v16.json`, `caller-v17.json`, `objects-v18.json`, `images-v19.json`, both namespace suites and `production-audit.json`.

## Continuation

Continue the active90% Game matching goal. Preserve the sealed N283 checkpoint and all1,849 independent artifact pairs, earlier banks, private/uncredited `func_1502C408` and `func_15008BF0`, and the frozen host Release. Coupled decoder ABI, N269 rounding,27 absolute-stub classifications and the progress-span inventory audit remain open before final90% acceptance. Authorized lossless cleanup already reclaimed1,223,316,954 allocated bytes across515 old scratch files, with zero deletions. README changes remain aggregate rows only.
