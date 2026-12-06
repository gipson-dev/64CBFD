# Visibility bitplane decoder: guarded C match - 2026-12-06

`func_150A6760` is restored as a semantic `void (s32 plane)` decoder and matches its complete 62-word retail body. Its 64-word slot retains both alignment words. The original interior loop export, `func_150A67D0`, remains at parent + 0x70 with zero extent; its orphan C stub is removed. That interior label has no separate conversion row or additional matching credit.

The actual production recount is **4,887 / 5,525 (88.45%) total**, Game **4,214 / 4,852 (86.85%)**, Init 492/492 and Debugger 181/181. Address drift remains zero and 638 functions differ. This adds **one C match**, leaving **86 more** to reach 4,973/5,525 and the 90% goal. Root README changes only its Total and Game aggregate rows.

## Recovered source and owner

Owner: `conker/src/game/generated_D3040.c`; preserved original: `conker/asm/D3040.s`. Executable VA 0x150A6760..0x150A6858, full slot through 0x150A6860; ROM 0xD3C10..0xD3D08, full slot through 0xD3D10. Both original and raw C are frameless integer leaves.

The source captures the compressed stream, current output head and tree, looks up a signed category index in `D_800DBE30`, and reads an unsigned byte offset plus signed initial bit count from four-byte cursor records. It retains the stream-null early return and the late output-null decision after cursor, byte and tree reads. A negative tree halfword selects one of two signed relative children using the current stream bit. Each nonnegative leaf supplies eight bits for one selected flag plane. Output nodes have signed halfword flags at +0 and signed primary/alternate links at +0xC/+4. Both links are read; a nonzero primary link wins.

The local remaining-bit counter uses unsigned 32-bit decrement. Shift counts explicitly retain the R4300 low five bits, including the plane used to set a flag. This preserves full-width arithmetic without adding undefined C shifts for the tested backing values. Native tests use real allocated backing objects; the complete production plane domain and computed callers are not inferred from those tests.

The interior-owner support was separately committed in [Note 2914](2914-visibility-decoder-internal-label-owner-support-20261206.md). The selected Make route now opts in only this object with `--internal-label func_150A67D0=func_150A6760+0x70`. Original assembly is unchanged, and handwritten provenance is not claimed.

## Instruction and memory correspondence

IDO emits 65 raw words. The complete relational checker covers all **62 original and 65 raw words**, with **75 partitions**, all eight bit-counter states, symbolic 32-bit remaining counts, complete CFG liveness and explicit closure of captured plane/mask/tree state. It separates prefix capture, tree traversal and output emission, compares ordered public halfword stores, and retains arbitrary public alias versions. Only demonstrably disjoint byte intervals commute. Saved GPRs, SP/RA, FP state, FCSR and HI/LO are preserved. Eight instruction-corruption controls, three public-memory controls and an indexed HI/LO address control are effective.

The guarded transformation retains two words directly and uses 60 replacement rows plus three omission rows: **63 checked rows** in total. The omissions identify raw indices 5, 22 and 37: the dead initial leaf seed and explicit shift-mask instructions whose complete phase correspondence is proved. No instruction is inserted. Every changed word and relocation is guarded against the complete selected raw body. The transformation also normalizes child selection, the eight-bit loop, GPR roles and scheduling. This is a guarded C match; raw compiler word identity is not claimed.

Both complete padders produce the exact whole owner obtained by substituting independently assembled original decoder instructions. All **15 real raw/padded neighbors**, six retained GLOBAL_ASM providers and allocatable pools stay fixed. The global interior function export retains its original offset and zero extent. Stale expected words and bindings are rejected in both padders. Thirty-two independent GNU links check all five globals, indexed map access, signed HI/LO carry seams and the interior J under symbol/code rebases.

The original 59-word caller, `func_1510FC34`, passes the plane through A0 at its JAL at 0x1510FCE8. Its complete continuation has 14 CFG states and consumes no caller-saved decoder return GPR. The later 42-word leaf, `func_150F33F8`, reads only A0 and RA. Six injected return-register consumers are rejected. The exact ROM census from Note 2914 is reused by unchanged fingerprints: one external literal JAL, one internal J and no exact-word pointers. Computed callers remain outside that census claim.

## Fresh validation and production result

- Six focused checks pass in each tools namespace before installation and again after installation: owner/induction, guest, SDK32 native, aliases, caller and GNU relocation links. The sibling implementation runs in an independent overlay containing 379 matching real-sibling files copied independently and 4,330 frozen dependency fallbacks. The real dirty sibling remains unchanged. Fresh shared wrapper checks pass in both namespaces; Note 2914's unchanged shared padder tests are reused by exact helper/fixture fingerprints.
- Each full replay runs **5,710 guest executions** and **8,172 SDK32 native executions**. Wide cases include signed cursor counts -32768, -1, 0, 1, 7, 8, 31, 32 and 32767; backing plane values 0, 1, 7, 11, 15, 31, 32 and 63; signed links, byte boundaries, null heads and null streams. All original executable words run. SDK32 profiles O0/O2/O3 use strict aliasing and UBSan; wrong masks, byte boundaries and a missing shift mask are effective controls. The shared native command traps on UB: the unmasked-shift control correctly produces SIGILL, without diagnostic text.
- Guest overlaps include tree leaves or bitstream bytes sharing output flags. Native checks cover the type-compatible `s16` tree/flag alias and reject a stale cached leaf. Native stream/output byte overlap is not claimed because host and big-endian guest halfword byte representations differ. These are finite execution tests, supported by the separate symbolic loop relation.
- A fresh selected five-stage Make recipe reproduces the complete padded owner. An independent baseline link reproduces the old ELF. Independently linking the selected owner and the original-object substitution yields the same full image. A zero-exclusion predictor reconstructs every ELF byte: **193 code bytes and 44 metadata bytes change**, with no ELF growth. The only extent changes are parent 12 -> 248 and orphan interior symbol 12 -> 0; six symbol/string positions permute. **5,947 other named functions** and all **189,088 protected bytes across 720 owners** remain fixed. Target, protected-data, string-table and section-header corruption controls are effective.
- The production Make plan and execution contain exactly one IDO compile through the unchanged O2/g3/mips2/o32 profile and all five owner stages. The production object and ELF equal their independently predicted artifacts. All **712 production objects** are audited. Exactly five recorded inputs change: the source, target opt-in Make metadata, appended guards, one object and the ELF. Progress/conversion rows and original assembly remain unchanged.

The old slot contains both a parent zero stub and an orphan interior zero stub. The initial image fixture assumed the remaining slot was all zero; the corrected fixture checks both 12-byte stubs explicitly. Neither production nor candidate C was changed to satisfy that fixture.

Source SHA-256: `6c25fde2970a63426cde3a02f6e096c83746decacf1080442360107319d326a4`.
Padded owner SHA-256: `99f9d18b2d9da29453a86ae143e6f457dae882897a5ded4fb2c44d2707f77e09`.
Guard ledger SHA-256: `5babc241b7bb6e2e6f0f868e41939baec0c7549bd0b775d397296f15d7d3ced8`.
Production ELF SHA-256: `d962f70f774cff1efe27622a8564b4d3b9dd49e949651d88e74db2cf38a70487`.

## Continuation boundary

Evidence packet: `conker/build/game-next-function-150a6760-n268-private/`. Fresh public entry: `tools.tests.test_game_visibility_bitplane_150a6760_match`, with a new owned replay directory selected through `CBFD_VISIBILITY_150A6760_OUT`. Authoritative receipts include `production-audit.json`, `image-qualification-v14.json`, `actual-Make-and-images-v11.json`, `objects-qualification-v9.json`, `closed-phase-proof-v6.json`, `proof-controls-v7.json` and the four pre/installed namespace suite receipts. Historical N126/N266/N267 writers and evidence banks are preserved. Current-turn Claude calls: zero.

Next read-only lead: **`func_150A70C0`**, 66 words in `generated_D4450.c`, 32-byte frame, no calls. It remains a zero-return placeholder, uncompiled and uncredited. Freeze a fresh N269 child before recovery; preserve parked candidates and every earlier bank.

Tools are committed before the consumer pin/source/docs. Graph reconciliation preserves all prior IDs and neighbor qualifications and is scoped to the changed owner/task ASTs; it is not a full-corpus re-extraction. The host sibling has no corresponding source checkout in this workspace and receives no edit/build/launch; Release remains frozen. No remote push is performed. The 90% goal stays active.
