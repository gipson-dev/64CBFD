# Script-query dispatcher guarded match

`func_1509E3DC` is recovered in `conker/src/game/generated_CB3D0.c` with
its proper **`s32(s32, s32, s32 *)`** interface. The first parameter is unused
by this handler. The original body is VA `1509E3DC..1509E638`, ROM
`CB88C..CBAE8`: **151 words / 604 bytes**, frame **24 bytes**. Two alignment
words extend the slot to VA `1509E640`, ROM `CBAF0`, for **153 words / 612 bytes**.
Selected source SHA-256:
`6b2b499449b9a8661c0692a3550c23f992d6a54976b40ec2b5ca23cfa48d807d`.

The actual production recount is **4,954 / 5,527 (89.63%)**, Game **4,281 /
4,854 (88.20%)**, Init **492/492**, Debugger **181/181**, zero address drift
and 573 different converted functions. **21 more** matches reach the current
90% threshold of 4,975. Only this query handler earns new matching credit.

The handler evaluates a 22-entry script query switch. Its observed operations
are preserved without assigning speculative names to the unresolved providers:

| Query | Recovered behavior |
| --- | --- |
| 0 | Call the two-integer floating-point query and truncate its result. |
| 1 | Compute the wrapped 32-bit sum of squared coordinate differences, convert it as signed to single precision, take its square root and truncate. |
| 2–4, 6–7, 9–14, 17 | Submit the original zero-, one- or two-word typed provider arguments and return the result. |
| 5 | Return the signed global byte. |
| 8 and the default | Return zero. |
| 15 | Return bit `0x40` from the unsigned halfword flags. |
| 16 | Return an indexed signed byte. |
| 18 | Resolve an actor by the low numeric byte of word 2; pack truncated X/Z into high/low halfwords, or return zero for null. |
| 19 | Resolve the same actor ID and return the signed low halfword of truncated Y, or zero for null. |
| 20–21 | Share one block returning the selected single-precision channel value scaled by 65536 and truncated. |

The complete semantic C emits **151 raw words / frame 24**, with **ten literal
same-slot word agreements**. This is a **guarded match**: **32 relocation-aware
expected-word rows** close one default-zero schedule and four allocation fields.
The same zero-producing word is omitted at its raw location and reinserted at
its retail location; net instruction growth is zero. All two alignment words
remain literal zeros. These counts describe different stages and must not be
added as a direct-C matching percentage.

Three old guards only omitted the unused argument-home stores from the former
six-word zero-return placeholder. Those **three placeholder-only rows are
retired**, with their exact original rows retained in the private baseline and
retirement receipt. All unrelated CSV row bytes and their order are unchanged.
The recovered body is not a placeholder or an assembly-body substitution.

The raw zero return sits in the range-check delay slot. The closed schedule
moves it to the default exit before the existing RA restore, places the
existing selector shift in that delay slot and rebases the existing branches.
The range-check's default edge explicitly enters the moved zero. Its newly
speculated shift only changes dead caller-saved T6 on that exit.

A first-definition analysis starts from **every one of the 22 actual raw
switch entries**. It rejects any use of incoming V0 before a common definition.
The floating-point provider is specifically not treated as returning V0: its
path reaches the later floating-point-to-integer transfer. Integer/pointer
provider returns use the checked typed ABI, with no implicit incoming-V0
contract. After this schedule, **147 of 151 words agree literally**.

The four remaining fields are the two transfers from F8/F16 and their shift/
mask consumers at words 125–128. A symbolic bit-expression check proves equal
T3/T4 for arbitrary incoming FPR bit words. The following common OR returns
the same V0. The changed V1/A0/A1 values are dead caller-saved state through
the common return. Operators, shifts, constants, saved state and memory roles
are fixed. Five fresh static controls reject bad frame, old-V0 consumption,
wrong switch target, wrong table relocation kind and wrong helper binding.

The raw compiler emits **88 active table bytes plus eight zero alignment
bytes**, with **22 `R_MIPS_32:.text` relocations**. Every raw case address is
mapped through the closed schedule and checked against the complete protected
retail table at `8009F370`. Queries 20 and 21 deliberately share one target.
Two checked HI/LO bindings select `jtbl_8009F370_game`; the existing protected
table itself is unchanged. Collapsing the initially duplicated C cases was
necessary to reduce an uncredited 164-word draft to the actual 151-word body.

The actor ID is expressed as **`(u8)args[2]`**. It emits the original N64
`lbu` at byte 11 while also preserving the numeric low-byte meaning on the
native test ABI. The corpus sets the adjacent byte to nonzero `0x5A` and
exercises all 256 ID values, so an incorrect 16-bit extraction is detected.
The SDK's actual `struct127` coordinate members replace a fabricated prefix
type. Both actual ABIs measure its complete **812-byte size and four-byte
alignment**, with X/Y/Z at offsets 20/24/28.

The only aligned game-data function pointer is **`D_80088498[14]` at
`800884D0`**, ROM `22CF90`; no direct JAL to the handler exists. The callback
uses the existing **92-word `func_1509BE40(s32 count, ...)`** in
`conker/src/game_C8950.c`, already byte-exact before this change. Its flags
choose callback class 14, preserve the low 12-bit selector, construct the
argument buffer, publish `count + 2`, call the three-lane provider and restore
the previous global count while forwarding the returned value. The complete
caller source, assembly and padded object remain unchanged.

The focused evidence is:

- **20 SDK/layout pins and 120 effective IDO/native rejects**, including all
  three root lanes, fourteen provider APIs, the complete actual variadic caller
  and typed callback table. Separate compiled extent probes measure 812/4 in
  both ABIs; the native runtime also asserts the complete actor size.
- **2,264 direct guest cases / 4,528 executions**, reaching all 151 original
  and all 151 raw instructions. An independent scalar/float query reference
  checks all **979 public bytes**: the 96-byte argument-buffer window, argument
  count, complete 812-byte actor, marker and accessed scalar/array globals.
  Before/after provider snapshots, ordered calls, returned value and saved
  GPR/FPR/SP agree. Each executable uses its own immutable program table.
- **1,456 connected caller cases / 4,368 executions**, reaching all 92 caller
  and all 151 root instructions. Counts **0,1,2,3,4,5,8** exercise remainder
  copies, the four-record unrolled copy and loopback. All actual root lanes,
  complete public snapshots, restored previous count and returned result agree.
  Saved GPR/FPR/SP/RA lifetime is checked at the real continuation. Three
  controls reject a wrong callback class, wrong first root lane and lost count.
- Literal original-versus-padded comparison covers the entire 153-word slot,
  **63 fired access-prefix cuts**, eleven full runs and **twelve private frame
  aliases**. RAM, GPR/FPR/HI/LO and ordered accesses agree. A wrong saved-RA
  control is rejected. This qualifies literal guest state and faults, not
  portable C behavior for aliases into its own private frame.
- Native C executes **2,664 cases each at O0/O2/O3**: **2,264 direct root and
  400 complete-caller cases per profile**, for **7,992 positive executions**.
  Two translation units contain the actual root/caller C and the typed root
  observer with fourteen noinline providers. Strict aliasing, UBSan traps,
  O2/O3 LTO and fatal type-mismatch checks pass. **Sixteen C controls** fail
  effectively. Every 979-byte snapshot at root entry/exit, provider entry/exit
  and final return compares exactly; four full bases and 2,498 delta blobs
  provide the expected bytes with no output hashes or retained-byte masking.
- Both complete four-function padders equal their own independent original
  substitutions. The production padder's entire object is byte-identical to
  its reference. The generic padder omits **48 original ASM symbol aliases**;
  their exact set/values and all remaining symbols, complete text, function
  rows and bindings are audited explicitly. All three other raw/padded
  function bodies, bindings and pools stay fixed. **Sixteen GNU rebased links**
  check nineteen bindings and signed-low carry. **64 stale-word, two binding
  and five emission/placeholder controls** reject.

The seven reusable roles pass in the embedded tools and an independent sibling
overlay before and after installation. Each fresh suite pins the complete
frozen/live/compiler context, recompiles both complete owners, derives the
schedule/table proof and regenerates native vectors. The image role recomputes
its full byte predictor and explicitly reuses hash-pinned private Make and
1,455-object audit receipts. Shared checks pass in both namespaces, with
**10,509 unchanged helper/fixture fingerprints** checked. The actual sibling's
358 dirty states are preserved.

Private actual Make uses the unchanged three-stage, one-IDO recipe and equals
the independent padded owner. Normal production runs its complete **704-IDO**
dependency plan with unchanged profiles and no force-old overrides. Ready dry
and actual Make need zero additional IDOs. Conversion rows remain unchanged.
All **1,455 objects**, 5,947 other named functions, **189,088 protected bytes /
720 owners**, headers, ASM, layout, symbols and complete linker map are audited.
Other 1,454 objects remain byte-identical. The complete ELF delta is **420
bytes: 418 code and two size-metadata bytes**, with zero growth, zero symbol
permutations and **zero exclusions**. Five predictor controls reject unrelated
header, code or initialized-data changes.

Production ELF SHA-256:
`0794b42ec90ac07c34bc1edf860fd46f3b85bea3fc9cbe6cfc11e3c0899f4d01`.
Production padded owner SHA-256:
`2d9a331feab99df7a588ea0648d91b5483bae1e57b031266e17730969eb984d7`.
Exact native vector SHA-256:
`e4277380fae52cccf2ba88f35ccf1dfd5e7e33913ed66b270b720b4f07c8b529`.

Stopped fixtures remain: an early table-size assertion omitted the compiler's
eight alignment bytes; an early generic-object check assumed exported ASM
aliases; a literal check compared unbound object words to ROM bytes; and a
native wrong-restore control made its saved variable unused under `-Werror`.
The final control uses `previous + 1` and fails at runtime. The initial actor
alignment probe used an expression rejected as a file-scope array bound by
GCC; the final `sizeof` difference is constant in both ABIs. The private replay
runner's old import was corrected before any suite ran. These changes affect
qualification fixtures and bookkeeping, with the same selected C retained.

The initial commit whitespace check rejected one extra blank line at the end
of the new image helper, before any commit was created. Final package/seal68
removes that blank line, normalizes Python line endings and updates the native
fingerprinter's seal path and manifest hashes. All semantic role ASTs and C/
compiler inputs are unchanged. The complete seven-role pre/post suites above
ran freshly under seal42; their semantic results are explicitly reused under
that identity evidence. Both namespaces freshly check final-seal fingerprints,
compile both owners, rerun the schedule/allocation/table proof and five controls,
and recompute the affected complete image predictor under seal68. Stopped
packages and receipts remain banked. No production C, guard or ELF change occurs.

Codex owns all writes. Claude budget/calls **0 attempted / 0 completed**:
original assembly, exact ABI, closed schedule/allocation/table checks and
independent guest/native/caller evidence settle this routine without advisory
review. Graphify queries precede root and caller inspection; the scoped refresh
retains the prior IDs and all 33 N327 interior annotations. A scoped refresh
does not claim full-corpus extraction.

FCSR, live R4300 behavior, deep opaque-provider semantics and gameplay remain
outside these bounded checks. Native floating conversions use their valid
finite domain. The read-only host audit finds the sampled legacy non-Git
scene handler still empty, with separate ROM/symbol inputs and unestablished
active-host provenance. No host patch, regeneration, build, frozen Release
or save change is made.

Read-back private and final banks protect selected source, all retired rows,
stopped probes and full fresh replay evidence, using native long paths. The
final checkpoint records both clean local commits, tools pin, observed hook
termination and actual ELF recount. Continue ordinary Game matching toward
the remaining **21**; N330/N332/N339/N344 remain private and uncredited, and the
final 27 assembly inventory stays closed.
