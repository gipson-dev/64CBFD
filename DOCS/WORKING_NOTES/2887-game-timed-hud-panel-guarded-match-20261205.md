# Timed HUD panel guarded byte match - func_151EC1F0

`func_151EC1F0` now replaces its zero-return placeholder with complete semantic C. Its **126-word retail body and 40-byte frame match**. The actual production recount is **4,861 / 5,525 (87.98%)** overall and **4,188 / 4,852 (86.31%)** in Game, with zero address drift and 664 remaining differences. **112 further accepted matches** reach the established 4,973-function threshold for 90%. Init remains 492/492 and Debugger 181/181. Conversion rows are unchanged; the wider matching goal remains active.

## Recovered behavior and interface

The function occupies VA `0x151EC1F0..0x151EC3E8`, prepared ROM `0x2196A0..0x219898`, in `conker/src/game/generated_215960.c`. It is callback index two of `D_8008FFF4`, at pointer VA `0x8008FFFC` / ROM `0x234ABC`. The complete original caller `func_151E84B0` supplies a `Gfx *` and consumes the returned cursor.

Scene `0x21` returns the incoming cursor immediately. Otherwise the function appends display list `D_80090028`, computes the timer-dependent first opacity, conditionally draws `D_800917F8`, and draws the two lower panels from `D_80091804` and `D_80091810`. These calls use the recovered eight-word image-draw interface, exact coordinates/dimensions and floating argument `1.0f`. Each returned cursor becomes the next output pointer. The green panel reads the live `D_800E0B97` byte after the preceding draw call.

The first ramp changes at signed timer 301 and uses reverse origin 428. After `func_15096934` returns, the function reloads signed `D_800E0A74`, computes the second ramp from origin 490, and stores its inverse into `D_800E0B96`. Explicit unsigned intermediate arithmetic preserves retail's full 32-bit wrap before signed comparisons, including out-of-range timer fixtures. The returned pointer is the finalizer result, preserved across that last global update.

`func_151ED430` remains the existing typed zero-return image-draw placeholder. Its four older unused argument-home omissions are unchanged; it receives no new recovery or matching credit. The original 12-word `func_15096934` is already installed byte-exact and executes in the connected checks. Image rendering, overlay, color and text services stay typed and bounded where their originals are not executed. These checks do not claim complete live drawing or gameplay acceptance.

## Compiler and guarded transformation

The ordinary complete owner uses its existing **O2/g3/mips2/o32** profile and its existing `GLOBAL_ASM` reference to `func_151EC648`. All five real Make stages are executed: assembly preprocessing, IDO compilation, assembly postprocessing, padding and GNU assembly. Before/after qualification uses ten stages and two compiler invocations; production rebuilds this single owner through the same five stages.

The selected C emits **125 raw words/frame 40**, with 20 same-index words. Four retained source shapes were screened; the selected complete body needs the narrowest temporary rewrite. The normalizer maps the alpha temporaries, moves the pure times-eight shift into the else arm by one insertion, and recomputes branch displacements from mapped C edges. The final subtraction and byte store use the retail output temporary. Every other word and all **22 relocation bindings** are carried directly from the compiler. **Ten expected-word/binding guards**, with **one insertion and no omissions**, implement this closed transformation. The normalized 126 words and bindings equal independently assembled retail instructions.

All **26 neighboring raw and padded functions**, including the unchanged assembly reference, remain fixed. The other 25 C definitions are text-identical, and all allocatable raw pools, ABI flags and register metadata agree. Both complete padders equal independent original-assembly substitution, including assembled metadata and labels. The older [two-layer fade renderer evidence, Note 2362](2362-game-two-layer-fade-graphics-match-20261113.md), is reused only for its unchanged source/profile/interface fingerprints; its historical whole-owner packet is not represented as a fresh test.

## Qualification evidence

- The symbolic proof covers **38 terminal path/stack-phase combinations**, all 126 original and 125 raw words, full word32 arithmetic, arbitrary public aliases and arbitrary ABI-compliant public/home effects. It compares the complete private 40-byte frame at every helper boundary, logical call arguments, result, saved registers and status. Eight effective controls reject incorrect scene, boundaries, shifts, origins, color, width and an early counter read. There is no floating arithmetic or commutative-FP assumption. Raw scratch-register, return-PC and raw-fault identity are outside this source-level contract.
- Each public replay runs **674 guest cases / 2,022 original/raw/normalized executions**. Timer wrap, both ramp boundaries, zero optional draws, scene skip, helper mutations and overlapping valid output buffers are covered. Twenty-one guest-only cases alias the returned command cursor with the counter storage. Original and normalized streams compare all physical registers, memory and accesses.
- Native SDK32 uses real owned `Gfx` arrays, separate target/provider/caller translation units, direct and volatile callback routes, strict aliasing, LTO type checking and trapping UBSan. **1,306 cases at each of O0/O2/O3/LTO provide 5,224 executions per namespace**. All 3,072 public buffer bytes, globals, calls and the result agree; eight negative controls fail. The native fixture uses valid owned objects, while the broader global-buffer aliases stay in guest qualification.
- The **complete original 92-word caller** runs **1,348 cases / 4,044 executions**, covering present/null callbacks, both timer ramps and aliases. Ninety caller words execute; `0x151E8578` and `0x151E85B8` are unreachable duplicated setup instructions. All **12 original finalizer words** execute. Pointer argument/result and the caller's cached result survive text helpers that clobber volatile registers. Public state/calls and preserved registers agree; original/normalized physical states and accesses agree.
- Literal checks cover **112 access cuts, 67 sparse boundaries and 20 additional alignment/private/global-alias pairs**. Every modeled memory/register/access/call/PC prefix agrees for original and normalized code. Portable raw C fault semantics and R4300 hardware exception/timing acceptance are not asserted.
- Both full padders reject four stale-word/binding controls. **Sixteen actual GNU links** test original/raw/generic/generated routes across four HI/LO carry seams for all eleven referenced symbols, retaining adjacency of the two fade bytes.
- Independent baseline relinking reproduces the frozen production ELF. The actual five-stage C owner and the original-assembly substitution produce equal complete padded objects and equal full links. All **712 production objects** are audited.
- The strict predictor reconstructs **every ELF byte with zero exclusions**: **403 changed bytes**, comprising **401 target code bytes and two extent bytes**. There are no symbol/string permutations. Only the target extent changes, `12 -> 504`. All **5,948 other named functions**, all **189,088 protected bytes** and all **720 protected owners** remain fixed. The installed production ELF equals the prediction and its actual recount supplies the accepted numbers above.

The eleven-file tools packet passes all five test groups in the embedded checkout and an independent frozen tools namespace before installation and after installation. Closure checks the committed bytes and reruns both namespaces. `make tools-check` passes. The real dirty sibling checkout remains unchanged. No Claude call is used for this target.

## Reproduction and custody

The ignored task is `conker/build/game-timed-hud-panel-151ec1f0-n238-private`. Its pre-install audit verifies **7,384 current inputs, 7,312 frozen copies and 1,754 independently banked predecessor artifacts**. The independent tools namespace uses 372 identical real-sibling files and 3,982 frozen dependency fallbacks, plus the eleven new task files. It never overwrites the real dirty checkout.

From the prepared consumer root in WSL, choose a fresh child for every run:

```sh
CBFD_CONSUMER_ROOT="$PWD" \
CBFD_TIMED_HUD_OUT="$PWD/conker/build/game-timed-hud-panel-151ec1f0-n238-private/replay-manual-new" \
python3 -B -m unittest tools.tests.test_game_timed_hud_151ec1f0 -v
make tools-check
```

The packet requires the pinned local frozen baseline and licensed ROM; those private inputs are not published with the tools. Existing output directories are rejected. New tools files use canonical LF bytes, and closure compares their hashes with actual committed Git blobs. The entire old 7,091,187-byte local guard prefix is retained, and the canonical committed guard prefix is independently checked.

Installed source SHA-256: `ecb945fafd9671947ae860ed9c77be5117ec3e417835929a092951943d124edb`.
Padded owner: `1f61b449d869d8001ef4f1837dbe0e61854922ece52a411077d5f050851cbc0d`.
Guard ledger: `a3648f817d02e2a1e03d876b655626fc35838a85377b58fcc27587ff6666946a`.
Production ELF: **`484b4cd3fde1eb3483b87220d6e8ba9788bcc74fea9018e0a4d46a60145628f9`**.

Graphify receives scoped AST reconciliation for this owner and the tools packet, with every old ID and existing neighbor qualification retained. This is not full-corpus extraction. The root README changes only its two aggregate matching rows; function details remain here. No remote push or host edit/build/launch is included. Frozen Release, private parked candidates and prior evidence banks remain protected. Continue the wider 90% goal after banking this accepted checkpoint.
