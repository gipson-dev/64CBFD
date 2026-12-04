# View actor display pass: guarded C match

`func_151135C4` in `conker/src/game/generated_13D350.c` is recovered as `Gfx *(Gfx *, s32 mode, s16 view)`. Its complete semantic C body emits **132 words with the retail 80-byte frame** under the unchanged `-O2 -g3 -mips2 -o32` profile. **123 words match directly**; nine relocation-aware expected-word guards normalize one closed setup-scheduling cycle. All 132 padded words and 23 bindings equal retail. There are no inserted or omitted words, filler, source assembly, forced registers, compiler-profile changes or shared-header changes. Raw C is not byte-exact.

Production acceptance raises the total to **4,842 / 5,525 (87.64%)**, Game to **4,169 / 4,852 (85.92%)**, with zero address drift and 683 still different. Init remains 492/492 and Debugger 181/181. The 90% threshold is 4,973, requiring **131 more matches**. Conversion counts do not change; the target and its helper placeholder were already represented as C.

## Recovered behavior

The routine converts mode to draw flags 0 or 16, calls the initial setup helper, clears/sets the original geometry fields, and submits per-view/page setup data. It then walks the view's counted list of `{u16 actor_index, u16 parameter}` pairs. Each draw submits the current actor descriptor at stride 0xA0, matrix at stride 0x40, signed view, pair parameter and flags. It returns the advanced display-list cursor after restoring the identity matrix and geometry settings.

The byte cursor, separate returned-cursor variable and local declaration order preserve the original frame, spill and register lifetimes. List roots, count, page and actor storage reloads around helper calls are intentional. The local lookup macro makes repeated accesses readable without introducing a compiler stack home. Named SDK operations preserve the exact command fields, including the explicitly unnamed microcode bit `0x00400000`; no standard meaning is invented for that bit.

The `game_45B80.c` prototype and three calls now use the recovered pointer return/argument directly. All 16 raw caller functions, bindings, pools, allocatable sections and the complete padded caller object remain unchanged. The adjacent `func_151137D4` placeholder receives only a pointer return type; its old-style parameter list and null-return body remain machine-identical and uncredited. Its actual six-word retail call contract is checked separately. The original lighting/draw helper bodies remain outside this recovery, so no complete native-helper or renderer acceptance is claimed.

## Nine-word schedule proof

Retail indices 60–68 contain eight invariant address/stride setup words followed by `move s1,zero`. The compiler emits the order `[68,60,61,62,63,64,65,66,67]`. Every other body word is identical. Relocations move with their instructions. The eight setup instructions have no RAM access, call or branch, and neither read nor overwrite S1. No internal or external control edge enters the middle of the cycle.

On the zero-count path, the original branch delay executes a LUI while raw C executes the byte-cursor zero. S1 is saved/restored and unused in the skipped loop; target outputs, RAM and ABI state agree. This does not claim raw CPU-register identity at arbitrary fault PCs. The guards restore the complete literal instruction stream. All prior guard bytes remain the exact prefix; only nine rows for this target are appended.

## Owner, recipe and image gates

Both complete padders reproduce the unchanged baseline and selected owner byte for byte, including symbols and metadata. All **33 neighbors**, two retained `GLOBAL_ASM` bodies, pools and every allocatable raw section remain fixed. The generic padder initially lacked the owner's **21 original jump-label exports**; using the existing qualified `restore_labels` helper resolves that difference. The production generated-object recipe already preserved those exports. No symbol or metadata difference is ignored.

Fresh actual Make qualification covers **16 stages / four private compiler invocations**, including the owner's original assembly preprocessing/postprocessing. Two scoped production compiler invocations reproduce the selected object and complete ELF. The audit checks all **712 production objects** and all **7,146 pinned inputs**. Only two C sources, the ledger, target object and ELF change. Caller object, other objects, shared headers, layout, profiles and conversion rows remain fixed. Existing CRLF-header/caller diagnostics are retained; comparisons normalize only the exact source filename where needed.

The production ELF equals the independent baseline-C/original-ASM reference and the candidate prediction byte for byte. Exactly **422 bytes** change: **420 code bytes and two symbol-size bytes**, changing the target extent from 12 to 528. All 5,948 other named functions and **189,088 protected data bytes across 720 owners** remain fixed. There are **zero metadata permutations and zero whole-image exclusions**.

## Execution and rejection evidence

- Guest: **1,814 cases / 7,256 executions**, reaching all 132 body instructions. Full RAM/frame, cursor, helper packets/effects and caller-saved clobbers are checked across original, raw C and both padded streams. Cases cover empty and changing counts, signed/high-word views, byte pages, full u16 actor/parameter values, mutable roots and private-home/global/output aliases.
- The original three-word `func_151733D8` identity helper is pinned against frozen assembly and connected directly in 72 guest cases. Other cases use adversarial bounded services to check reloads and clobber tolerance.
- **292 literal access-prefix triples** compare original and both padded streams. A further 292 checks establish raw memory/call/access-prefix agreement, without claiming raw CPU fault-state identity. Fifteen literal backing faults agree. An explicit output/frame alias overwrites the saved return address; its modeled control escape is distinguished from a normal return.
- Native32: separate target/driver translation units pass **972 calls per profile** under O0, O2, O3 and two-TU LTO: **3,888 calls** total, using direct and volatile function-pointer calls. Full u16 actor indices have real backing storage; native views/pages are 0/1, with disjoint output, globals and tables. All 512 output commands/canaries, helper packets, returned cursor and terminal globals are checked. Private-frame aliases and complete native parent/helper rendering are not claimed.
- Fifteen SDK/type-layout pins pass under IDO and GCC, with two effective bad-layout controls. Four wrong-arity/wrong-return ABI controls reject. Six runtime controls detect incorrect mode flags, actor stride, matrix page, loop bound, return cursor and lighting bits.
- The original **215-word `func_150195A0` caller** passes **1,004 cases / 4,016 actual plus 4,016 independent-callee-reference executions**. All 215 instructions are reached, and **7,776 target entries** exercise sites `0x150196F4`, `0x1501980C`, `0x15019848`. Each site consumes the returned cursor. Sixteen bounded services, nested frames, home writes, clobbers and mutable parent state are checked; four cursor/delay controls are effective.
- All 132 altered words reject in the body checker. Both padders expose 246 unguarded word mutations and reject 18 guarded word-preimage mutations. Binding checks expose 34 mutations and reject 12 guard-binding changes plus 18 injections. Four raw-metadata corruptions reject. Twenty independent GNU links / 80 guest rebases exercise HI16 carry and changed code segments. Six strict-image corruptions reject.

The native harness probe identified an address-canonicalization boundary error: the first actor buffer began exactly one past the output array and was mistaken for an output cursor. The qualified cursor domain is within 20 commands of the 512-command buffer, so the mapper now uses a half-open output range. The probe and diagnostic remain in the private evidence bank. Target C, optimization profiles, `force_align_arg_pointer` on the driver entry and UBSan trapping remain unchanged.

## Custody and continuation

The same sealed suite runs in isolated primary and sibling tools namespaces before installation, after installation and after commits. Native preflight checks all live inputs, 7,074 frozen copies, graph archive and 22 qualified fixtures before importing tools. Fresh shared `make tools-check` passes. The real dirty tools sibling remains unchanged; its isolated overlay supplies the second namespace.

Tools are committed first, then source, guards, aggregate README rows, the detailed note and concise indexes. The scoped graph refresh reconciles 48 current C definitions and two unchanged assembly references while retaining every prior node ID. The typed helper placeholder stays uncredited. Immutable original/qualified/committed banks, both graph archives, six committed-phase drift controls and the final custody audit verify the accepted checkpoint. This is a scoped AST refresh, not a full-corpus extraction.

Private evidence is under `conker/build/game-view-actor-display-pass-151135c4-n218-private/`, including `objects-screen.json`, `actual-Make-screen.json`, `image-screen.json`, guest/native/ABI/caller/boundary reports, phase receipts, `production-audit.json`, `final-checkpoint.json` and `continuation-audit.json`. Focused tools use the prefix `game_view_actor_display_pass_151135c4`.

No Claude call or push is involved. The sparse `64CBFDOGL` checkout has no applicable source/build tree; no host edit, build or launch occurs. Frozen Release, real dirty sibling, private inputs and parked/shared/handwritten/inherited-stack holds remain preserved. Continue ordinary Game matching with the wider 90% goal active.

Baseline consumer: `307cd7322b400f97f9bc77d90dac197a5c69bc93`.
Baseline tools: `bafeae67909b651191ac556ce30fdd772075ebb8`.
Selected source SHA-256: `4a137b668123526be7a2ebcb91faa0c2983e5046e9df768f85015bb8638a91bd`.
