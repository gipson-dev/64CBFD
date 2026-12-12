# Double-bank quad renderer guarded match - 2026-12-12

`func_1510E120` in `conker/src/game/generated_13AE20.c` replaces its
zero-return placeholder with a semantic SDK graphics renderer. Its complete
154-word / 616-byte routine at `1510E120..1510E388` is byte-exact after 116
relocation-aware guards. The 40-byte frame, saved-register lifetimes, helper
calls, public read/write order and captured opacity lifetime are preserved.
Thirty-eight words already occupy their retail slots directly from IDO C.
There are no insertions, omissions, alignment words or retired guard rows;
all previous CSV bytes remain an unchanged prefix. The other four functions,
their bindings and pools remain byte-identical.

The routine skips inactive records, prepares the selected matrix bank, emits
its matrix command, reloads the texture cache through the resource provider,
clears culling, calculates view alpha and emits two triangles using the selected
vertex bank. Matrix coordinates retain their original X/Z/Y load order. The
resource priority is `0x3E`. Opacity is captured before the alpha provider, and
32-bit multiplication/rounding retains retail wrapping. The callback has the
actual descriptor API `Gfx *(Gfx *, void *, s16)` and typed matrix, resource and
alpha providers. The recovered address names remain unchanged; comments describe
the observed behavior without assigning speculative game names.

Production totals are **4,955 / 5,527 (89.65%)**, Game **4,282 / 4,854
(88.22%)**, Init **492 / 492**, Debugger **181 / 181**, zero address drift and
572 still different. **20 more** byte-exact C functions reach the current
90% target of 4,975. The root README changes only its two aggregate rows;
implementation detail belongs here and in the working indexes.

The selected source, original ROM words, frozen inputs, failed experiments and
all qualification receipts live in the private
`conker/build/game-next-function-1510e120-n350-private` bank. The reusable tools
family is `game_double_bank_quad_renderer_1510e120_match`, with seven focused
roles, independently replayed before and after installation in the embedded
tools namespace and a separately owned sibling overlay. The actual sibling
tools checkout retains all 358 pre-existing dirty states. Shared checks pass
in both namespaces and 10,525 prior Python/JSON helper files are fingerprinted;
older broad semantic suites are explicitly reused under those hashes.

The all-path symbolic proof compares the raw and original 154-word routines
over 13 paths at four alias-preserving global rebases. Every ordered public
read supplies an independent value; helper calls may mutate public state,
volatile registers and outgoing homes. Unescaped private spills may differ.
Fifteen effective semantic defects are rejected before deriving guards. Both
whole-owner padders equal independent substitution of the original assembly;
16 GNU rebased links check all seven external bindings and signed-low carries.
The checks reject 232 stale words, two stale bindings and three replacement,
insertion or placeholder defects.

Twenty-four SDK/layout pins and 92 effective IDO/native type rejects qualify
the callback, descriptor, `Gfx`, `Mtx`, `Vtx` and providers. The actual descriptor
row 75 at `8008C3E4` registers this callback at `8008C3EC` with mode 1. The
complete 69-word constructor and its two original 18- and 10-word calling
windows run 2,056 cases / 1,028 constructor calls, including all 256 first
type bytes and allocation failure. Successful construction produces kind 0
or 1. These are bounded caller-window checks, not full execution of the two
constructor parents, and do not prove that arbitrary later writes cannot
forge another kind.

Defined portable C is claimed for inactive records or active records of factory
kind 0/1. An active malformed kind uses an uninitialized private alpha home in
the original binary; such cases are exercised only by binary checks. Expected
native diagnostics for `alpha` and the parent mode homes are narrowly recorded;
no invented default value changes the recovered source.

Direct guest checks run **1,960 cases / 5,880 executions** across original, raw
and padded streams, comparing all **2,657 public bytes**, helper entry/exit,
return, saved GPR/FPRs, SP and RA. Both raw and retail reach 153 of 154 words;
the original duplicate owner load is unreachable and retained. Literal binary
checks cover 390 fired access cuts, twelve private-frame output aliases and a
saved-RA control, with complete RAM, registers, HI/LO and ordered accesses.
Private-stack aliasing and faults are not generalized into a portable C claim.

Connected guest checks execute the complete unchanged **348-word
`func_151674F8` parent**, actual **47-word `func_15168F84` range helper** and
actual registered **13-word `func_1510E634` after-hook**. They run **590 cases /
1,770 executions**, invoking the root 576 times per stream through both real
JALR sites `151677F8` and `151678B0`, and compare **11,075 public bytes** plus
root entry/exit continuations. Parent coverage is 340/348 words; eight optional
hook/list/dead words are not reached. Valid-kind root coverage here is 151/154;
the direct checks provide 153-word coverage. Explicit descriptor fixtures also
exercise modes 0/2; the actual registration remains mode 1. Three defective
caller variants fail. The outer six callers are inventoried, not fully executed.

Native checks use the actual root, parent and range C in two typed translation
units, exact original guest addresses and exact event wires, with no retained
byte masks or hash-only comparison. **1,574 cases per O0/O2/O3 profile** comprise
1,444 direct and 130 full-parent cases: **4,722 positive executions** and
**4,556 event snapshots**. Strict aliasing, UBSan, O2/O3 LTO and fatal cross-unit
type mismatch checks pass; all 15 defective C or caller variants fail at runtime.
Thirteen process-private pages are reserved without replacing existing maps.
The native after-hook fixture alone changes the legacy `u8[]` matrix declaration
to `Mtx` and takes its address. An independent IDO compile proves all five MIPS
bodies and bindings unchanged and accounts for every non-debug section: the
only symtab change is one byte encoding the undefined matrix symbol's size
0 to 64. Production source does not receive this fixture-only address view.

Private actual Make and normal production Make use the unchanged O2/g3/mips2/
o32 profile. The normal dependency plan executes **704 IDO compiles** without
force-old overrides. All 1,455 recorded objects are audited: only this owner
changes, the other 1,454 remain whole-byte fixed, and all progress rows, original
ASM, headers, layout and profiles remain fixed. The actual ELF equals an
independent original-assembly substitution and a complete image predictor,
with **539 changed bytes: 482 code plus 57 metadata bytes**, three closed named
symbol permutations, zero growth and **zero image exclusions**. All 5,947 other
named functions and 189,088 protected bytes across 720 owners remain fixed.

The accepted ELF SHA-256 is
`c978725d4d01ce5afcdc16ded80a3242c1f68ddad40ce5db0ca92e7dc24f267c`.
The selected padded whole-owner SHA-256 is
`4ab8823b4a6450448e9a70222c739b98f789db28e58eda76d16f5ba5c50c59a1`.
Private candidates N330, N332, N339 and N344 stay uncredited. The final 27
assembly inventory remains closed.

The ordinary Graphify update is attempted and its real result retained. If it
fails closed as before, the scoped AST reconciliation retains every one of the
102,614 previous IDs and all 33 N327 interior annotations. It covers the current
five-function owner and all 18 new Python helper files; it is not a full-corpus
re-extraction. Current definitions, prototypes, unresolved references and the
working-note relation are qualified separately.

The read-only sibling-host audit finds an empty generated scene stub and ROM-
based recompilation configuration. Active host-build provenance is not
established, so automatic host source replacement is not applicable. No host
files, saves or frozen Release artifacts are modified. Hardware/FCSR behavior,
deep provider implementation and visible gameplay acceptance are not claimed.

Codex owns all writes. Claude calls: **0**. Tools are committed before the
consumer's matching source, documentation and tools pin. Actual hook producer
processes are observed terminal, normal ready Make is checked for zero further
IDO invocations, the actual ELF is recounted, and the final bank is independently
read back before advancing to the next function. No push is requested.
