# Path-history clipping and wave callback guarded match - 2026-12-11

`func_151CF120` matches its complete **152-word / 96-byte-frame** retail
routine: **85 direct C words and 67 derived expected-word guards**. No
instructions are inserted or omitted, and there is no alignment tail.

The fresh production recount is **4,949 / 5,527 (89.54%)** total and Game
**4,276 / 4,854 (88.09%)**. Init remains 492/492 and Debugger 181/181 exact;
address drift is zero and 578 converted functions remain different.
**26 more** matches reach the current 4,975-function threshold for 90%.
Conversion rows are unchanged. This follows
[Note 2986](2986-game-scaled-point-endpoints-callback-guarded-match-20261211.md).

## Recovered behavior and actual interface

The owner is `conker/src/game/generated_1FA770.c`; original assembly remains
in `conker/asm/1FA770.s`. VA `151CF120..151CF380` corresponds to ROM
`1FC5D0..1FC830`. The original bound routine SHA-256 is
`6ddeaf06aa4cb26e271d927b9a26fc2bdbd448cae6adf26bea810f8b6e19c283`.

The public API stays `s32 func_151CF120(u8 *base)`, registered at index 3 in
the actual eight-entry `D_8008A284` table. The complete original parent
`func_15147740` dispatches this table through its typed byte-pointer API.
Its third JALR is at `15147898`, with return consumption at `151478A0`.
The two other tables have 15 and 18 entries. No shared header, caller,
registry, compiler profile or Make recipe is changed.

The callback captures its state and history-record pointers from owner+0x98
and +0x94. Capacity is an unsigned byte at +0x25; active count, first and
last indices at +0x2C/+0x2D/+0x2E are signed bytes. State and each record
have 40-byte strides. The actual creator `func_151CEAAC` requests 25 records;
`func_15147A80` allocates count times entry size and copies the 28-byte
request into owner+0x10. Thus the real record array occupies 1,000 bytes.

For at least two active records, the function walks backwards from last-1,
wrapping at capacity, and accumulates segment lengths. Once the accumulated
length exceeds the limit, a nonzero segment is shortened by the excess
fraction. Its XYZ endpoint is interpolated from the previous point, and
its length is multiplied by one minus that fraction. Older records are
retired by advancing first with wrap and decrementing active count until
the previous index is reached. The limit is reloaded and accumulation reset.

If at least two records remain, another reverse scan writes each wave
offset as `sinf(phase) * amplitude`. This scan **includes the first record**.
After the sine provider returns, the segment length is read again; amplitude
and phase advance using live constants `D_800AB018` and `D_800AB014`.
Finally the captured state's phase advances by live `D_800AB01C` times the
floating clock `D_800BE9A4`, and the callback returns 1. The parent's integer
clock `D_800BE9E4` is a distinct object. SDK `sinf` takes F12 and returns F0.

## Source and normalization proof

Selected `candidate-v26.c` SHA-256 is
`456b80ea5b971d2abde234ec98829694b88b904db7b12da02e7c8a256fb21d07`.
Its raw function SHA-256 is
`2e2764a696e3e5ddcc53c89fb1b06a2ab84fab9098d733abca71a49536b9ffc1`.
The raw complete owner SHA-256 is
`277568d62bda4c425c8e7fa1065e5b354fde4271d751a6867fd6362efe21d3af`.

The v34 derivation pins all raw words and nine relocations representing five
named bindings before a bijective 152-slot mapping. It accounts for versioned
GPR roles, FP value roles, independent coordinate scheduling, rematerialized
zero roles, three copies of the same path predicate, and an inclusive reverse
loop rotation. A commutative BNE operand exchange is included. The first 19
and final 23 words, stack homes, prologue, epilogue and saved roles are fixed.
Static expression DAGs retain FP operators and operands without reassociation;
comparisons, load counts and ordered stores are checked for clipping and wave
paths. Actual record fields are disjoint across the creator's 25 records.

The old guard CSV is an exact prefix with 67 appended rows, preserving all
238 existing guards for this owner. Both complete padders match an independent
original-assembly substitution. All other 51 owner functions, references and
pools stay fixed. Sixteen real GNU links cover all five bindings and signed
HI/LO carries. Both padders reject 134 stale-word trials and two stale-binding
trials; three replacement/placeholder controls are effective.

## Fresh qualification and production

- SDK checks pin 25 types, widths and layouts, compile the actual typed parent
  and selected body, and reject 72 incompatible IDO/native interfaces.
- Guest checks run 1,104 cases across original, raw and normalized streams
  (3,312 executions), reaching all 152 words. The domain includes capacities
  1 through 8 and actual capacity 25, signed-byte boundaries, both stack phases,
  wrap, clipping and provider mutations. All 2,308 public bytes, results,
  calls and effects agree. Normalized CPU, RAM, private stack and trace agree
  exactly; saved GPRs/FPRs and SP are preserved. All 256 complete access-prefix
  cuts fire and agree. A publicly invisible saved-S0 defect and two raw/binding
  corruptions are rejected.
- Native checks use the original-MIPS-derived vectors in two translation units
  with the actual typed dispatcher. All 1,104 cases pass separately at
  O0/O2/O3 with strict aliasing, UBSan and float-cast-overflow traps, plus LTO
  at O2/O3. Eight incorrect C bodies and two wrong dispatchers fail. Synthetic
  objects have valid 32-bit layouts and disjoint backing outside the stack.
- Connected caller checks execute the complete original 100-word parent in
  820 cases / 2,460 executions. They reach all 99 reachable words, with 32
  root calls, 705 retirements and 345 other observer calls per original stream.
  Word 76 is a pinned unreachable duplicate after an unconditional branch and
  its delay slot; this is not a claim that every parent word is executed.
  Three incorrect registration/forwarding/result controls are rejected.
- Both tool namespaces pass six fresh focused tests before installation and
  six after, using independently owned outputs. Shared checks pass twice;
  10,437 unchanged helpers and fixtures are freshly fingerprinted. Earlier
  broad suites are explicitly reused under unchanged hashes, not called fresh.
  The real sibling's 358 dirty states remain intact.
- Actual private Make, an independent original-substitution link and full
  prediction agree. Normal production runs all 704 planned IDOs with no
  force-old overrides; subsequent normal ready Make needs zero IDOs. All
  1,455 objects are audited, including byte identity of the other 1,454.
  Another 5,947 named functions keep addresses, extents and bodies. All
  189,088 protected data bytes across 720 owners stay exact. Five image
  corruption controls fail. There are zero image exclusions or growth.

Only 478 ELF bytes change: 476 target-code bytes and two predicted symbol
metadata bytes. Production ELF SHA-256 is
`cfd594f2e5fde48405717ca16a5e5b9f90b1f8ba0d4322bffb529c7d6df1f5f7`;
both padded owners have SHA-256
`92c500268ba170a4d3027933fc0a14740ba806079c5e64ad1ec3593508091cc9`.
The selected complete guard CSV SHA-256 is
`3e3feb680f3514143e83ba963767e50c7b8726b60deed286ca574f95b2ae23fa`.

Evidence and read-back banks are under
`conker/build/game-next-function-151cf120-n343-private`. Earlier local fixtures
needed a wrapping-retirement case, byte masking for the larger domain, a valid
phase-step negative body, and explicit STT_FUNC metadata on the independently
assembled reference. The caller fixture additionally establishes the one
unreachable duplicate. Failed attempts remain intact; these fixture repairs
do not modify shared oracles or production C.

## Advisory disposition and remaining boundaries

One difficult FP-zero allocation question used **one attempted/completed**
packet-only Claude Pro advisory, with effective tools/MCP empty and no tool
calls, account/provider/model switch or writes. Packet SHA-256 is
`74d4fa96a12be510218861431175987d803c5e1bbd586ad85deb62a2d26303fc`;
answer SHA-256 is
`0fbd77205a40a8dd131d831d8dec606777a1c2c5436e6ffb49a09d801d4cdb2a`.
The zero-first comparison control compiles identically, so that hypothesis is
rejected. An independently measured initialization-order change gains one
direct word and is selected. The advisory's causal inference is not proof.

Hardware FCSR/exception order, deep sine/retirement/provider execution and
gameplay acceptance remain unvalidated. Access-prefix evidence qualifies the
normalized emitted stream rather than portable C fault semantics. A fresh
read-only host audit finds the corresponding scene callback still a stub;
its config reads ROM, and that legacy sibling is not a Git checkout. No host
source, Release, launch or save change is made.

Graphify is queried before source work. The publication receipt records the
ordinary update's actual result and scoped AST reconciliation retaining every
one of the 101,911 prior IDs and all 33 N327 annotations. This is not a
full-corpus extraction. Tools are committed before the consumer pin; neither
commit is pushed. N330/N332/N339 remain private and uncredited. The final27
assembly inventory stays closed. Continue ordinary Game matching toward the
active 90% goal, with 26 matches remaining at this checkpoint.
