# Game record-mode registry guarded match - 2026-12-06

`func_1511F990` now replaces its zero-return placeholder with its complete semantic C body in `conker/src/game/generated_14CE30.c`. The production ELF matches all 162 original body words, remains frameless, and preserves the two alignment words in its 164-word slot. `func_1511F980`, the other owner function, remains unchanged.

## Accepted measurements

| Section | Byte-exact converted functions | Address drift | Still different |
| --- | ---: | ---: | ---: |
| Total | 4,886 / 5,525 (88.43%) | 0 | 639 |
| Init | 492 / 492 (100.00%) | 0 | 0 |
| Game | 4,213 / 4,852 (86.83%) | 0 | 639 |
| Debugger | 181 / 181 (100.00%) | 0 | 0 |

The 90% exact-match goal remains active: 4,973 / 5,525 is required, leaving 87 additional matches. Converted-function totals do not change in this placeholder replacement. This is a guarded C match: 74 words emit directly at their original positions and 88 expected-word/binding guards restore the proved register allocation, instruction schedule, address setup, byte masks and lookup-loop strength reduction. No target words are inserted or omitted. Raw C is not independently byte-exact.

## Recovered behavior and source interface

The signature is `void func_1511F990(u8 *record, s32 action)`. The routine registers a record once in the four-entry `D_800DBFC8` table and updates `D_800DBFC0`. Its signed category comes from bits 16..23 of the packed word at record + 0x3C; the low ten bits supply a signed height. Record + 0x73 contains the two-bit mode and shared bit 0x04. Scene matching uses the byte at `D_800CC5EC + 0x11B`.

Fresh records follow the action-specific scene/mode transitions and optional height store. Existing records in modes one or two propagate their mode to eligible peers of the same category, retaining both endpoint exclusions. A full registry returns before the final record-flag stores. Negative categories still register but skip scene propagation. Comments explain why the initial count remains usable on the read-only existing-record path and why peer-pointer/count reloads must remain after writes.

## Qualification

- The complete original ROM span is 0x14CE40..0x14D0C8, corresponding to VA 0x1511F990..0x1511FC18. The independent original assembly object reproduces every original word and all twelve bindings.
- The final natural source emits 162 words with no frame. Reusing the flags scratch removed the S0 spill; retaining the read-only lookup count removed redundant setup. The selected source has fourteen raw binding sites, normalized to the twelve original sites.
- The loop-cut proof closes 216 symbolic partitions and covers every original and raw instruction. It checks monotone lookup induction, generic peer-loop induction, every live boundary register, initialized caller argument homes, saved registers, ordered public stores, all FPRs, HI/LO and symbolic FP environments. Possible aliases among records, table entries and globals remain in versioned public-memory reads. The lookup inequality/not-equal rewrite is qualified only under its monotone positive-count invariant.
- Eleven effective proof controls reject incorrect capacity, height/category-related access, argument home, shared flag, lookup increment, peer-pointer/count reloads, final mode and bindings. Four stale word/binding controls fail closed across both padders.
- Guest validation passes 2,873 cases / 5,746 original/raw executions, including all 1,024 signed ten-bit heights, all 256 flags, action boundaries, duplicate pointers, capacity and negative-category paths, rounding modes and 24 sampled overlapping-global cases. Every one of the 162 original words executes.
- SDK32 native validation passes 2,849 defined-object cases / 22,792 direct and volatile-call executions across O0/O2/O3/LTO. Strict aliasing, UBSan and LTO interface checks pass. Each profile produces the same 6,678,056-byte complete transcript. Six normally returning incorrect source controls produce different transcripts. The 24 stronger guest overlap cases are outside the native valid-object claim.
- Complete original continuations are qualified for `func_151189AC` (350 words), `func_15118F24` (290), and `func_1511B07C` (296), including its eight-entry original switch table. None consumes any caller-saved target return GPR, under the explicit o32 call contracts. The sound-stop nested helper is qualified rather than assuming four live incoming argument GPRs.
- Both whole-owner padders equal an independent original-object substitution, with one fixed neighbor and unchanged allocatable pools. Raw register metadata is instruction/profile qualified, including IDO's conservative odd destination reservations for CVT.S.W; padded metadata stays zero. Thirty-two independent GNU links cover all counter/table/scene-pointer bindings and signed carry seams.
- Literal normalized-retail fault checks pass 35 access-cut pairs, 44 missing-byte pairs and six invalid record/stack pairs. Raw access-order, arbitrary fault-state and volatile-return-register identity are not claimed. Guest/native checks do not establish console gameplay or hardware FP exception behavior.
- Actual three-stage baseline/selected recipes and three independent whole-image links pass. The production build compiles one owner. All 712 production objects are audited. Independent zero-exclusion ELF prediction changes 459 code bytes and two symbol-size bytes, with no growth or string permutation. All 5,948 other named functions and 189,088 protected bytes across 720 owners remain fixed. The previous guard manifest remains an exact prefix.
- All six public checks pass freshly in both tools namespaces before and after installation. The real dirty `64CBFD Tools` sibling is preserved; its independent overlay uses matching real files or frozen dependencies. Shared project tool checks pass. Replays require the recorded local frozen baseline and retail input.

Production ELF SHA-256: `527c3a21896ba444a5ba5a41b2fae383d29f6292e2949991ce7781caea720136`.

The replay entry is `python3 -B -m unittest tools.tests.test_game_record_mode_registry_1511f990 -v`, using a fresh owned output directory through `CBFD_RECORD_MODE_1511F990_OUT` in the prepared consumer checkout. The experiment manifest pins dependencies and accepts only the recorded before/after production artifacts.

## Review, storage and repository boundary

One tools-disabled Claude advisory was used. Its count-pointer proposal worsened the measured source and was rejected; the adjacent-count-read suggestion informed a smaller natural source experiment. Codex independently checked every accepted claim. Word count or relocation count alone was not treated as equivalence evidence.

Old closed builds were losslessly NTFS-compressed: 2,137 files reclaimed 2,324,038,189 allocated bytes (2.16 GiB), with pinned hashes unchanged. No build evidence was deleted. The N265 committed bank, N264 held material-helper bank (471 pairs), and N266 original v20 screening bank (143 pairs) remain intact.

Tools are committed before the consumer pin. The root README receives only the two aggregate matching rows. Graphify receives a scoped owner/task AST reconciliation preserving all prior IDs and the reset neighbor's qualification, followed by endpoint-health checks after the actual commit hooks finish. This is not a full-corpus extraction claim.

The host sibling has no applicable implementation change in this retail reconstruction. No host build, launch or edit was performed; Release remains frozen. No remote push is authorized or performed.

## Next work

The read-only next lead is `func_150A6760` in `generated_D3040.c`: 62 body words / 64-word slot, frameless leaf, original ROM 0xD3C10..0xD3D08. Its source remains a zero placeholder and has no added credit. The next private directory is `conker/build/game-next-function-150a6760-n267-private`; freeze the completed N266 checkpoint before compilation. Keep the N264 material-helper failure-path stack-lifetime boundary parked and uncredited.
