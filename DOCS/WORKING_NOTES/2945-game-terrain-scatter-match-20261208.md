# Terrain-scatter C match - 2026-12-08

`func_150E42F8` is recovered as `void func_150E42F8(s32 attempts)`.
Its entire **135-word / 540-byte** slot, VA `150E42F8..150E4514`, ROM
`1117A8..1119C4`, is byte-exact. Semantic C naturally produces **135 words**
and the original **128-byte frame**, with **128 direct words** and seven
checked scheduling/register-role rows. No inserted, omitted or frame-fix words.

The production recount is **4,915 / 5,527 (88.93%)**, Game
**4,242 / 4,854 (87.39%)**, Init **492 / 492**, Debugger **181 / 181**.
There is **zero address drift**, **612** remain different, and **60 more**
are needed for the present 90% threshold of **4,975**. Conversion rows and
denominator are unchanged. The wider goal and final symbol/span audit remain open.

## Recovered behavior and interface

The routine captures signed 16-bit X/Z center coordinates from `D_800D99F0`
and initializes one four-byte triangle-address output before its positive
attempt-count gate. On positive counts it captures the `D_800A1060` no-height
sentinel once, then tries successive points around that center:

1. Obtain two signed RNG words from retained handwritten `func_150ADA20`.
   Signed remainders modulo 500 become X/Z offsets; negative RNG values
   retain truncation toward zero.
2. Query `func_1510F8D8(x,10000,z,&triangleAddress)`. The result is a signed
   integer height. The triangle-address word persists across iterations;
   the helper may leave it unchanged. Convert height to float for the
   original comparison with the captured no-height sentinel.
3. For a valid height and nonzero triangle word, subtract the current
   `D_800DBE3C` address in unsigned 32-bit arithmetic, interpret that word
   as signed, and divide by 12. This avoids undefined C pointer subtraction
   and preserves negative byte differences -1 through -11 mapping to index 0.
   Require index >= 0 and less than the current signed `D_800DBE4C` count.
4. Classify the current `D_800DBE5C[index]` word through `func_1510F8CC`.
   Its unchanged three-word original returns the low five bits. A nonzero
   kind submits X/height/Z as three floats, flag zero, the full kind word,
   a freshly reread triangle address and **full-word alpha 255** to
   `func_150E4550`. The original emitter reads alpha as a word, not a byte.

The original provider windows contain 18/215/3/246 words. RNG returns a
sign-extended 32-bit word from its MIPS III routine. The query has four
integer-word arguments and writes a four-byte address through the last.
The emitter uses O32 F12/F14 for its first two floats, GP6 for the third,
GP7 for flags and three stack words. Its result is ignored. The sole direct
caller is the complete 15-word `func_150E4514`; it refreshes the center through
`func_150E41C0` and passes its signed input divided by 30. Root GP2 is dead
at the caller's original continuation. No aligned root-pointer literals or
unclassified Game/Init direct calls were found.

## Owner/build boundary

The main owner `conker/src/game/generated_111670.c` contains eight unchanged
definitions and the corrected root declaration. The full semantic root is
in `conker/src/game/translation_units/111670_ground_scatter.c`. This follows
the existing split-owner approach: its typed float emitter call is isolated
from the unrecovered emitter's old placeholder. Changing that placeholder's
prototype in place would emit additional argument-home stores. Those
diagnostic variants are rejected and earn no credit.

Both units use the unchanged retail IDO 5.3 **O2/g3/mips2/o32** profile.
The actual four-stage recipe has two compiler invocations, the existing
`pad_c_object.py` layout/explicit-function selection and GNU assembly.
No shared padder, SDK header or compiler is changed. The entire combined
padded object equals an independently assembled original-target substitution
into the old complete owner. All **eight other functions**, pools and **50
prior owner guard rows** stay fixed.

Three rows restore independent address setup before the sentinel load.
Four rows close the compiler's height/Z allocation swap in saved GP17/18.
The role definitions dominate their uses; the physical save/restore homes
and all provider arguments are preserved. The complete-stream relation
covers all 135 words in five symbol layouts and rejects 135 single-word
mutations. Raw C is not claimed to have the original precise fault prefix.

The earlier next-target screen's frame 132 was a diagnostic-script error:
a blanket numeric replacement changed the literal 65536. The original
prologue/epilogue and all current receipts establish frame **128**. An early
caller fixture also used an unsupported oracle phase; the corrected fixture
uses supported root alignments and starts the parent 24 bytes above it.
Neither failed diagnostic is accepted evidence.

## Qualification

| Gate | Result |
| --- | --- |
| Guest/reference | **216 cases / 648 executions**, all **123 reachable words** in original/raw/normalized streams, 2,189 reference provider calls. Complete public RAM, typed argument words and snapshots agree. Signed RNG/center/address/count edges, float rounding/sentinels, retained output, an output-word table alias and mutable helper effects are covered. INT32_MAX attempts are checked as a bounded 14-call prefix. |
| Reachability | The twelve unvisited words are constant-divisor trap paths at indices 39/43/44/45, 55/59/60/61 and 83/87/88/89. The saved divisors are 500/500/12, so zero and minus-one trap branches cannot reach them. All words remain in the emitted retail slot. |
| Access cuts | **54** original/normalized pairs compare complete machine state at selected memory-access boundaries. This does not claim portable-C trap, concurrency or FP-exception equivalence. |
| SDK32 native | **207 cases per O0/O2/O3 / 621 executions**, actual SDK widths, separately typed caller/root, fixed-address typed storage, LTO, strict aliasing and trapping UBSan. Every public byte, argument and call snapshot agrees. Six compiled controls reject unsigned RNG, radius, stride, sentinel reload, query height and alpha defects. Escaped-output table alias and INT32_MAX prefix are guest-only. |
| Original parent | **22 cases / 66 executions**, all **15 parent words**, signed division boundaries and 22 root entries. The unchanged capture helper still matches all **78 words**. Its trigonometric behavior is reused by fingerprint; its caller contract is explicit. Saved GP/FP and live parent frame pass; two wrong-parent controls fail. |
| Guards/rebases | All **seven** rows pass positive scoped-ledger checks; **36** controls reject expectation, relocation, removal, replacement, mutated-source and duplicate defects. **16 GNU links**, four layouts and nine relocated symbols cover signed HI/LO carries. |
| Full image | **1,454 link inputs / 1,455 recorded objects**, including unlinked `21D1B0`, are audited. All 1,454 other objects and **5,947 other named functions** remain fixed. The independent original link, actual candidate and complete prediction agree with **zero exclusions** and zero ELF growth. The only 438 changed ELF bytes are 389 target-code bytes and 49 explained symbol/string-table bytes, including two exact symbol permutations. All 189,088 protected Game-data bytes and conversion CSV rows remain fixed. |

Production repeats the actual Make recipe and independent prediction and
recounts the actual ELF. SHA-256:
`3a34df2e88624a02b57e60f878c51b809b1c50da7a010d821eb3312ced0e43fa`.
Eight focused tests run freshly before and after installation in both the
embedded tools namespace and an owned overlay of the dirty sibling.
Shared tool smoke checks pass in both; unchanged broad helper/fixture suites
are explicitly reused through fresh fingerprints. The real sibling is
preserved. Provider contracts do not establish transitive gameplay or hardware
acceptance, and unconverted query/emitter bodies receive no credit.

## Old-build cleanup and evidence custody

The user's old-build cleanup removes only terminal generated compiler,
native-vector and comparison products that have independently rehashed
recovery copies. Plans check resolved paths inside each named old build root;
sources, active build inputs, frozen baselines, canonical selected inputs and
all recovery banks are excluded. Archive members are read and hashed without
extraction before the corresponding files are removed. File-bank copies are
independent of the removed files and are likewise checked first.

The five removal receipts (`cleanup-v26`, `cleanup-pairs-v32`,
`cleanup-pairs-v35`, `cleanup-outputs-v45`, `cleanup-controls-v48`) record
**4,372 generated files / 4,055,522,618 logical bytes** removed. Because these
files were already compressed, their measured stored bytes at removed paths
total **674,822,128**. Disk free-space readings are point-in-time values;
other allocations can change them. The preceding N301 compression pass
reduced artifact storage by 2,879,974,730 bytes while preserving every hash.
The final N1..N199 pair survey and retained-copy compaction survey find no
additional eligible products. Recovery paths, hashes, plans and per-file
journals remain in the private N302 evidence bank. No broad clean/reset or
frozen host Release operation is performed.

AST-only reconciliation retains all **98,187 previous graph IDs** and all
eight neighbor qualifications while moving the current root definition to
its real translation unit. This scoped retention is not a full-corpus
re-extraction. Commit tools first, then the exact consumer pin/source/docs;
no remote push. Next is the screened, uncredited `func_15049CB8` in
`generated_770F0.c`: 137 original words, frame 96, with two calls to
`func_10026530`. No C candidate is compiled or installed for that lead.
Retain the final **27
absolute-C symbols / progress-span inventory** audit before closing 90%.

Fresh replay (use a new owned output child):

```sh
CBFD_TERRAIN_SCATTER_150E42F8_OUT="$PWD/conker/build/game-next-function-150e42f8-n302-private/fresh-replay" \
python3 -B -m unittest tools.tests.test_game_terrain_scatter_150e42f8_match -v
```
