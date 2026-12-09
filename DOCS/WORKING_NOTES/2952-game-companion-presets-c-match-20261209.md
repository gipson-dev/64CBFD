# Companion presets C match - 2026-12-09

`func_151DC6A0` is restored in
[`generated_209B50.c`](../../conker/src/game/generated_209B50.c) as
`void (vertex *, u8, s32)`. All **135 body/slot words** match retail,
with the original **128-byte frame** and no alignment tail. C emits
**102 words directly**; **33 checked rows** recover only independent
instruction scheduling. Every source instruction is retained exactly once.

Production is **4,921 / 5,527 (89.04%)**, Game **4,248 / 4,854 (87.52%)**,
Init **492 / 492**, Debugger **181 / 181**. Address drift is zero;
**606** functions still differ. The current 90% threshold is **4,975**,
requiring **54 more accepted matches**. Conversion rows and the denominator
are unchanged. The goal and the final **27 absolute-C symbols / progress-span
inventory audit** remain open.

## Recovered behavior and actual objects

The routine obtains two integer RNG values and one float RNG result. The
integer values are treated as unsigned: modulo 5 plus 12 selects **12..16**,
and modulo 56 plus 200 selects **200..255**. The point helper receives those
values, `randomValue * 600.0f + D_800AB518`, the current position,
255, the group byte and the complete context word. The source names its
initialized float temporary `randomValue`; it is actual RNG data rather
than local storage added for padding.

After that mutable call, copy the three position words into a **72-byte**
band descriptor. Its position payload is at **+8** and aliases the payload
pointer passed to `func_15150178`. The original initializes **65 bytes**;
padding **0x2E, 0x2F, 0x3A, 0x3B, 0x41, 0x42 and 0x43** remains unused.
Guest checks compare those literal stack bytes. Native checks exclude their
values, while checking every initialized field and the pointer identity.
Fields whose meanings remain unknown keep their measured offset names.

The descriptor receives the original halfword, byte and float presets,
including the three live float words at `D_800AB51C/520/524`. The initial
allocated ELF words at `D_800AB518/51C/520/524` are **1700.0**,
**-1.097000002861023**, **0.3700000047683716** and **0.6000000238418579**.
The source preserves the actual loads; it does not replace them with
assumed constants. Mutating provider tests qualify their timing.

Submit the band, then the secondary point effect. Two further unsigned RNG
values select alpha **150..200** through modulo 51, and count **8..12**
through modulo 5. The final helper receives RGB 255, the selected alpha and
count, mode zero, the current group byte and full context. There are
**nine calls**: four integer RNG calls, one float RNG call and four effect
submissions. Position, group and context reloads retain their original
lifetimes.

The actual SDK `vertex` has **three f32 members / 12 bytes**. The
descriptor lives at **SP+0x38**, with the two integer RNG homes at
**SP+0x2C/SP+0x30**. Declaration order and the meaningful float temporary
recover these homes naturally. No stack object is moved by normalization.

## Caller and provider interfaces

The complete ROM census finds one aligned direct JAL, at
**0x151DC8E8**, inside the **48-word `func_151DC8BC`**. No exact-word
pointer literal refers to the target; computed callers are not excluded.
The real C caller is in the same translation unit. Its obsolete
`s32 func_151DC6A0()` declaration is removed, so the complete typed
definition supplies the proper void/pointer/byte/word interface. The
caller's entire emitted body remains fixed. Both owner neighbors, including
the separate unfinished callback, retain their raw and padded bodies,
bindings and pools. No extra neighbor credit is added.

Original argument-home reads establish the point helper's signed halfword,
byte, float, pointer, two bytes and context word; the secondary helper's
pointer, byte and context; and the final helper's four bytes, signed
halfword, two bytes and context. The integer/float RNG declarations agree
with the retained shared header. Their original slots contain **18/25**
words; the point, band, secondary and final providers contain
**119/162/56/54** words.

**`func_15150178` remains an unfinished, non-matching ABI-only C
placeholder and receives no matching credit.** Its existing
`void (void *, void *, s32, u8, s32)` interface is already compatible;
its six-word empty body is unchanged. This recovery needs no provider,
shared-header, Makefile, compiler-profile or shared-tool edit. Provider
calls are bounded explicitly in the execution checks; the work does not
claim full transitive effect behavior, hardware or gameplay acceptance.

## Scheduling proof and execution checks

The compiler and original have the same complete instruction and relocation
multiset. The **33-position permutation** preserves **3,852** register,
HI/LO, FP/FCSR, control and memory dependencies, including **all 61 ordered
memory accesses**, every call, return and branch-delay position. All 3,852
dependent-pair order controls are effective. No GP or FP register is renamed;
no instruction is inserted or omitted. The proof covers normally completing
executions with legal provider behavior. It does not claim equal complete
register state at a precise fault prefix while independent setup work moves.

- **Guest:** **496 cases / 1,488 original/raw/normalized executions** visit
  every word. All 256 group bytes and high incoming words, unsigned RNG
  boundaries, mutable position/global/descriptor inputs, all nine complete
  argument vectors, every descriptor byte, full public memory, GP/FP/HI/LO,
  traces and legal call-boundary states agree. Seven original-instruction
  semantic mutations finish normally and are then rejected by the reference.
- **Native SDK32:** **416 cases per O0/O2/O3 / 1,248 executions**, plus
  eight compiled semantic controls, all completing normally. Actual
  12/72/80-byte vertex, descriptor and fenced point objects, a separate typed
  callback, all six provider prototypes, LTO, strict aliasing, trapping UBSan
  and type-mismatch errors are checked. Complete public bytes, arguments,
  defined descriptor fields and payload alias agree. Only the numeric private
  address is canonicalized, after checking pointer identity.
- **Actual caller:** **192 cases / 576 executions**, with **128 root
  entries per stream**. The complete 48-word caller and 135-word target are
  covered, including both companions branches, allocation success/failure,
  the complete 20-byte parent payload and its padding, late capture and
  mutations. Full memory/register/traces/call states agree. Three actual
  caller mutations are effective. Factory and copy remain bounded services.
- **Guards and rebases:** **33 rows / 166 effective controls**, **16 GNU
  links**, four layouts and ten relocated symbols, including independent
  signed HI/LO carry seams. The generated padder, generic padder and
  independent original-substitution owner containers are byte-identical.
  All 135 source-word controls are effective; both neighbors and pools stay
  fixed. The complete previous guard prefix is unchanged.

Native arithmetic checks use finite RNG fractions and live base values at
default round-to-nearest. Copied position/global payloads include NaNs,
infinities and signed zero. Physical incoming-home mutations and stack-input
probes are guest-only evidence. They do not enlarge the native C or hardware
claim. The final source differs from the qualified private version by a
single comment; exact C-token and complete emitted-owner identity justify
the explicit private native receipt reuse. Public replays compile the final
source freshly.

The first post-install harness used the live successor ledger when rebuilding
its old baseline, and the padder rejected the mismatched rows. The corrected
fixture pins that rebuild to the frozen ledger. Only the four owned,
hash-verified N310 files were temporarily restored before repeating the
complete final pre-install, production and post-install sequence with the
same C body and 33 guard rows. Earlier v26 observations remain separate;
final v32 replays use the sealed v31 task bytes.

## Whole-image and production evidence

Actual isolated Make and production each invoke IDO exactly **once**, using
the existing **three-stage O2/g3/mips2/o32 recipe**. An independently linked
original-target substitution and a separate full-image prediction agree
with the complete production ELF, with **zero exclusions**. All **1,454
linked inputs / 1,455 recorded objects**, including unlinked `21D1B0`,
are audited. The **1,454 other objects**, **5,947 other named functions**,
and **189,088 protected bytes / 720 owners** remain fixed.

Exactly **413 ELF bytes** change: **411 target code bytes** and **two
function-size bytes** for 12 -> 540. ELF size and named-symbol order are
unchanged. Production SHA-256 is
`3a873933a71202fa97702d0d5d6ca8889def551fff94cb0b5eff3cb367b628db`.
All **13,744 frozen production build inputs** are freshly rehashed.

All eight focused tests pass freshly in both tools namespaces before and
after installation. Both shared smoke checks pass; **10,073 unchanged
helper/fixture files** are freshly compared in the frozen, embedded and
owned overlay copies. Unchanged broad suites are explicitly reused. The
real dirty tools sibling's HEAD, status and 358 recorded file hashes remain
fixed. Claude calls: zero.

The detailed recovery stays in this note. The root README changes only its
two aggregate rows. Scoped graph reconciliation retains **98,810 prior node
IDs** and both unchanged neighbor annotations; it is not full-corpus
reextraction. Tools are committed before the consumer source, ledger,
documentation and exact tools pin. No push or host Release action.
Qualification, final checks and completed-product cleanup are independently
banked; frozen inputs, originals, candidates, logs and recovery banks remain.

## Corrected queue and next body

The proposed `func_1516FE1C` lead was already a documented C deferral in
[Note 1413](1413-paired-overlay-stack-contract-and-random-direction-match-20261015.md).
The fresh N309 audit confirms all **134 original words**, **1,440 cases**,
**27 real-caller cases**, **118 fired memory cuts** and six controls. Its
non-word-1 branch forwards an uninitialized inherited word from target
incoming **SP-4**, caller entry **SP-0x2C**. Neither caller nor target
initializes it; it is not a fifth argument. Keep it deferred without C
credit. Do not zero the word, remove the branch or import an undefined local
to advance the count.

The next observed body is the related **`func_15150178`**, owner
`generated_17CAF0`, VA **15150178..15150400**, ROM
**17D628..17D8B0**: **162 body/slot words**, no alignment, frame **184**.
Its proper five-input ABI is already present, while its body remains the
six-word empty placeholder. Original ROM/assembly and the current stub are
verified, with no FP conversion instructions observed. Freeze a fresh next
packet and qualify its descriptor/data, full callers, actual profile,
execution and whole image before installing it. No credit for this lead.
`func_15049CB8` stays parked and uncredited in Note 2946; the final
absolute-symbol/span audit remains open.
