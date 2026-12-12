# Plane-slope solver guarded match - 2026-12-12

`func_1510E388` in `conker/src/game/generated_13AE20.c` replaces its zero-return
placeholder with a semantic plane-slope solver. Its complete **171 words /
684 bytes at 1510E388..1510E634** match retail, with the original **40-byte
frame**, **126 direct words** and **45 expected-word guards**. No words are
inserted or omitted, no alignment or placeholder rows are retired, and all
124 previous owner guards remain an unchanged prefix. The other four raw and
padded routines, their bindings and pools remain fixed.

The routine accepts either a packed three-vertex signed-halfword array or
three vertex pointers; packed input takes precedence. Both-null input writes
two zeros and returns zero. The recovered loop preserves all six attempts,
including reversed edge order and retail's unconditional sixth-attempt
failure. The successful result retains the original single-precision
numerator, denominator, output order and zero handling. Its API matches the
existing caller: `s32(void *, void *, f32 *, f32 *)`.

The initial draft reused an edge variable for the result and emitted 173 words
with a 48-byte frame, including an unused F24 save/restore and zero in F26.
A separate result local emits 171 words/frame40 with F20/F22/F24 and no F26.
That source-lifetime distinction is measured; the compiler's internal
coalescing mechanism remains a hypothesis. Uniform coordinate expressions
are retained instead of asymmetric reshaping for one additional direct word.

Production totals are **4,956 / 5,527 (89.67%)**, Game **4,283 / 4,854
(88.24%)**, Init **492 / 492**, Debugger **181 / 181**, zero address drift
and 571 still different. The user raised the active objective to **95%**.
The current threshold is **5,251**, so **295 more** qualified matches are
needed. The main README changes only its two aggregate rows; function detail
belongs in this note and the working indexes.

The complete 562-path symbolic comparison observes stable input reads,
ordered output writes, returns, incoming argument homes and all saved
GPR/FPR/SP/RA state. All 171 instructions are reached in both streams.
Read-only public objects may overlap; independent finite multiplies and
equality operands may commute, with no floating reassociation. Private-frame
and parameter-home aliases, concurrent changes, MMIO, enabled FP traps and
FCSR behavior are outside the ordinary-source proof. Fourteen deliberately
incorrect instruction streams fail before guard derivation.

The initial symbolic private spill abstraction used reversed physical FPR
pair words. The stopped helper and receipts remain preserved. The corrected
o32 model stores the odd high word first, and normalization13 freshly reruns
all 562 paths and 14 controls with identical guards. Concrete guest execution
uses the existing physical-pair oracle independently.

Direct guest checks run **5,768 cases / 11,536 executions** against original
and raw output, comparing all **264 public bytes**, returns and restored
state. They cover both input formats, both-null input, packed precedence,
signed-halfword extremes, degenerate and nearly collinear triangles, repeated
and noncontiguous pointers, public aliases and SP phases 0/8. All 171 words
are reached. An initial fixture overlapped the shared oracle stack; its stopped
probe is preserved, geometry moved to disjoint addresses and the full suite
reran. Literal original/padded checks cover eight complete runs, **405 fired
access cuts** and **68 private-frame/home aliases**, with full RAM, GPRs,
FPRs, HI/LO, condition, events, calls and visits equal. Those private-alias and
fault checks are binary-only, not portable C claims.

Both complete five-function padders equal independent original-assembly
substitution. Sixteen GNU rebased links preserve all leaf words; this leaf
has no external bindings. Ninety stale expected words, two stale bindings
and three replacement/placeholder controls fail. The generic/generated
symbol-alias audit finds no difference. No rodata or literal pool is added.

Eight real SDK pins and **38 effective IDO/native type or layout rejects**
qualify the interface. Positive probes have no diagnostics. Stopped fixtures
are retained: IDO warned for a missing terminal newline and accepted a
negative array bound with warning654. Final SDK18 uses the preceding suite's
duplicate-switch-case pin idiom, which both compilers reject on a wrong pin.
No production compiler flag or header changes were needed.

The full-ROM inventory finds **five direct JALs**, at ROM **13B150, 13CCE4,
16AC1C, 16B9E0 and 19FB00**, and no aligned pointer literals. Two were absent
from the tracked assembly search because their original nonmatching files
are ignored; both are independently bound to ROM. `func_1513E2AC` remains an
active, unchanged GLOBAL_ASM caller. The previously unlisted original
`func_1513D6FC.s` is an additional hashed input, not a source conversion.

Connected checks execute the complete unchanged **43-word `func_1510F820`**
in **12,288 cases / 36,864 executions**, plus four original **13-, 10-, 10-
and 18-word call windows** in **5,760 cases / 17,280 executions**. Original,
raw and padded streams agree at every root entry/exit, including **284-byte
boundary wires**, saved registers and continuations. The complete caller
reaches 42/43 words; its preserved duplicate divide at word34 is unreachable.
All 171 solver words are reached. All five sites provide two distinct aligned
outputs beyond the child's argument homes. Live T0, F12/F16 and signed
counter continuations are checked. The four outer parents are inventoried
and tested through their call windows; full execution of those parents is
not claimed. Frozen ELF/leaf lookups are cached after hashing, avoiding repeated
ELF parsing. The superseded owned read-only process and phase8 observation
buffer correction are recorded separately.

Native checks execute **7,332 unique cases per O0/O2/O3 profile**: **1,700
direct plus 5,632 complete-parent cases**, for **21,996 positive executions**.
They use the actual root and caller C in two typed translation units, real
SDK headers, strict aliasing, UBSan traps, O2/O3 LTO, disabled FP contraction
and fatal cross-unit type mismatch checks. All 16 defective C or caller
variants fail at runtime. Four process-private pages are reserved with
NOREPLACE; no other process mappings or settings are changed. Original guest
wires are expanded fully from exact deltas and compared byte for byte without
masks or hash-only acceptance. Native calls use valid typed objects; mixed
halfword/float overlaps and private-frame aliases stay in binary guest checks.

The isolated actual Make uses the unchanged three-stage O2/g3/mips2/o32
profile and one IDO compile. Normal production Make executes its complete
**704-IDO dependency plan** with no force-old overrides. The actual image
equals independent original-assembly substitution and a complete predictor:
**499 changed bytes = 497 code plus two function-size bytes**, zero growth,
zero symbol permutations and **zero exclusions**. All 1,455 objects are
audited, with the other 1,454 whole-byte fixed. All **5,947 other named
functions** and **189,088 protected bytes across 720 owners** remain fixed;
original ASM, headers, profiles, layouts and progress rows are unchanged.

The accepted ELF SHA-256 is
`f0f40e9d2de334f62ba575742a0facfbcc69ac63da265581ede26ba7e629cd0c`.
The complete selected padded owner SHA-256 is
`e3fe26a90817c74bd4f9e6c451ba165a5e3b4fe6e809bb14a7bddf2be29b520f`.

The reusable tools family `game_plane_slope_solver_1510e388_match` has 17
files and seven focused roles, freshly replayed before and after installation
in embedded tools and an independent sibling overlay. Shared checks pass in
both namespaces; 10,544 prior Python/JSON helpers are freshly fingerprinted,
and prior broad semantic suites are explicitly reused under those hashes.
All 358 dirty real-sibling states are preserved.

The first seal36 pre-install replays passed six roles but stopped in the
native-vector role because the package checked the runtime section identities
without writing the required runtime-identity receipt. Final seal46 writes
that freshly checked metadata. Both namespaces rerun all seven roles under
the corrected seal; the solver source, guards and selected ELF are unchanged.
The stopped package, receipts and failed logs remain banked separately.

The ordinary Graphify update is attempted and its actual result retained.
If it fails closed, the scoped current-owner/tool AST reconciliation retains
all **102,769 previous IDs** and all **33 N327 interior annotations**. It
covers the five current C definitions and 16 new Python helpers, not a full-
corpus extraction. Prototypes and historical references remain distinct.

The read-only sibling-host sample remains an empty generated stub with ROM-
based configuration. Active host build provenance is not established, so an
automatic host source patch is not applicable. Host files, saves and frozen
Release artifacts are untouched; gameplay/hardware acceptance is not claimed.
N330/N332/N339/N344 remain private and uncredited, and the final27 assembly
inventory boundary remains unchanged.

Codex is the sole writer. One bounded Claude Code Pro packet-only analysis
ran with effective tools=[] and MCP=[], no tool use, no provider/model switch
and no repository actions. Packet SHA-256
`09ff49f1066ff38f71068cc9ff31b8c2dc1c5a6c3cfbb0756e4cf29bf24d923e`;
response SHA-256
`6e7f704538844ecee81685996925c96e9e6eac451ab25c08ed6f33785baaf859`.
The zero-literal proposal repeated an existing form; the product-lifetime
proposal was tested, and the independent separate-result experiment recovered
the frame. Suggestions were accepted or rejected only through measured IDO
and semantic checks; no further review calls are budgeted for this function.

Tools are committed before the consumer source, notes and pin. Actual hook
producer processes are observed terminal, ready Make issues zero further
IDO compiles, the actual ELF is freshly recounted and the final bank is
independently read back before the next target. No push is requested.
