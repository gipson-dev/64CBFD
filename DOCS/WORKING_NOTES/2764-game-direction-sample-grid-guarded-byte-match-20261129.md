# Direction sample grid guarded byte match - 2026-11-29

Accepted production is **4,744 / 5,528 (85.82%) total**, **4,071 / 4,855
(83.85%) Game**, Init **492/492**, Debugger **181/181**, zero drift and **784
different**. One exact C function is added; conversion rows and denominators
are unchanged. **232 more** reach 90% at **4,976 / 5,528**. The goal remains
active. Tools commit `0f17d551f5e870126350c3c45ff10a902fcee6a4` was committed before the consumer checkpoint.

`func_150124A0`, owner `game_3F820`, restores a 30-sample collision grid and
its six-byte effect payload from a false zero-return placeholder. Its **157
body words / 628 bytes** match retail, with **three separate zero alignment
words** in the **160-word / 640-byte slot**, VA `0x150124A0..0x15012720`,
ROM `0x3F950..0x3FBD0`. The unchanged compiler profile is **O2/g3**.

Semantic C emits **156 words**. **18 fail-closed guards** normalize a closed
F28/F30 role exchange, two independent opening-address instructions, the
coalesced row load, independent coordinate scheduling and the outer branch
displacement. One guard inserts the corresponding V1-to-S0 register copy;
there are **no omissions**. Three rows validate relocation metadata, including
the moved D_800DCA30 HI16. Instructions come from the recovered C, its explicit
register/scheduling transformations and the single register copy. Retail
words are the independent comparison oracle. Raw C is not claimed byte-exact.

The **248-byte frame**, all GPR/FPR saved lifetimes, hit homes `SP+D8/DC/E0`,
payload `SP+BC`, and row-pointer home `SP+B0` match. Each of three configuration
rows supplies ten 16-byte samples. The first RNG result is used as an
**unsigned32 remainder modulo 13**, after which the heading byte at config+12
is read fresh. A second RNG result supplies the pitch. Four cosine-table calls
build each ray from `(0,300,0)`. Collision failure clears XYZ. Success uses
the snapshotted scale for `x*scale`, `(y-300)*scale+300`, and `z*scale`, with
retail's X/Z/Y store schedule. Each fourth record word remains untouched.
The factory receives `(300,-1,7,0,0,6,255,0)`; a non-null result receives the
three signed16 payload values **20,50,0** at offset 0x28.

The supported ABI is **void(void)**. The complete original 38-word parent
`func_1500ED80` executes its target JAL at `0x1500EE00` and does not consume
V0/F0. Its incidental channels reach its return, which is not turned into
an invented C result. The existing parent declaration is void. A local void
prototype now makes the target interface explicit in the active parent C.
All three parent functions and its complete padded object are unchanged.
No absence of computed callers or historical source spelling is claimed.

The RNG keeps its existing signed32 header; the unsigned use is explicit in
this caller. The existing `struct260 *` factory return type is retained.
The collision provider is still opaque behind its recovered 15-word ABI;
pinning its 617-word retail window is not whole-provider execution. The cosine
provider's complete 27-word original window is additionally executed.

Symbol-table SHN_ABS status is distinguished from physical data backing.
Scale `D_80096570` (`0x3F7851EC`), three 16-byte configurations at D_8009F920,
and the 65-word cosine table at D_8009A220 are backed by the protected initialized
Game-data image. Runtime output D_800DCA30 and end alias D_800DCC10 have no
initialized ELF payload. Their address difference is **480 bytes**; no output
zero-initialization guarantee is invented.

Per selected-tools-root preinstall replay:

- **444 guest executions / 148 cases** compare original, raw C and guarded
  streams against an independent binary32 model. Original/guarded complete
  memory, registers, FPRs, HI/LO, accesses, calls and arithmetic traces agree.
  **142 sampled access-cut pairs** compare literal prefixes. Additional
  **96 executions** connect the actual cosine provider. Cases cover unsigned
  RNG boundaries, all collision outcomes, factory failure, fresh heading
  mutation, cached scale, stack phases, signed zero, subnormals, infinity,
  NaN payloads and four masked-SSE rounding modes. Three guest mutations fail.
- **384 complete original-parent executions** cover its 38-word body, the
  original target JAL, both child outcomes and the other 16-word provider ABI.
  Original/guarded literal state agrees, and raw C has the same public result.
- **201 SDK32 executions**, 67 each at O0/O2/O3, compile the exact semantic
  body with a separate caller TU, strict aliasing, LTO and trapping UBSan.
  They check helper arguments, all sample outputs, retained record words,
  factory arguments and payload values in the native endian layout. Three
  full-source mutations fail. Native cases use finite values; artificial
  physical stack/global overlaps are not portable native claims.
- Both complete-owner padders and actual GNU Make agree. All two target-owner
  neighbors, all three parent functions, pools and old guards are preserved.
  **72 stale-word/relocation controls** reject altered inputs. **16 actual GNU
  links** cross four data HI16/LO16 seams and four entry placements, preserving
  the output/end alias relation. Guarded and original bindings agree; raw
  links equal their independent relocation prediction.

The independent original-ASM owner and the compiled/guarded owner produce
the same full ELF. The strict byte prediction accounts for **516 changed
bytes: 490 code and 26 metadata**, with zero exclusions. Target symbol size
changes from **12 to 628**. The explicit adjacent symbol/string swaps are
`D_800DCA30 <-> D_8008F810` and `D_8009F920 <-> D_80096520`; all other named
definitions, bodies, addresses, extents and string multiplicities are intact.
All **189,088 protected Game-data bytes / 720 owners** remain exact.

The packet contains **17 task files and 21 immutable qualified snapshots**.
Each tools root passes four fresh preinstall checks and three final installed checks,
with selected-root imports/data audited. Native Windows checks **4,715 inputs
and 4,286 baseline snapshots** before each replay using fresh nonce/hash-bound
receipts; the complete WSL fallback remains. Installed checks execute the
actual ELF **148 times per root**, separately identifying nine fingerprinted
original report reuses per root. Unchanged qualification reuses are not fresh executions.

Final review identified the table as quarter-wave cosine (1.0 at index zero,
0.0 at index 64). The C locals now use the neutral names `headingX`, `headingZ`,
`pitchY`, and `pitchRadius`. A bijective identifier-only/EOF normalization was
recompiled: every raw function, relocation, pool and non-debug section is
identical. The original seventeen snapshots and all initial receipts remain;
four final source/native/normalization snapshots supplement them. Earlier
preinstall checks are explicitly reused across that measured identity. Both
final installed suites additionally run **201 fresh SDK32 executions per root**
on the exact final body, alongside the **148 actual ELF/model executions per
root**. Legacy `sine` fixture/report labels denote the cosine helper, not a
different provider. The already-published retained graph is accounted by one
explicit auxiliary SHA during final qualification; no graph/image byte mask
or frozen-baseline edit is used. Final production still equals the same strict
predicted ELF, SHA256 `4a277081caf5d1d48dbf48f09ee80eff6cc421c3286329130e06ace0e3fcf452`.

One bounded, tool-free Claude consultation proposed address hoisting. A
controlled compile confirmed its frame effect but rejected the broader root
cause claim because IDO already hoisted the addresses. Codex independently
reconstructed the homes and verified the final register/scheduling closure.
An early replay was deliberately stopped and discarded; the completed replay
receipts supply acceptance. Frozen inputs and the dirty real tools sibling
are preserved. The host applicability audit is read-only; Release remains
frozen, with no host build or launch. No hardware FCSR/trap or gameplay
acceptance is inferred from masked-SSE/model agreement or static word identity.

Graph refresh retains incoming IDs, qualification fields and declaration
classification, including after the actual commit-hook producers terminate.
The accepted immutable bank and next original-function handoff are kept in
`conker/build/game-direction-sample-grid-150124a0-private/`. Consumer and tools
are committed locally; no push is performed. README receives aggregate rows
only. Continue the 90% Game matching push from the sealed bank.
