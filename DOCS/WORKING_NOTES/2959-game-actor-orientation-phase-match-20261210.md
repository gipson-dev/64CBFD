# Actor orientation phase C match - 2026-12-10

`func_15036CE8` in [`generated_64120.c`](../../conker/src/game/generated_64120.c)
now matches all **147 retail body/slot words**, frame **120**, with no alignment
tail. Complete semantic C replaces its three-word zero-return placeholder.
The source emits **151 words / frame 88**. **106 checked rows** restore integer
scheduling, real private homes, switch bindings and two closed call sequences;
four address-materialization words are omitted. There are no inserted words,
padding locals, register hints or new compiler profiles. FP operations and the
ordered FP memory words are preserved. Raw C word identity is not claimed.

Fresh production is **4,928 / 5,527 (89.16%)**, Game **4,255 / 4,854 (87.66%)**,
Init **492 / 492**, Debugger **181 / 181**, zero drift and **599** still different.
The current 90% threshold is **4,975**, leaving **47 accepted matches**. The final
**27 absolute-C symbols / progress-span inventory audit**, quaternion hold and
inherited-SP-4 deferral remain open. Only this routine receives new credit.

## Phase behavior and minimum contracts

The routine selects the current actor from `D_800CC2D0` with the captured byte
index `D_800C3E78` and stride **0x32C**, then reads its state pointer at **0x324**.
A NULL state returns immediately. The neighboring initializer `func_15036C70`
allocates **0x48 bytes**, clears them and fills the first six floats with its
sentinel. That initializer is unchanged; executing its allocator subtree is
not claimed by these new tests.

For phase zero, actor identities **59, 117, 128, 136, 144, 150, 152, 156, 157,
159, 160, 176, 177, 178 and 180** defer work by setting phase one. The exact-one
gate `D_800C35EA == 1` has the same phase-zero deferral. Other nonzero gate values
do not behave as one. Otherwise the first pass uses query kind **7** and flags
**1 / 0**; later passes use kind **12** and flags **0 / 1**.

On the first pass, owner flag **0x100** sets state halfwords **0x3A = 45** and
**0x40 = 64**. Without that flag, equality between the first state float and
`D_80098358` defers the work. If the phase remains zero and the flag is absent,
all three `D_800C3FE8` outputs receive the fallback. Other paths call the
orientation query. The apply call always follows completed work, and the
current phase byte is then reloaded and incremented with byte wrap.

The recovered minimum root view is **`void(void)`**. A complete instruction-flow
walk, including both actual switch destinations, proves that all **147 words**
consume no incoming A0-A3 values before defining them. No original observed
caller establishes a scalar return contract. The complete-ROM census finds
**no literal direct JAL caller**, but one aligned pointer literal at
**ROM22D044 / VA80088584**. Its containing 48-byte region is captured and
validated. The purpose of that region and an actual indirect caller remain
unestablished; no original caller execution is claimed.

The typed call views preserve **seven query lanes** and **thirteen apply lanes**.
The query's fifth lane is a 32-bit float, **90.0f**, followed by **255** and zero.
The apply receives the saved kind/flags, live selector and live phase. The
source deliberately preserves both provider placeholders. Their general return
types and possible formal narrowings are not inferred from constant call lanes.
The original **441-word `func_150379DC`** and **1,293-word `func_15038620`** are
captured, remain non-matching, and are **bounded, unexecuted and uncredited**.

## Private frame and typed-call normalization

The real source locals are the actor/state pointers, three integer values and
the fallback float. The checked binary expands the private frame by **32 bytes**
and restores the following measured homes:

| Value | Raw SP offset / entry-relative address | Retail SP offset / entry-relative address |
| --- | --- | --- |
| Query kind | 68 / -20 | 64 / -56 |
| First-pass flag | 76 / -12 | 112 / -8 |
| Following-pass flag | 72 / -16 | 88 / -32 |
| Saved RA | 60 / -28 | 60 / -60 |

All real integer homes are initialized and live at each corresponding call.
Saved RA survives both service calls; neither service receives a private-frame
pointer. Both providers may clobber caller registers and argument homes. The
extra retail reservation does not establish additional original C declarations.
Raw-versus-retail complete physical stack identity is not claimed; the
**normalized stream and retail agree completely**.

The typed function-pointer calls emit two closed LUI/ADDIU address pairs and
JALRs through T9. Their only consumers are the corresponding calls. Four
checked omissions remove those address words, and checked **R_MIPS_26** bindings
produce direct JALs to the same providers. Branch displacements and private
homes are qualified with the complete resulting stream. A trial that changed
provider signatures introduced extra argument-home stores and was rejected;
the selected source leaves those providers unchanged.

## Switch and complete owner

All **64 entries / 256 bytes** of the new compact `.rodata` table, including
every **R_MIPS_32** relocation, belong to this routine. Every target equals its
original entry-relative destination, **33 or 41 words** into the routine. The
checked code binds to the already allocated original `jtbl_80098254`,
**VA80098254..80098354 / ROM23CD14..23CE14**. Four actual whole-compact-owner
GNU links also validate every relocated table entry. The generated table is
fully accounted for; there is no final data allocation or pool growth.

All **18 raw neighbors**, their final bodies and all **218 previous owner
guards** remain unchanged. Both full owner padders equal an independent
original-assembly substitution. The existing recipe remains **three stages /
one IDO invocation**, O2/g3 MIPS2/o32. The raw audit covers every function, text
gap (eight bytes in each object), relocation, named and unnamed symbol, string
byte, section header/link and register record. GPR/FPR masks and the duplicated
`.options` register payload are **unchanged**. Conservative FPR companion bits
are distinguished from actual executed operands. Debug metadata changes are
explicit. No runtime section or dependent object is excluded.

Two extra assembly sources were absent from the older input freeze. Separate
immutable snapshots preserve the switch source and pointer-literal region;
their ranges agree with the original ROM and frozen ELF. The prior baseline is
not rewritten. Public replays use pinned snapshot copies.

## Focused evidence and its limits

- **Guest:** **1,542 cases / 4,626 executions**, covering every actor identity
  and every phase byte. All **147 original and 151 raw words** execute. Original
  and normalized complete registers, memory, calls and access traces agree.
  Raw C agrees on defined public memory, complete call lanes and the actual
  private values. Service changes to selector/phase, byte wrap, optional state,
  flag gates, float comparisons and caller clobbers are checked.
- **Native:** **1,536 cases per O0/O2/O3**, **4,608 executions**, using the exact
  root body and typed bounded services in separate SDK32 units with strict
  aliasing, LTO and trapping UBSan. Typed actor/state/flag objects provide the
  real field storage. A GNU linker address binding exposes those actor slots
  through the source's byte-address view. Pointer fields are not fixture byte
  arrays. Native selectors stay **0..3**; six larger-selector cases are
  explicitly mapped guest models, not a 256-slot product allocation claim.
- **Controls:** **18** ordinary C mistakes compile and fail explicit result or
  argument checks. No signal-only or compiler-shape failure counts. The values
  loaded from `D_80098354` and `D_8009835C` are dead on their respective paths;
  changing those values is deliberately not credited as a functional control.
  Their actual loads remain covered by literal instruction and access tests.
- **ABI:** **13 SDK layout pins** and **10 effective type/layout/arity rejects**
  across IDO and native32; the root's minimum argument flow and both outgoing
  lane sequences are checked independently.
- **Objects:** **636 guard controls**, **24 GNU links** over four layouts
  (20 payload links plus four complete compact-table links), **13 named payload
  symbols**, signed HI/LO seams and **196 root-instruction access-cut pairs**,
  maximum **38** accesses. Original/normalized complete fault-prefix states and
  instruction/delay-slot identity agree. Portable raw C fault order, hardware
  FCSR and gameplay acceptance are not claimed.

The first private guest helper repeatedly read the immutable ROM table. Its
passed source is retained separately; the replay helper caches a pinned
256-byte capture. The initial receipt is not rewritten, and all four public
runs qualify the cached helper afresh. The first whole-owner link attempt also
encountered unused header-only declarations. Its artifacts are retained; the
accepted fresh attempt binds only actual relocation targets while still
linking the entire owner and table. The complete raw symbol audit retains the
unused declarations as metadata.

## Whole image, tools and continuation

Actual isolated Make, an independent **1,454-input** original-substitution
link and a literal whole-ELF predictor agree. The **564 changed bytes** are
**456 code + 108 fully accounted metadata bytes**, with **11 symbol
permutations**, zero exclusions and no ELF growth. All **1,454 other objects**,
**5,947 other named functions** and **189,088 protected bytes / 720 owners**
remain fixed. Conversion rows and addresses are unchanged. Production rehashes
all **13,835** frozen build inputs and reproduces:

`caa5a7e524a3bf89028602b40e2acbe728c70b72079d84b726df986deae34fad`

The public task has **14 canonical-LF files / eight tests**. Fresh embedded and
owned second-tools runs before and after installation repeat the focused gates
and full-owner compilation. The image predictor is recomputed; actual Make
and the independent link are explicit qualified receipt reuse. Shared 32-check
smokes pass in both namespaces, with **10,164** unchanged helper/fixture hashes
freshly checked. The real tools sibling's HEAD, dirty status and **358** protected
hashes are preserved. No host build, launch or Release change occurs.

```sh
CBFD_CONSUMER_ROOT="$PWD" \
CBFD_ACTOR_ORIENTATION_PHASE_15036CE8_OUT="$PWD/conker/build/game-next-function-15036ce8-n317-private/new-replay" \
python3 -B -m unittest tools.tests.test_game_actor_orientation_phase_15036ce8_match -v
```

Private qualification is read back in `private-qualification-v23.zip`,
**402 members**, SHA256
`1d17b521063f9ed579373cbb204f527d4085fdc5d370194999feec737a273405`.
Later banks retain production, replay, graph and commit evidence. Tools are
committed before the consumer pin, without pushing. Root README receives only
two aggregate rows; Graphify reconciliation retains prior IDs and is scoped.

Continue with the untouched **`func_151B5BF0`** in `generated_1E30A0`: its
**169 words / frame 200** are captured, and its zero-return placeholder remains
uncredited. Keep the 90% goal and final symbol/span inventory audit open.
