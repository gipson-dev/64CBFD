# 2849 - Actor state update reconstruction and natural C match

Accepted 2026-12-03. `func_15052590`, owner `game_77AD0`,
VA `0x15052590..0x15052760`, prepared image `0x7FA40..0x7FC10`.
The complete routine occupies116 words /464 bytes with a40-byte frame.
Baseline consumer `83b7de92ab62dcdff70a1a776b9d96b5ebf0e1b3`, tools
`fc225ec903440c4cdd8dbb010213b596e300d2a6`.

## Recovered behavior and interface

The zero-return placeholder is replaced with `void func_15052590(struct127 *)`.
It clears actor flag0x80 and submits the two channel effects, handles the
mode/gate and abort exits, advances movement helpers, sets the actor counter,
dispatches the stun/kind path, converts the signed wrapped heading to rotation,
applies the vertical/state health gate, updates the approach value and dispatches
the final state transition. The selector is reloaded between the two channel
submissions, preserving provider mutations and the original access order.

The existing812-byte SDK actor is used directly. Ten field offsets/widths,
actor size and pointer32 layout are checked with both IDO and native32.
`D_800C3654` retains its shared signed-word declaration; an unsigned-character
access reads the first byte as retail does. The unfinished `func_15056B08`
retains its integer address formal, with an explicit32-bit actor-address cast.
These are qualified for the existing32-bit interface, with no64-bit host claim.

The sole C caller, `func_150F34F4`, keeps its local movement view and now declares
the callback with the compatible SDK struct tag and an explicit boundary cast.
Its entire padded object remains identical. Native separate-TU LTO tests the
actual local movement-view typedef at this boundary. It does not establish
whole-parent strict-alias correctness for every use of that local view.

Two unfinished placeholder formals are repaired to make the recovered call ABI
explicit: `func_15054F74(struct127 *)` and
`func_1502178C(struct127 *, s32 slot, s32 index)`. Their existing zero-return
bodies remain unfinished and receive **zero matching credit**. Under retail
g3 the compiler adds respectively one and three incoming-argument home stores.
The full-image audit includes those changes and the12-to16/24-byte extents.
The existing byte-view caller of `func_1502178C` gets a compatible actor cast;
its emitted body remains fixed. No shared header, profile or guard CSV changes.

## Matching and execution evidence

The selected target emits all116 words and named bindings directly from C.
No new guard, insertion or omission is used. The original40-byte frame,
saved-S0 lifetime, call delays and two unreachable duplicate loads are retained.
Original constant-branch CFG analysis proves the loads at `0x15052668` and
`0x15052708` unreachable from the qualified entry; every114 reachable word is
visited. The complete entry census finds five direct callers, two allocated
callback literals (`0x8008601C`, `0x80086058`) and no external interior edge.
The routine has13 JAL sites to12 unique helpers.

Fresh per-tools-root guest tests run1120 cases across four literal streams
(4480 executions), checking helper arguments and boundary observations, public
memory, saved registers, frame and45 fault-prefix quadruples. The original five
JAL/delay windows run100 nested executions. The actual table-load/JALR window
at `0x1504AB10..0x1504AB34` runs eight executions through indices2 and17.
These are original call-window checks, not whole unrelated-parent execution.

Native32 with the actual SDK, strict aliasing and trapping UBSan passes1121
cases plus all65536 headings at each ofO0/O2/O3 (199971 executions).
Another66657 cases pass separate-TU LTO. Eleven source controls must return
comparison exit42; crashes and sanitizer traps receive no credit. A wrong
callback arity is rejected by the LTO type-mismatch control. All four rounding
modes, provider changes, signed zeros, subnormals, finite extremes, infinities
and raw NaN inputs are included. Nonfinite projections compare NaN class rather
than payload. The arithmetic oracle is masked SSE binary32, with24 known-result
and two quiet/signaling-NaN checks; it is **not R4300 exception, NaN-payload,
denormal or hardware trap emulation**. Literal MIPS identity is the exact-word
evidence for the target's hardware behavior.

Both complete padding APIs and22 actual before/selected recipe stages agree.
The ordinary owner retains its five-stage assembly-processing route; generated
49D30 retains no-unroll, and generated11FF10 retains its rodata symbol profile.
All56 unaffected functions in each changed owner and all12 caller functions,
plus every raw/padded pool, remain fixed. Diagnostics before/after are identical.
All116 single-word changes remain visible through both padders (232 controls),
as do all23 binding-site changes (46 controls). Twenty actual GNU links and40
rebased guest executions cover original addresses and independent low16 values
0,0x7FF8,0x8000,0xFFF8 with independently moved calls and globals.

## Production acceptance and continuation

The independent frozen-before-C/original-ASM and typed-placeholder ABI reference,
selected-object link, literal full-image predictor and real production ELF agree:
`f6fcf642f4e0759cff0d95ffd9144eca6daaf410a9bace1a92870e3e178588c0`.
The428 changed bytes include365 target code bytes,11/15 placeholder code bytes,
the three explicit extent changes and five metadata row permutations. Every
byte is predicted with **zero exclusions**. All5946 other named functions and
189088 protected Game data bytes across720 owners remain fixed.

Production Make rebuilds exactly the three changed source owners with their
normal profiles. Two padded objects change; the rebuilt caller object is
identical. All712 pinned production objects and every other pinned input are
audited. Shared timestamps are suppressed only after content hashes prove the
Makefile, headers, layout and complete guard history unchanged. Conversion rows
remain fixed. Shared tools-check and fresh primary/isolated sibling replays pass
before and after installation. The observed322-module tools closure is covered
by the immutable bank and task files. The real dirty sibling remains untouched.

Actual recount: **4824/5525 (87.31%) total**, Game **4151/4852 (85.55%)**,
Init492/492, Debugger181/181, zero address drift,701 different, **149 more**
to reach4973/5525 and90%. The root README changes only the two aggregate rows.
The N200 private evidence packet tracks scoped retained-ID Graphify refresh,
tools-first local commits, committed-bank replay and six drift controls as they
close. This is scoped AST reconciliation, not full-corpus re-extraction.

Claude calls:0. No push, host build, host launch or gameplay acceptance claim.
Host Release, real saves, held candidates and handwritten/shared exclusions
remain preserved. Continue with the smallest eligible ordinary Game routine
after the committed checkpoint closes. The wider90% goal remains active.
