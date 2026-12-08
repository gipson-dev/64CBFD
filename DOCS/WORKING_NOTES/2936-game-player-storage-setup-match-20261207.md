# Player storage setup match - 2026-12-07

`func_15005290` in `conker/src/game_32740.c` now matches its complete **141-word /564-byte slot**, VA0x15005290..0x150054C4, ROM0x32740..0x32974. Semantic C replaces the zero-return placeholder. Raw C has the original112-byte frame and141 words: **120 direct words and21 checked replacements**, with zero insertions, omissions or profile changes. Both other raw/padded functions and their pools stay unchanged.

Fresh production recount is **4,907 /5,527 (88.78%)**, Game **4,234 /4,854 (87.23%)**, Init492/492 and Debugger181/181. There is zero address drift and620 still-different functions. **68 more** reach the current4,975/5,527 threshold. Conversion rows/denominators remain unchanged; the90% goal and final inventory audits remain open.

## Recovered behavior and ABI

The complete426-word original `func_15007B3C` calls this routine at0x15007EE0/index233. A0 loads live D_800BE9F0; the delay slot loads A1 from parent SP+0x30. All45 computed-jump entries are resolved in the543-state CFG. The following `func_15016370` consumes no incoming formals. Root V0 and all other volatile GP/FP outputs are dead. The recovered API is `void func_15005290(s32 resourceKey, volatile s32 setupMode)`.

The resource call uses depth3/path12,full resourceKey,8. Literal components explicitly use SDK `s32` long32, matching the actual helper's variadic `va_arg(s32)` reads. The four-byte size output occupies the observed eight-byte-aligned private union home at SP+0x68; only its s32 member is accessed. No padding writes or extra result semantics are invented. Volatile setupMode retains the original incoming home at entrySP+4. Obsolete commented root code is removed.

Four initial allocation sizes use one captured unsigned count+1, modulo32, with strides0x9A0,0xB0,64,64. D_800DC2A0 is an eight-byte pair of direct pointer slots at+0/+4. Narrow local declarations describe the actual storage accesses; the broad variables header's guessed pointer view is neither reused nor edited. The existing SDK struct108 extent is0x9A0, with four valid per-player slots.

The loop executes at least once, captures its record address before allocation, reads live D_800BE620, forwards the signed low16 resource key and full mode, clears one flag byte, then compares its incremented unsigned index against live D_80082FA0. The final allocation rereads the live count after both finalizers and clears D_800894B0 first. The actual11-word allocator wrapper forwards its fourth input as the downstream allocator's fifth argument and supplies zero as fourth.

## Normalization and focused checks

The transfer proof covers every differing word:63..82 closes the pointer-register cycle and independent setup across arbitrary ABI-compatible allocator returns/public mutations;91 is commutative modulo32 addition;100..107 closes loop state, branch and public memory for valid slots0..3 and arbitrary live count words. Every remaining word is identical. Four binding maps give24 symbolic transfer pairs. Five effective controls include deliberate flag/count aliasing, making the nonalias requirement explicit. Frame, save slots, output home and mode home are physically identical.

| Gate | Evidence |
| --- | --- |
| Guest |224 cases /672 original, raw and normalized executions; all141 root and11 allocator-wrapper words visited. Every public byte, global guard, two complete record arenas, call argument and pre-call snapshot is checked against an independent reference. |
| SDK32 native |1,024 cases at each O0/O2/O3,3,072 executions; separate typed caller and actual existing allocator-wrapper C, strict aliasing, trapping UBSan and LTO type checks. Complete transcripts/arenas are checked by CRC32 and Adler32. |
| Native controls |Ten effective compiled negatives: nine transcript rejections and one cached-bound UBSan SIGILL. GDB identifies `ud2` inside the owned control function. An earlier u16 cast still narrows through the declared s16 formal and is correctly treated as an equivalent positive, never a negative. |
| Original caller |74 cases /222 executions, all426 parent words and all45 table entries exercised. Every child invocation is independently checked and all dead volatile GP/FP/HILO/RA outputs are poisoned. Live parent frame and saved registers remain intact. The following callee's24th slot word is zero alignment after its return delay; all23 instructions execute. |
| Objects |85 guard controls,20 real GNU isolated-root links, four binding sets and all11 data/five call symbols independently rebased, including signed HI/LO carries. The same-owner initializer is external only in isolated fixtures; the actual whole owner's neighbor definition remains fixed. |
| Access cuts |346 original/normalized complete-state pairs through the root and literal wrapper, maximum102 accesses. PC, delay state, registers, memory and call observations agree. Raw fault-prefix equivalence is not claimed. |
| Full image |Actual three-stage Make and independent prediction over1,454 frozen link inputs. Exactly437 code bytes and two symbol-size bytes change; zero growth, exclusions or symbol permutations. All5,947 other named functions and189,088 protected bytes/720 owners remain fixed. The complete parent object game_34F20 is unchanged. |

The resource loader, initializer, finalizers and downstream allocator use explicit bounded provider contracts. The literal11-word allocator wrapper executes; other original-parent leaves are opaque boundaries with getter/predicate models. Mutation and return-alias cases are extensions. The stated ordinary C/guest ABI and valid initialized backing domain do not imply hardware/gameplay acceptance, MMIO, asynchronous behavior or portable C fault semantics.

Both finalized public namespaces pass six fresh groups before installation and four afterward. Object/link/cut/image receipts are reused afterward only by exact final source, padded owner and ELF identity. The second namespace independently copies478 matching real-sibling files and uses4,564 immutable frozen fallbacks; the dirty real sibling stays untouched. The first packaged image gate referenced an old native receipt filename; corrected task seal v29 and both passing pre2 suites are authoritative. Private fixture revisions remain preserved. Zero Claude calls.

Production ELF SHA-256: `5e82ae422d114c9faeaaa6bbc802fb70624c9e68bb4ea6c4580629e356219148`. Final source SHA-256: `66a4c9788d585e1ec12b321983740b200c06232fccf7a0f7abc68e26acbb4e74`. Only inherited CRLF-header warnings remain; there is no new root warning or shared-header edit.

## Continuation

Next is the same owner's213-word `func_150054C4`, whose original four-argument interface and0x9A0-byte input extent are now grounded by this caller. Freeze this checkpoint before recovering that body; old commented C remains reference only. Keep private1502C408/15008BF0, cache1510D404, coupled decoder ABI, N269 rounding,27 absolute-stub classifications and the progress-span inventory open for final90% acceptance.

The sibling64CBFDOGL path has no source checkout; no host edit/build/launch is performed and Release remains frozen. Prior authorized cleanup reclaimed336,414,404 additional allocated bytes across135 old files, bringing recorded recovery to4,118,382,386 bytes (3.84GiB), with zero deletions. A later scan above64MiB found no eligible old files and reclaimed zero; free-space changes are not attributed to that scan.
