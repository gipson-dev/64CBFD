# Game menu frame and opacity callback match

Verified: 2026-12-13. `func_150B6E3C`, owner `generated_E4070`, VA
`0x150B6E3C..0x150B709C`, ROM `0xE42EC..0xE454C`. The complete body and
slot are 152 words / 608 bytes, with no alignment tail or stack frame.
The old zero-return placeholder is replaced by semantic `void(void *)` C.
Thirty-eight words emit unchanged; 114 relocation-aware expected-word rows
fit the original instruction schedule and allocation. There is no insertion,
omission, retirement, slot growth, frame adjustment or stack memory access.
The 632 earlier owner rows are preserved byte for byte; the owner now has 746.

## Recovered source and compiler boundary

The 72-byte local record exposes the image pointer at +0x10, frame gate at
+0x18, target Y at +0x1C, transition phase at +0x20, signed frame cursor at
+0x26, Y position at +0x30, signed width/height at +0x3C/+0x3E, callback
index at +0x40, frame limit at +0x41 and opacity at +0x45. The callback moves
the record toward its target, advances its fixed-point frame cursor and
settles opacity. Phase 3 selects callback 8, image `D_80091918`, opacity 255,
width 128 and height 16, and resets cursor and gate. The gate's wider meaning
is left unknown. Four real registry dispatches establish that the byte is a
callback index. The final `callbackIndex` member rename is checked by two
fresh SDK compiles, inverse source rename, complete 21-function runtime
identity and identical actual padded bytes. Historical private receipts use
the previous identifier; both public cold suites compile the final name fresh.

The domain requires a representable signed `ticks * 3` product and finite,
signed-word-truncatable float intermediates. Other wrapping integer arithmetic
uses explicit unsigned operations before narrowing. Native pointer fields
are valid objects encoded through an explicit complete-object byte-span codec;
arbitrary guest pointer bits are not dereferenced as C pointers.

The existing O2/g3/mips2/o32 no-unroll profile, Makefile and headers are
unchanged. Actual Make uses three stages: IDO, `pad_generated_object`, GNU
assembler. This owner has no ASM-processor stage or function-object override.
All 20 neighboring functions and pools remain fixed. Both whole-owner padders
equal independent original substitution. The actual generated padder preserves
all ten jlabel exports; the generic padder lacks those ten exports, while its
remaining metadata is independently audited. Twenty fresh GNU links explicitly
place the callback at `0x150B6E3C` using `SUBALIGN(4)` and exercise two external
bindings, six relocations and HI/LO carry boundaries. Earlier alignment-rounded
diagnostic links are retained and are superseded by that exact-address check.
There are 230 stale-word/binding rejections and six additional code, overflow
and dropped-guard controls. Generic overflow is rejected by the independent
whole-object comparison; a hard padder rejection is not claimed for that case.

## Independent behavior and caller checks

- The numerical model covers 11,378 cases / 22,756 original-and-raw runs,
  including all 256 opacity and limit byte values, signed cursor wrapping,
  phase transitions, float boundaries and signed ticks. All 276 observed wire
  bytes agree. It visits 149 reachable instructions; duplicate subtraction
  indices 22, 84 and 139 are unreachable and are retained in the full slot.
- Thirty-nine distinct observed paths receive an independent expression-DAG
  check across eight data fields, ordered memory events, predicates and final
  public expressions. IEEE operation order is preserved. Five effective
  mutation controls reject. This is a case-bound proof with concrete topology
  and addresses, not all-pointer control enumeration or FCSR equivalence.
- Whole-owner SDK32 checks pin 16 layout/API facts. Both positive compilers
  are quiet; 32 wrong-pin and 12 wrong-API controls reject. Fixture-only unused
  local suppression does not change production headers or flags.
- The complete-ROM census finds the sole root pointer at registry
  `D_8008CA20[5]`, ROM `0x2314F4`, and four actual table-load/indirect-call
  parents. All four complete parent images equal frozen production code.
  Parent words/frames are 69/24 (`15167B44`), 195/32 (`15167E0C`), 14/24
  (`15168BAC`) and 48/24 (`15169988`). Their bounded windows contain 10, 11,
  14 and 10 original instructions. Only the 14-word parent is fully executed.
  The other three use explicit bounded entry states. There are 264 caller
  cases / 792 original, raw and fitted runs, both stack phases, skip paths,
  all wire bytes, ABI and parent-frame checks, and four actual delay-slot
  argument corruption controls. Incidental GPR2/FP0 liveness is qualified;
  ignored root return values do not prove the enclosing parent APIs.
- Literal checks fire 418 actual memory-access cuts and 74 binary aliases:
  36 stack, 26 tick-global and 12 asset aliases. Original and fitted full
  tracked states, attempted fault accesses and return outcomes agree. An
  actual first-access address mutation rejects. Raw private-register/fault
  identity and native physical stack aliasing are not claimed.
- Four native translation units run all 11,378 vectors in O0, O2-LTO and
  O3-LTO, totaling 102,402 root calls. Strict aliasing, UBSan, float-cast
  trapping and fatal LTO diagnostics remain enabled. Twelve defined-C
  controls reject. The complete 276-byte wire and canaries agree through
  typed callers. One read-only 6,371,680-byte vector file is loaded rather
  than repeatedly embedded in executables.

The first model needed a local NEG.S oracle implementation. Two symbolic
controls initially did not reach the mutated operation and were corrected to
assert actual visits. A literal category label initially overstated stack
aliases and was replaced by computed category counts, with a fresh check.
Those failed fixtures and receipts remain banked. None required changing the
production C to fit a flawed oracle.

## Adoption, tools and preservation

Actual private Make, independent original substitution and complete-image
prediction agree: 416 changed bytes, comprising
414 code and 2 size
metadata bytes. There is no growth, permutation or exclusion. All 1,455
objects, the other 1,454 whole objects, 5,947 other functions and 189,088
protected bytes across 720 owners are audited. Ordinary production Make runs
the actual 705 planned compiler invocations in 599.03
seconds, with no forced old targets or profile changes. All other objects,
conversion rows and the complete predicted ELF agree; ready Make has zero
compiler jobs. Existing warnings remain visible in the logs.

The 18-file `game_menu_frame_opacity_150b6e3c_match` family has eight tests
and twelve real qualification roles in each tools namespace before and after
installation. The overlay owns 2,972
independent matching sibling files and 8,041
frozen dependency links. All 358 unrelated real-sibling dirty states are
preserved. Shared checks pass in both namespaces and freshly fingerprint
10,840
unchanged helpers/fixtures; unchanged broad suites are explicitly reused.
The first cold replay incorrectly compared its selected context guard CSV with
the original CSV. The repaired validator checks selected-context identity and
allowed live identity separately. The failed replay and old package are
retained, and both corrected cold suites start from fresh directories.

The earlier `func_1510D404` frame screen remains private, banked and uncredited.
Its one tool-free Claude advisory yielded no qualified natural frame fix.
No Claude call was used for this callback. Ordinary Graphify update and its
actual result are recorded, followed by scoped reconciliation of 21 current
C definitions and 17 task Python AST files. All 105,367 old node IDs and 33
N327 interior annotations are retained. This is not full-corpus extraction.

Selected C SHA-256: `b2b6949afce9e2c51df93f306815acaad0607da8cd7d0919009e477f6f53d356`.
Padded owner SHA-256: `77faa87eefc7691be0f6fcddb52e70c498467c690f05896536d79da666c8182a`.
Production ELF SHA-256: `0942742df15460de98c2251abd3b57ca4e66701ac9ace49841bfd15b2e8b8950`.
Read-back private bank `private-bank-v35.zip`: `688617941e18b78b82ef6713cc67efc33b4bfe93350fa21e7889dff264238e7b`.
Failed probes, original baselines, contexts, compiler stages and replay outputs
are retained. Root README changes only its two aggregate progress rows.

Fresh total **4,974 / 5,527 (89.99%)**, Game **4,301 / 4,854 (88.61%)**,
Init 492/492, Debugger 181/181, zero drift, 553 still different. One more
match reaches intermediate 90%; 277 reach active 95% (5,251). The sampled
host counterpart is still an empty stub with unknown active-build provenance;
host files, frozen Release and saves are untouched. Existing private holds
and the final 27 ASM boundary audit remain open. There is no hardware,
gameplay, full-other-parent or all-FCSR acceptance claim.

- [x] Qualify, bank, adopt and recount `func_150B6E3C`.
- [x] Qualified `func_15172F70` and reached intermediate 90%; see [Note 3014](3014-game-white-view-overlay-natural-match-20261213.md). Active 95% continues.
- [ ] Continue private holds and the original ASM boundary audit.
