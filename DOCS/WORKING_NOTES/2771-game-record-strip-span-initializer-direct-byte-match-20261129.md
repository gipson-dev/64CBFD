# Record strip-span initializer direct byte match - 2026-11-29

Accepted production is **4,751 / 5,528 (85.94%) total**, **4,078 / 4,855
(84.00%) Game**, Init **492/492**, Debugger **181/181**, zero address drift
and **777 different**. One additional C function matches. Conversion rows
and denominators are unchanged; **225 more** reach 90% at **4,976/5,528**.
The wider goal remains active. Tools commit `47938dfee5644c7b4fa45d7698fecd7862a9e5db` precedes adoption.

`func_150156F4` in `conker/src/game_40490.c` replaces its zero-return stub
with the complete vertical strip initializer. The first semantic candidate
directly emits all **134 body words / 536 bytes** under unchanged O2/g3,
with the original **176-byte frame**, saved S0/RA and helper ordering.
There are **zero guards, insertions or omissions**. The body is
VA `0x150156F4..0x1501590C`, ROM `0x42BA4..0x42DBC`; one separate alignment
NOP completes its **135-word / 540-byte slot**, ending at `0x15015910`.

The supported ABI is `s32(DispatchRecord40490 *)`, stride 52. The sole
aligned literal callback pointer is `D_80082E30[44]`, VA `0x80082EE0`, ROM
`0x2279A0`; there is no aligned direct JAL. Original 45-word dispatcher
`func_15013000` supplies the record pointer in the JALR delay slot at
`0x1501307C` and ignores the callback result. Existing typed dispatcher C
and emitted words remain unchanged.

The routine reads mode once and returns 1 without submitting a strip when
mode 11/index < 6, mode 44/index < 7, or mode 38/index < 2. Index comparisons
use the full unsigned word at record+0x18. Other modes bypass these gates.
`D_800BE9F0` is verified SHN_ABS at fixed RAM address with no allocated ELF
backing; that does not imply any initial runtime value.

`func_150A8050(matrix, angleX, angleY, 0)` creates the matrix. Signed 16-bit
coordinates at record+0/+2/+4 are then reloaded into its translation row.
`func_150A7960` transforms `(0, signed16(record+8), 0)` into the second
point. The first point is reloaded from record coordinates after that helper,
preserving intervening mutations. The low byte of the reloaded record+0x18
word supplies the descriptor selector. This callback does not mark record
flags.

| Descriptor offset | Value |
| --- | --- |
| 0 | Low-byte selector |
| 1..3 | Unwritten padding |
| 4..15 | `points[points[0].y < points[1].y]` |
| 16..27 | `points[points[1].y < points[0].y]` |
| 28..31 | Absolute binary32 Y difference |
| 32 | Flags byte, zero |
| 33..35 | Unwritten padding |

The two comparisons are independent. Equal or unordered Y values select
point 0 for both endpoints. Six unwritten bytes remain uninitialized;
the provider copies all 36 bytes. The C uses an explicit private descriptor
view and the existing `struct17` vector, intrinsic `fabsf`, and the provider's
recovered `s32(void *, s32)` ABI. `func_151ACBD4(&packet, 0)` has its return
ignored; the callback returns 1 even when strip allocation fails.

Qualification and production evidence:

- All **31 neighboring functions**, pools and two GLOBAL_ASM entries remain
  unchanged. Both complete-owner padders equal independently assembled retail
  code and the actual five-stage Make recipe. All 134 words emit directly;
  the original alignment NOP is preserved separately. The owner remains
  32 compiled functions / 30 active C definitions.
- **472 guest cases / 1,416 executions** cover unsigned thresholds, signed
  limits, all flag bytes, selector truncation, ties, NaNs/infinities, provider
  return values, staged helper mutations, two stack phases and 46 fault cases.
  Every one of **131 reachable words** executes. The other three instructions
  are redundant block openers with no incoming CFG edge, not missing coverage.
  Original/raw/padded machine state and ordered accesses agree, including
  **96 access-cut pairs** and **256 six-byte padding patterns**. All 36 packet
  bytes, all 16 matrix words and transform arguments compare. Eight effective
  instruction controls detect deliberate width/gate/packet/ABS/return mistakes.
- **144 connected cases / 432 executions**, plus six empty/null callback
  runs, execute original dispatcher 45/45, rotation 83/84, point transform
  40/40 and strip-provider allocation-failure path 37/360 words. Independent
  binary32 matrix, point and packet expressions agree. Trigonometric and
  allocator leaves are explicit contracts. The full strip-success heap path,
  retail trigonometric accuracy, hardware FCSR and gameplay are not claimed.
- **392 SDK32 cases per wrapper/profile / 2,352 executions** compile the
  exact source in separate caller/target/provider TUs at O0/O2/O3 with strict
  aliasing, LTO ABI checks, binary32 SSE and trapping UBSan. Both direct and
  existing C dispatcher wrappers pass. All 30 initialized descriptor bytes,
  matrix words, record state and call arguments compare. Native tests exclude
  indeterminate padding and NaN payload identity; guest tests cover them.
  Eight effective source controls fail as expected.
- **16 actual GNU links** cover entry rebases and signed-LO boundary values.
  Both isolated tools roots pass four fresh preinstall and three installed
  checks with selected-root imports and data proven closed. Installed tests
  execute the actual ELF/object over 944 additional runs and repeat the live
  source native tests. The 181 immutable qualified snapshots are explicitly
  reused. The real dirty sibling Tools checkout is preserved.
- Independent original-ASM and C complete images agree. The strict prediction
  explains **378 changed bytes: 376 target-code bytes and two symbol-size
  bytes**, with **zero exclusions** and no symbol serialization changes.
  Every other function address, extent and body, all old guard bytes and all
  **189,088 protected Game-data bytes / 720 owners** remain unchanged.

Production ELF SHA256:
`ed93a9ed530288d99b2d307102c39207636681bd5418183a92950b021ca18aef`.

Claude calls: 0 for this routine. Graphify uses scoped AST refresh with old-ID
retention and current-definition review after observing actual commit-hook
writers terminal. Host applicability is sampled read-only; Release stays
frozen, with no host change/build/launch. Read the ignored N120 bank's
final-checkpoint.json and RESUME_HERE.md for exact commit and next-target pins.
Keep `func_1514EECC` parked. The 90% goal remains active; no push is performed.
