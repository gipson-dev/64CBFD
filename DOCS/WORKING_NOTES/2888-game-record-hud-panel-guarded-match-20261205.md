# Selected-record HUD panel guarded match - func_151EC3E8

`func_151EC3E8` is recovered as complete semantic C and matches all **152 retail words/frame 48**. The actual production ELF recount is **4,862 / 5,525 (88.00%)** overall and **4,189 / 4,852 (86.34%)** in Game, with zero address drift and 663 remaining differences. **111 further accepted matches** reach the established 4,973-function threshold for 90%. Init remains 492/492 and Debugger 181/181. Conversion rows are unchanged. The wider matching goal remains active.

## Behavior and interfaces

The function occupies VA `0x151EC3E8..0x151EC648`, prepared ROM `0x219898..0x219AF8`, in `conker/src/game/generated_215960.c`. It is callback index three of `D_8008FFC0`, at pointer VA `0x8008FFCC` / ROM `0x234A8C`. The original 49-word dispatcher `func_151E8620` passes a `Gfx *` and consumes its returned cursor.

Mode byte `D_800C35EA == 1` clears `D_800900D4` and returns immediately. Otherwise the routine advances that byte by four times the full-word global step, preserving 32-bit wrap and the original signed upper clamp, then appends display list `D_80090028`. The selected record comes from the live pointer `D_8008FDD4`.

Record state byte `+0x3E == 1` returns the alternate renderer's cursor. Other nonzero states skip the remaining panel work. State zero selects the status renderer when signed style `+0x2C == 1` and signed special byte `D_8008FEF8` is nonzero. Otherwise it draws an image panel: truncate `(float_at_0 - 0.5f) * 512.0f`, take the signed magnitude with explicit unsigned negation for the INT_MIN bit case, clamp its upper end, cap it by the live ramp byte, and optionally apply the low-word fade product and arithmetic shift. The near-opaque product threshold remains 254.

The routine emits white environment color and the original other-mode words. It reloads the selected record's style for the resource-table lookup, writes the image descriptor's first word and calls the existing eight-word image interface at `(148,30)` with dimensions `(3,1)`, scale `1.0f` and flag zero. After either status or image rendering it reloads `D_8008FDD4`. If float `+8 >= 0.5f`, style is at least three and the selected menu status is not -1, it appends the menu icon through `func_151EEBE8`. The byte loaded at selection-slot offset twelve is passed through that service's **full-word s32 parameter**; its original body stores and later reloads the complete incoming A1 word.

The local record declaration qualifies float offsets zero/eight and signed-byte offsets `0x2C/0x3E`; its names `phase` and `progress` describe the rendering inputs without assigning an unverified gameplay meaning. Native fixtures use the existing 48-byte `struct162` menu object, valid resource indices zero through five and the three menu slots. Broader guest aliases and abstract instruction inputs do not extend portable C's valid object/bounds or float-to-integer conversion domain.

`func_151EC648` remains its original `GLOBAL_ASM` implementation. `func_151ED430`, `func_151EE184` and `func_151EEBE8` remain unrecovered services. The latter two receive pointer-return declarations with one and two input words; their bodies remain zero-return placeholders. Three expected-word/binding omissions remove only the unused argument homes introduced by those declarations. Both padded placeholder bodies and extents stay byte-identical and receive **zero additional matching credit**. All four rendering services are typed and opaque in this target's behavioral checks; their full rendering/gameplay behavior is not asserted.

## Source and normalization

Twelve complete source screens are retained. The selected ordinary **O2/g3/mips2/o32** body is **153 raw words/frame 48**, with eight identical same-index words. The selection preserves each public memory read. A shorter volatile-ramp screen introduced an extra public read and is not adopted.

The closed normalizer expands the compiler's cached ramp address into the original HI16/LO16 memory forms, maps the style and ramp temporary roles, and schedules the same derived instructions. It omits two redundant full-address ADDIU words and one vacated no-op delay word, inserts two pure HI16 materializations and derives every branch displacement from the original C edge. No public load/store or FP operation is omitted, commuted or reassociated. Every normalized word has an explicit source-atom or pure-address-materialization provenance.

**74 target guards**, with **two insertions and three omissions**, implement this transformation. All **32 relocation bindings** equal independently assembled retail instructions. Three separate unused-home guards preserve the newly typed placeholders. The complete source uses the existing five-stage Make path: assembly preprocessing, IDO, assembly postprocessing, padding and GNU assembly. The owner retains its existing single `GLOBAL_ASM` reference.

All **24 other raw functions**, including that assembly implementation, remain fixed. The other **23 C definitions** are text-identical. After the typed homes are omitted, **all 26 padded neighbors**, all allocatable pools and all ABI/register metadata are unchanged. Both complete padders equal independent original-assembly substitution, including assembled labels and metadata. [Note 2887](2887-game-timed-hud-panel-guarded-match-20261205.md)'s unchanged timed-HUD receipts are reused through source, profile, binding and raw/padded fingerprints; its old whole-owner packet is not called a fresh test.

## Qualification

- A symbolic instruction correspondence covers **410 terminal path/stack-phase combinations**, all 152 original and 153 raw words, word32 arithmetic and arbitrary identically ordered FP result/status functions. Public aliases and ABI-compliant public/home effects are arbitrary; the complete private 48-byte frame agrees at helper boundaries. Call words, result, preserved registers and status agree. Eight effective controls reject wrong mode, step, state field, constants, product shift, saturation and menu offset. This is not a portable-C claim for invalid float-to-integer casts or a raw hardware fault-PC/trap equivalence claim.
- Each public replay runs **864 guest cases / 2,592 original/raw/normalized executions** across all four rounding modes, integer wrap, both signed clamps, exact INT_MIN magnitude, renderer mutations and all mode/state branches. Sixteen guest-only cases alias the command buffer with record or global storage. Normalized streams compare every modeled physical register, memory byte, access and FP state. The raw 153-word body executes at independent same-JAL-segment VA `0x151FC3E8`, avoiding its unpadded extra word's collision with the real next function entry; retail and normalized code execute at the original VA.
- Native SDK32 runs **1,696 cases at each of O0/O2/O3/LTO: 6,784 executions per replay**. Real typed record, menu, descriptor, resource and `Gfx` objects support strict aliasing, trapping UBSan and LTO interface checks. Target, provider and caller use separate translation units and direct/volatile callback routes. The checks compare complete public arrays, records, descriptors, menu bytes, globals, arguments, result, FP rounding and sticky-flag observations. Eight native controls fail, including a stale selected-record pointer after rendering. Invalid float-to-integer casts and the guest-only aliases are outside the native fixtures.
- The complete original **49-word dispatcher** runs **1,728 cases / 5,184 executions** per replay. **48 words execute**; `0x151E86D8` is an unreachable duplicated return. Present/null callbacks, mode-zero skips, callback mutations of selector/page/capacity, both overflow outcomes and cleanup branches agree. The dispatcher preserves its original incoming pointer for overflow rejection and consumes the callback result correctly.
- Literal original/normalized checks cover **131 access cuts, 92 sparse boundaries, 24 additional alignment/private/global-alias pairs and 160 exceptional IEEE cases**. Every modeled register/memory/access/call/FP-status/PC prefix agrees. The masked SSE primitive is a concrete test backend, with 32 known-bit checks over four rounding modes; it is not R4300 hardware NaN, denormal, timing or trap emulation.
- Both complete padders reject stale target words/bindings. Six additional controls reject each of the three typed-home guards in both padders. **Sixteen actual GNU links** qualify all fourteen symbols across four HI/LO carry seams, preserving the resource table/ramp offset of 24 bytes.
- Two independent compiler invocations execute ten actual before/after Make stages. The independent baseline link reproduces the frozen ELF. Original-assembly substitution and the actual C Make object yield equal padded owners and equal complete linked images. All **712 production objects** are audited.
- The strict predictor reconstructs every ELF byte with **zero exclusions**: **488 changed bytes**, consisting of **467 target code bytes and 21 metadata bytes**. The only extent change is `12 -> 608`; a three-position symbol/string cycle (`D_800900BC`, `D_8009080C`, `D_8009E508`) comes exclusively from the independent reference link. All **5,948 other named functions**, **189,088 protected bytes** and **720 protected owners** stay fixed. Production rebuilds one owner through its five stages and produces exactly that predicted ELF; its actual recount supplies the accepted totals above.

The fourteen-file tools packet passes all six groups in embedded tools and an independent frozen namespace before installation and after installation. Closure checks committed blobs and reruns both namespaces. `make tools-check` passes. The first packaged replay exposed a missing FP-module import alias; its independently retained v1 packet and failed receipts are not accepted evidence. Fresh corrected replays supply the accepted receipts. Earlier guest fixtures exposed a record/private-stack overlap and the need for a disjoint raw-body execution VA; the accepted fixtures assert the region separation. No Claude call is used.

## Custody and reproduction

The ignored task is `conker/build/game-record-hud-panel-151ec3e8-n239-private`. Its pre-install audit rereads **7,396 live inputs, 7,324 frozen copies and 1,210 independently banked predecessor artifacts**. The independent tools namespace uses 372 identical real-sibling files, 3,993 frozen dependency fallbacks and fourteen new files. The real dirty sibling, all parked candidates and all old frozen banks remain untouched.

From the prepared consumer root in WSL, use a new child for every run:

```sh
CBFD_CONSUMER_ROOT="$PWD" \
CBFD_RECORD_HUD_OUT="$PWD/conker/build/game-record-hud-panel-151ec3e8-n239-private/replay-manual-new" \
python3 -B -m unittest tools.tests.test_game_record_hud_151ec3e8 -v
make tools-check
```

The packet requires its pinned local baseline and licensed private input; those inputs are not published. Existing output directories are rejected. New tools files use canonical LF, and closure compares their fingerprints with committed Git blobs. The full old **7,092,722-byte** local guard prefix is retained; the canonical Git prefix is independently checked.

Source SHA-256: `c5a2a4823223446b4c622eac4c1728779f85451062f65042efe2156a2cbbd994`.
Padded owner: `d8ee2b8cdce7ae42b56078c552816c0dc52b1060035460eb7d720e2188eeec2d`.
Guard ledger: `a7c6a997ac4c9b19c6e18ae2065503c99a8dee3de3214f7ef47eade086cdcdee`.
Production ELF: **`2dca046c43d07c4c83df958c7c3800b9e666922c0759cf03648026f850f6a857`**.

Graphify receives scoped owner/tools AST reconciliation with all old IDs and unaffected annotations retained. The two typed placeholders remain explicitly uncredited; the assembly reference remains classified as assembly. This is not a full-corpus extraction. The root README changes only its two aggregate matching rows. No remote push or host edits/builds/launches are included; frozen host Release remains protected. Continue the full 90% matching goal after banking the accepted checkpoint.
