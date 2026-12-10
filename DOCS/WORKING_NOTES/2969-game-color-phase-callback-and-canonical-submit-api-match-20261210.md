# Color-phase callback and canonical submit API - 2026-12-10

`func_151621B8` emits all **143 retail words / frame40 directly from C**.
There are no new guards, inserted/omitted instructions, alignment tail or
compiler-profile changes. Owner: `conker/src/game_18D770.c`.
VA151621B8..151623F4, ROM18F668..18F8A4. Original slot SHA256:
`673d28b11ce57a57278e8ec66bd52ea56cef8304e0bd68ad0ea5fa79415824bf`.

Production recount is **4,936 / 5,527 (89.31%)**, Game **4,263 / 4,854
(87.82%)**, Init492/492, Debugger181/181, zero address drift,591 different.
Only this newly recovered callback gains one exact-C function. **39 more**
reach the current90% threshold4975. N324 remains uninstalled/uncredited;
the final27 absolute-C/progress-span audit stays open. The overall goal is active.

## Actual callback and payload types

The real callback is `void func_151621B8(struct260 *record)`, selected by
**D_8008A4E8[30] /8008A560**, whose pointer is at ROM22F020. The complete ROM
scan finds no direct literal JAL caller or unowned JAL occurrence; computed
callers are not excluded. The actual45-word `func_15149264` dispatches through
the table. It ignores the callback's leftover return register. The previous
commented pointer-return/other-record reconstruction was not its C interface.

The32-byte state starts at explicit **byte+40**, as in the original42-word
`func_15162110` constructor and49-word factory window. The constructor copies
`f32[8]`; scalar payload accesses are `f32`. The generic SDK `struct260` is
36 bytes, so `record+1` cannot locate that payload. The source retains
`(struct235 *)((u8 *)record+0x28)` before sine, submits the three sine-modulated
channels as explicit byte conversions, advances phase using the live rate and
runtime time scale, and stores the wrapped phase. Full constructor/allocator
or actual destruction-routine execution is not claimed.

The used color helper's actual definition is
`void func_1515D4D4(s32, s32, s32, u8)`. Its19-word body is unchanged. The
shared `functions.h` declaration and two local declarations in
`generated_FE850.c`/`generated_FEFF0.c` now agree with that definition.
Those local calls pass zero priority and their emitted code remains fixed.
The shared declaration names red, green, blue and priority. No unrelated
provider body, SDK structure, Make rule, profile or guard ledger is changed.

An initial isolated probe placed a replacement header beside a generated
source, which did not establish the real compiler's header selection. Its
apparent143-word/five-guard result fails the actual canonical-header Make
context (144 words) and remains unselected. The corrected probe uses an
explicit pinned compiler working directory. Passing the three conversions
directly to the canonical helper yields all143 words with no guards. Private
selection-v18, objects-v19 and package-v28 supersede those earlier probes.

## Focused evidence and its boundaries

The complete78-function owner keeps all77 raw/padded neighbors,73 prior
guards, pools,9 inherited ASM orphan strings and register masks/options.
The source contains76 C definitions and2 GLOBAL_ASM references; orphan strings
are not an assembly-reference count. Both padding routes equal an independent
original-assembly substitution, SHA256
`74cacfba4958c94fae9a0c6d830aca023dafa827fe79833d561f5d1302826043`.
The newly used undefined color-submit symbol is explicitly accounted for.
Sixteen GNU links test four layouts and all four relocation bindings,
including HI/LO carry boundaries. ROM-backed layout metadata is test-only.

Guest tests cover **2,050 cases /6,150 executions** of original/raw/padded
code with complete states and access traces equal.136/143 root words are
visited; the remaining words are still compared literally. Actual output
measurements observe all256 byte values. Live callback mutations, accepted
and rejected color priorities, two stack phases, conversion-control restore,
guest aliases/nonfinite/out-of-range conversions and112 original/padded
access-cut pairs pass. The nontrapping FCSR model is bounded, not hardware
FPU emulation or portable C semantics for invalid casts.

The real45-word parent executes **864 cases /2,592 runs**, visiting38 words.
An enabled callback still runs before destruction when its lifetime is
negative; disabled slots and timer gates are separate cases. The actual19-word
color provider executes in every enabled case and all19 words are visited.
Original104-word sine and24-word wrap run together in16 cases/48 executions,
visiting93/24 words. Runtime globals are varied explicitly, not initialized
from absent file-backed values. This is not whole-game or hardware acceptance.

Native SDK32 checks use four separate translation units: actual root, actual
C parent, actual C color-provider body, and bounded observers/callbacks.
**844 cases/profile at O0/O2/O3 =2,532 runs** pass strict aliasing, LTO,
trapping UBSan and float-cast-overflow checks. The provider body is only renamed
behind an argument observer; the actual destroyer is a `void*` observation
boundary and is not executed. Real allocated storage receives the constructor's
float-array payload copy. Guest-only aliases and undefined cast inputs are
excluded. A C seen[256] assertion verifies actual output coverage.23 SDK pins,
24 effective ABI rejection controls under IDO/native32, and8 ordinary defined
C behavior controls pass; no signal, timeout or invalid access earns credit.

## Shared-header impact, complete image and repositories

All actual C recipes are mapped to a conservative include closure. The repair
affects **200 owners /207 IDO invocations**; all are rebuilt in isolated and
production Make with their existing profiles. All1,455 recorded objects are
audited.1,449 non-root whole objects are byte-identical. Five others refresh
only `.mdebug`: debugger_258ED0, done/game_75810, done/game_75950,
libultra/audio/init_128D0 and libultra/gu/sinf. Every code/data/pool/relocation,
named symbol field and NOBITS geometry is fixed. Those sections have no linked
image contribution. No dependent object is excluded.

The fresh1,454-input original-substitution link, complete independent predictor
and actual production image agree: **382 changed bytes =380 code +2 function-
size metadata**, no permutations/growth/exclusions.5,947 other named functions
and189,088 protected bytes across720 owners remain fixed. All13,953 frozen
production inputs are freshly rehashed. The expected12 changes are four source/
header files, the root object, five audited metadata objects, ELF and independently predicted linker map. The
whole guard ledger, all conversion rows and denominator remain unchanged.
Production ELF SHA256: `cbc8ea4e20aee8ef3c5deb332ed55c05cdc32b5a61788ad7e4807cde74a57b3b`.

Public `game_color_phase_callback_151621b8_match` provides six focused checks.
Both tools namespaces pass freshly before and after installation. Shared32
smokes pass in both namespaces and10,280 prior helper/fixture hashes are fresh.
The200-owner Make/link and unchanged broad suites are explicitly reused in
focused public replays, not relabeled fresh. The canonical compiler context
pins1,999 source/header/reference files and writes no build outputs there.
The real dirty sibling's358 files/status remain intact. Private qualification
bank: `8fcf845d1aee5164119167c1d102cb53d71243ff423d7c5e8dfd322b661488cc`, 988 members independently
read back before adoption. Sources, baselines, ROM, saves and prior banks remain.

Graph reconciliation retains all100,597 old IDs and existing neighbor/provider
annotations; it is scoped AST reconciliation, not a full-corpus extraction.
Ordinary shrink refusal is retained without force, and actual commit-hook
producer processes must finish before the staged graph is published. Tools are
committed before the consumer's exact pin. Root README receives aggregate rows
only. No push, host-port/Release mutation or Claude call is performed.

- [x] Recover the143-word callback with its actual void registry interface.
- [x] Correct the canonical submit declarations and audit all affected owners.
- [x] Qualify both padders, guest/native boundaries, full image and both tools namespaces.
- [ ] Continue remaining Game matching toward total90%;39 more at this denominator.
- [ ] Preserve N324's uncredited type/copy boundary and finish the27-symbol/span audit.
