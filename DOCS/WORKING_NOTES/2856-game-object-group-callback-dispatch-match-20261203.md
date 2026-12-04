# 2856 - Object group callback dispatcher matched

`func_15113E54` in `game/generated_13D350.c`, VA 0x15113E54..0x15114050
(prepared 0x141304..0x141500), restores its complete semantic body with
127 words and a 64-byte frame. Seventeen expected-word guards normalize
one closed compiler register-allocation cycle. Four guards carry unchanged
D_800D23C0 HI16/LO16 bindings. No opcode, immediate, memory operation,
branch/delay schedule, insertion or omission changes. Both callback sites
receive the same A0; a control that observes an unpassed second argument
rejects the relation.

## Recovered source and interface

The first pass caches the signed wrapped difference D_800DBEF0 - D_800DBF98
and walks 0xA0-byte objects. It reloads the mutable base D_800DBEF4 and calls
object+0x38 only when flag+0x6F contains 0x40 and byte+0x6E is zero.

The second pass traverses 0x18-byte rows from mutable D_800D23C0 under the
signed comparison of D_80087380. A first packed key with high nibble 2 gates
the row. The count at +2 controls the halfword stream starting at +8;
selected keys use their low 12 bits as object indices. Later eligible
members receive cached signed halfwords +0x5A/+0x5C/+0x5E and word +0x80
before callback. Member ordinal advances across skipped key types too.
The first selected member establishes the cache after an optional callback,
even when its callback is gated. The initially zero cache persists between
rows. Natural repeated table/count expressions retain all retail reloads.

The local view keeps eight inline key words to express the retail row stride.
It does not impose count <= 8. GCC 13+ explicitly treats this trailing member
as a counted stream with per-field `strict_flex_array(0)`, while the IDO branch
retains the same array declaration and identical machine bodies. Positive
native fixtures include ten backed keys crossing into the next row header.
With global `-fstrict-flex-arrays=3`, removing just that field attribute traps
under UBSan; the accepted field form passes. This is the documented GCC
extension, not an ISO C or 64-bit host-layout claim:
[GCC common type attributes](https://gcc.gnu.org/onlinedocs/gcc/Common-Type-Attributes.html).

The interface is `void func_15113E54(s32 unused)`. Retail saves incoming A0
but does not read it. The sole exterior direct caller, `func_15019130` at
0x15019198, passes 1 in the delay slot and immediately overwrites V0 after
return. The local declaration in `game_45B80.c` now agrees with the definition.
Explicit return-form controls did not preserve the 127-word shape. All
emitted V0 behavior is still compared; no intent is inferred from its
incidental final value. No exterior interior entry or aligned entry literal
was found in the read-only census.

## Qualification and limits

- All 127 instructions / 124 CFG edges satisfy the integer allocation
  relation under the explicit one-argument o32 callback contract. Frame,
  saved state, ordered memory accesses and return agree. Independent role
  renaming passes; altered operations and count increments fail.
- Actual table D_80088C90 entry 38 / 0x80088E58 registers `func_151193F4`.
  A fresh authentic 22-word installer window confirms object+0x38, with
  entry 39 as a control. Full 285-word registry execution is not claimed.
  The registered provider's complete 56 original and raw C words read no
  incoming A1/A2/A3/temp value. Its C remains the previously accepted guarded
  body with 32 unchanged guards; it is not described as directly exact.
- Guest: 1,240 cases / 4,960 executions across original, raw and both padded
  streams; all 127 target and 56 provider words visited. Original cases make
  3,700 callbacks, including 1,406 actual registered-provider calls. Helper
  mutations, reloaded globals, signed/wrapped counters, gates, backed long
  streams, aliases and private homes are covered. Another 243 literal
  fault-prefix triples agree; five semantic corruptions fail.
- Native32: 22 SDK/type/layout pins under IDO and GCC, two bad offset
  controls; 1,238 cases at O0/O2/O3 (3,714 executions), plus 1,238 separate-TU
  LTO cases. Strict aliasing and trapping UBSan remain enabled. Five runtime
  semantic controls, wrong arity, and missing counted-field annotation fail.
  Actual provider C executes. Incompatible aliases, unbacked streams and
  private home writes remain guest-only.
- Complete original caller: all 185 words/frame 40, 140 cases / 560
  executions, 72 original target entries / 288 across streams, all 508 page
  counters and 32 ignored-return controls. Its 43 other services are bounded;
  their bodies/full ABIs and the original native caller are not claimed.
- All 254 word controls and 32 binding controls are effective. Twenty GNU
  links / 60 guest rebases cover distinct target addresses and low-half carry
  boundaries, including the actual provider. Actual rebased entry execution
  is asserted, with five global bindings checked independently.

Both complete padders equal independent before-C/original-ASM substitution.
All 33 target-owner neighbors, pools/bindings and 21 jump exports remain fixed.
The caller-owner's 16 raw functions/pools/bindings and entire padded object
remain fixed. Both owners run actual before/selected Make recipes: 16 stages
and four private compiles. Target diagnostics stay identical; the caller's
three existing Warning712 records differ only in literal temporary filenames.

## Production and custody

The independent original reference, both padded images, prediction and
production ELF agree: SHA-256
`810370e311fe276829721d9ecf2e3ea408beda086f5eff0945d7b47b4ceb7c06`.
All 392 changed bytes are accounted for: 390 target-code bytes and two
symbol-extent bytes (12 -> 508). Zero exclusions or metadata permutations.
All 5,948 other named functions and 189,088 protected Game bytes / 720 data
owners keep bytes and addresses. Two production compiles change one padded
object. All 712 objects and frozen inputs are audited; exactly five planned
inputs change: two C sources, ledger suffix, target object and ELF.
Conversion rows, shared headers, original ASM, Makefile and layout stay fixed.

Fresh primary and isolated-sibling suites pass before and after installation;
shared tools-check passes. Post-commit replay, drift controls, immutable bank,
observed terminal hook writers and retained-ID scoped AST reconciliation of
both owners are required for checkpoint closure and recorded in the ignored
evidence bank. The real dirty sibling tools checkout is preserved. No push.
The host sibling has no source checkout here; no host edit, build, launch,
64-bit layout, hardware or gameplay acceptance is claimed. Release is frozen.

Claude budget: 1 attempted, 0 completed. One packet-only Pro review timed out
after 240 seconds without an answer; no findings were used and no retry was
made. Codex independently recovered the natural table-expression shape.
Source screens 1..37, initial fixed-inline view, initial fixture failures and
corrected receipts remain preserved. The final counted view changes no raw
body, binding or pool from the initial 127-word view. Fresh packaged replays
rebuild and link final source, including the dependent caller.

Actual recount: **4,831 / 5,525 (87.44%) total**, Game **4,158 / 4,852 (85.70%)**,
Init 492 / 492 and Debugger 181 / 181, zero drift, 694 different. **142 more**
accepted matches reach 4,973 and 90%. Root README changes only two aggregate
rows. Continue ordinary Game qualification, preserving parked, shared and
handwritten exclusions. Evidence:
`conker/build/game-object-group-callbacks-15113e54-n207-private/`.

Baseline consumer: `523b603436cd42ed6005379e2747fc8fe3d991c7`.
Baseline tools: `4f862f0247b396dd9f76af247523d6aeaeb885d0`.
Selected source SHA-256: `f3dad9b17f695c029fa89258f0fcc270b3a9ea3c46eb99e05b053ac1d6f2e837`.
