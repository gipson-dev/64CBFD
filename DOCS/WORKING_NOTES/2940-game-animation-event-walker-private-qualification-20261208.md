# Animation-event walker private qualification - 2026-12-08

> Superseded by [Note 2941](2941-game-animation-event-walker-match-20261208.md): the candidate is now adopted. The timeline owner `generated_A9260.c` is also a semantic C caller; its qualification supersedes the original interface receipt's single-caller wording. The private checkpoint below records the earlier boundary.

`func_1506AD30` has a complete private semantic C candidate with the retail
**145-word / 580-byte** length and **80-byte frame**. **83 words emit directly**;
62 expected-word replacements form a private normalization trial. There are
no insertions or omissions. The trial's complete padded owner equals an
independent original-code substitution, preserving all **327 other functions**,
all pools and **425 existing owner guards**.

This is an uncredited checkpoint. No production C, header, guard, tools pin or
ELF has changed. Accepted total remains **4,910 / 5,527 (88.84%)**, Game
**4,237 / 4,854 (87.29%)**, Init **492 / 492**, Debugger **181 / 181**,
with zero drift and **65 more matches** to the current 90% threshold of 4,975.
The wider goal stays active. The root README's aggregate rows remain unchanged.

## Recovered behavior and interfaces

The original slot is VA `1506AD30..1506AF74`, ROM `981E0..98424`, in
`conker/src/game_981E0.c`. It walks twelve-byte animation commands from actor
offset `0x1C4`, using the byte cursor at `0x138`, a floating frame limit and
optional command filtering. It copies a raw word payload to `D_800D1580` and
the same floating representation to `D_800D1874`, then dispatches a command
through `D_800863FC`. A changed sequence at linked state offset `0x28` replaces
the limit from state offset `0x08`; otherwise the cursor increments with byte
wrap. The live result comes from `D_800D1878`. Actor type 4 returns zero before
the ordinary global resets. The original 900-frame barrier can keep looping;
the candidate introduces no artificial break or bounds check.

The private record uses an actual union for raw/floating payload views.
Two private SDK anonymous unions preserve the existing `padB4` and
`struct197.pad1C` fields, adding `actor.animationFrame` at `0xB4` and
`state.animation.sequence` at `0x28`. Actor and state sizes remain 812 and 64
bytes. These shared-header changes have not been installed; their dependency
audit is still required.

The provisional `f32(struct127 *, f32, s32)` declaration is superseded by the
private recovered **`f32(struct127 *, f32, u8)`** interface after three separate
checks: reaching definitions prove the third argument is zero or one at every
original direct caller; the candidate and original first 19 words agree,
including both the complete GP6 home and the internal byte mask; and guest
and separately typed native callers exercise the narrowed value. A mask alone
was not used to choose the formal type. All 256 low bytes with high incoming
GP6 words agree in guest execution. The native C caller explicitly converts
to `u8`.

There are four original JAL sites: one in the 479-word `func_1505B9C4`, two in
the 287-word `func_1507BDB0`, and one in the 184-word `func_15085430`. The first
`1507BDB0` site consumes the FP0 result. The existing semantic C placement
caller is privately recompiled with the recovered declaration; all eight raw
functions and pools are identical and its complete padded object remains
byte-identical. These checks establish interfaces and source compatibility;
complete original caller execution with this child is still pending.

The first callback region has 165 inspected slots, six null entries, and 156
distinct code entries, including the unused index-zero no-op. Index 165 is a
non-code word, and the next pointer region starts at index 166. The byte index
does not establish that all 256 slots are one registered callback population.
The source retains the original unbounded indexing behavior.

Original-code input analysis covers 587 parsed routines, 16 switch tables and
nine conservative opaque frontiers. Four explicit O32 provider boundaries
(`15073118`, `1505D024`, `1506AC8C`, `1506C460`) and the already typed nested
`15071D38` callback cut establish zero formal arguments for all 156 first-region
entries. Injected GP5/FP12 and odd-FP13 demands cause the expected entries to
fail that conclusion. These are explicit normal-O32 contracts; they are not
claims about hidden custom helper conventions, hardware or gameplay execution.

## Fresh private evidence

| Gate | Result and limits |
| --- | --- |
| Actual owner baseline | The normal Make preprocess/IDO/postprocess/pad/assemble path reproduces the frozen padded owner byte for byte across all 328 functions and all pools. |
| Complete guest/reference | 926 cases, 2,778 original/raw/trial-normalized executions. All 256 mode and cursor bytes, all 156 provider targets, and all 144 CFG-reachable original words execute. Public bytes, pre-callback snapshots, exact float result bits and saved GP/FP agree. Original word 111 is unreachable and remains present. Providers are adversarial void contracts, not recovered gameplay implementations. |
| Native SDK32 | The same 926 cases at O0/O2/O3, 2,778 executions, with separate typed caller, LTO type checks, strict aliasing and trapping UBSan. CRC32 and Adler32 cover complete callback/public transcripts; all final public bytes are also directly compared. Callback pointer and endian canonicalization are explicit and checked. Five compiled wrong implementations produce owned exit-42 mismatch reports. |
| Return-bit ABI control | The initial x87 native probe fails at case 256: signaling NaN `7FA54321` returns as `7FE54321`. That one changed return bit exactly explains both transcript hashes. Using `-msseregparm` on both native caller and callee preserves the bits. The guest O32 ABI and production compiler profile are unchanged. |
| Guard controls | 249 effective controls through the actual owner padder: expected word, relocation, removed row and source-word mutations for all 62 trial rows, plus a duplicate row. The owner-scoped positive table gives the identical object. Controls validate guard behavior; they do not replace the remaining universal transformation proof. |
| Real relocations | 16 GNU links across four layouts and eight data symbols, including signed HI/LO carries. Original, normalized and independently substituted streams agree; the raw stream is separately predicted and remains different. |
| Access boundaries | 203 complete original/normalized access-cut pairs across three cases agree in full machine state, including private memory and dispatched words. The maximum is 90 accesses. Raw fault-prefix equivalence is not claimed. |
| Nonreturning prefixes | Fifteen original/raw/normalized executions cover five 900-or-higher barrier and infinity combinations, stopping at the fourth observed loop entry. Public state and the frame value agree without a callback or return. Arbitrary termination or hardware behavior is not claimed. |

The first guest harness omitted `dict.update` from its byte-cache overrides
and failed immediately. The corrected harness overrides both write paths and
checks the cache against the underlying dictionary on every case. Other
retained failures include the unsupported `__builtin_memcpy` probe, source
header/type fixture errors, the raw-versus-padded baseline comparison, and
bank-path setup probes. They are not production defects or successful checks.
All successful and failed sources, commands and available diagnostics remain
in the ignored task directory.

## Bank, preservation and continuation

The current private task is
`conker/build/game-next-function-1506ad30-n298-private`. Its immutable
`private-artifact-bank-v45` contains **1,561 independent artifact pairs**
(129,869,273 logical bytes), plus independently copied manifest and seal.
Manifest SHA-256:
`c98ba8b648b6446b7068ea5e27448d8f5935cc976895320688f572726e31d09b`.
The initial 20-pair N298 bank and the sealed N297/N296/N295 banks remain intact.
The real tools sibling's HEAD, dirty status and 358 dependency/extra-state
fingerprints are unchanged. No Claude call or remote push occurs.

The earlier old-build compaction recovered **821,549,752 allocated bytes**
from 384 unique closed generated outputs, with zero deletion and logical bytes
still matching independent banks. This is the prior cleanup, not new matching
credit. Explicit compaction of the new bank copies additionally reduces the
stored-byte measure by 35,772,860 bytes; every source/copy hash and manifest seal
remains unchanged. The initial directory-only compaction probe processed zero
files and is superseded by the explicit-file receipt. No source input is removed.

Code baselines remain consumer
`5469f19d144017b9287239993c2488f227b972e9` and tools
`eafd6497a093f3a0b46aa85432a9d447162b2ae4`. The production ELF remains
`7558566a31b9a3b77c782690514038e3bbd5e0d93489039a2c299ef56989be80`.
The public graph remains byte-identical at 97,678 nodes / 304,326 links; no
private candidate is represented as an adopted public definition. Refresh
with old-ID and neighbor retention after public code adoption. The sibling
host has no usable source checkout; no host build or launch occurs and Release
stays frozen.

Continue from `CONTINUE_V45.md` and the passed receipts, preserving every
versioned output. The remaining gates are:

1. Close the symbolic per-iteration/register/all-alias proof for the 62 trial
   transformations and explicit provider boundaries.
2. Execute all three complete original callers with both real child streams,
   their live FP0 continuation, private frames and qualified provider effects.
   Cache immutable caller words before coverage loops.
3. Audit every affected shared-header dependency and GLOBAL_ASM object. An
   unexpected changed object requires a section-level audit, not an exclusion.
4. Package replayable tools and check both namespaces through an owned overlay;
   preserve the dirty real sibling. Run actual Make/link and the independent
   strict whole-image prediction, including all protected data, other functions,
   addresses, guard history and progress rows.
5. Only then install the qualified source/header/prototype/guard changes,
   recount the production ELF, update status, refresh the graph, and commit
   tools before the consumer. Current matching credit is zero.

Parked `1502C408`/`15008BF0`, baseline-only `1510D404`, the coupled decoder ABI,
N269 rounding, 27 absolute-stub classifications and the progress-span final
audit remain open. The wider 90% objective is active.
