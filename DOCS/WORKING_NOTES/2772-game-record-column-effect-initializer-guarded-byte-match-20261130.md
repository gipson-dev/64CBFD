# Record column-effect initializer guarded byte match - 2026-11-30

Accepted production is **4,752 / 5,528 (85.96%) total**, **4,079 / 4,855
(84.02%) Game**, Init **492/492**, Debugger **181/181**, zero address drift
and **776 different**. This adds one byte-exact C routine. Conversion rows
and denominators are unchanged. **224 more** reach 90% at **4,976/5,528**.
The wider goal remains active. Tools commit `6c8ff51928568d2f1e2301d49cbd8f4aae22eefa` precedes adoption.

`func_15013778` in `conker/src/game_40490.c` replaces its zero-return stub
with a complete column-effect and positional-sound initializer. The body is
**125 words / 500 bytes**, VA `0x15013778..0x1501396C`, ROM
`0x40C28..0x40E1C`, with no alignment words. It retains the **200-byte frame**,
saved S0/RA, original stack layout and unchanged O2/g3 profile. **108 words
match directly; 17 expected-word guards normalize one closed opening
schedule**, including six relocation-bearing rows. No words are inserted
or omitted. Every instruction originates in the complete semantic C body.

The supported ABI is `s32(DispatchRecord40490 *)`, stride 52. The sole
aligned literal callback is `D_80082E30[34]`, VA `0x80082EB8`, ROM `0x227978`.
No aligned direct JAL targets it. Original 45-word `func_15013000` supplies
the record pointer in its JALR delay at `0x1501307C` and ignores the result.
The existing typed dispatcher and its emitted body are unchanged.

A signed 16-bit height at record+8 gates the entire operation. Zero returns
1 immediately. Other heights produce a float diameter by doubling the signed
value and a binary32 reciprocal. The routine snapshots signed position
halfwords, signed width at +6, two float rotations at +0xC/+0x10, zero and
the two physically backed float words `D_80096640`/`D_80096644`.

| Payload offset | Value |
| --- | --- |
| 00..08 | Three snapshotted signed-coordinate floats |
| 0C..14 | Transformed `(0, diameter, 0)`, scaled by its saved reciprocal |
| 18 | Signed height doubled as float |
| 1C | Signed width from record+6 |
| 20..24 | Two original rotation floats |
| 28 | Zero float |
| 2C..30 | Two backed parameter words |

All **52 bytes / thirteen floats are initialized**; there is no copied padding.
`func_150A8050` builds the rotation matrix and `func_150A7960` transforms the
column axis. The saved reciprocal survives both helpers. Factory arguments
are `(300,-1,0x19,-1,0,0x17,52,255,0)`, with the legacy pointer-typed size word
preserved explicitly. A successful allocation receives the full payload at
result+0x28. No record flag is set by this callback.

Sound submission is independent of effect-allocation success. After the
factory and optional copy, signed height and coordinates are reloaded from
the record. Sound `0x67C` receives X, wrapped signed16 `(height+Y)`, Z, 12000,
the doubled height, signed division by two truncated toward zero, callback
address `func_1000EF40`, null data, zero, flags 8 and zero pitch. The existing
sound ABI narrows doubled height to u16 and carries the callback as an s32
address word. Native providers verify both conversions and the actual native
function pointer; guest tests verify the complete emitted argument words.
All paths return 1, including a rejected/full sound queue.

The first source screen emitted 127 words with the correct frame but a
duplicated early-return shape. Wrapping the work in a positive height gate
recovered 125 words. Moving the factory-result declaration before the payload
restored packet SP+0x90, matrix SP+0x50 and reciprocal SP+0x4C. Expressing
diameter as multiply-by-two emits the original ADD.S; reversing the integer
height/Y source operands recovers retail's commutative ADDU order directly.
Formatting the final source leaves every raw word and relocation unchanged.

The derived opening permutation preserves all producers before consumers,
diameter store/reload order, both coefficient HI/LO identities and their
relative memory-access order. Only independent constant setup and A0/A3
argument setup move. No branch or call lies in the transformed region.
Derivation finishes before retail lookup; replay tests prohibit original-word
reads during derivation and verify every guard's words and relocation rows.

Qualification and production evidence:

- All **31 neighboring functions**, pools and two original GLOBAL_ASM entries
  remain unchanged. Both complete-owner padders equal independent original
  assembly and the actual five-stage Make recipe. **68 stale-word/relocation
  controls** reject altered guards. **16 actual GNU links** cover entry rebases
  and signed-LO seams. The owner remains 32 compiled functions / 30 C definitions.
- Both coefficient symbols are SHN_ABS yet have physical `.game_data` backing,
  checked at their actual addresses against pristine ROM. Symbol tags alone
  are not treated as evidence of missing backing or fabricated runtime values.
- **704 guest cases / 2,112 executions** cover signed dimensions and widths,
  odd negative division, coordinate overflow/wrap, all flag bytes, two stack
  phases, staged helper/factory mutations, aliases, IEEE values and 21 faults.
  All **125 words** execute. Raw C and retail public effects agree; original
  and guarded complete machine state/access traces agree through **115 access-
  cut pairs**. All 52 copied bytes compare. Eight effective instruction controls
  detect deliberate gate, width, reciprocal, class, copy, sound and return errors.
- **240 connected cases / 720 executions**, plus six empty/null callback runs,
  execute original dispatcher 45/45, target 125/125, rotation 83/84, point 40/40,
  factory 47/49, memcpy 11/11 and sound-queue 91/109 words. Independent binary32
  matrix/point/packet and queue-memory models agree. Queue index 0/31/32,
  allocation success/failure and queue success/drop/full paths are covered.
  Trig, allocation, zeroing, cents-ratio and queue-provider leaves remain
  explicit contracts. Actual audio hardware and callback execution are not claimed.
- **629 SDK32 cases per wrapper/profile / 3,774 executions** use exact source
  in separate caller/target/provider TUs at O0/O2/O3, strict aliasing, LTO ABI
  checks, binary32 SSE and trapping UBSan. Both direct and existing C caller
  wrappers pass. Full payload, public state and 12 sound arguments compare.
  Eight effective source controls fail as expected. Literal-address aliases,
  faults and NaN-payload identity are qualified by guest tests.
- Each isolated tools root passes four fresh preinstall and three installed
  checks with closed imports/data. Installed ELF/object execution adds 1,408
  runs and repeats live-source native qualification. The 231 immutable snapshots
  are explicitly reused; the real dirty sibling Tools checkout is preserved.
- Independent original-ASM and C complete images agree. Strict prediction
  explains **404 changed bytes: 386 target code and 18 metadata**, with **zero
  exclusions**. Metadata is the target extent 12 -> 500 and the named two-symbol
  serialization cycle `(D_80096644,D_8009CED0)`. All other named definitions,
  addresses, extents, bodies and string multiplicities, old guard bytes and
  **189,088 protected Game-data bytes / 720 owners** are preserved.

Production ELF SHA256:
`a6983acdeeefa2f84fb79cbfd519a8e81678623f94f7fc594631bf61fd900b07`.

Claude calls: 0 for this routine. Graphify uses a scoped AST refresh retaining
prior IDs, with current-definition review after actual commit-hook writers
exit. Host applicability is sampled read-only; no host source/build/launch is
changed and Release remains frozen. Read the ignored N121 bank's
final-checkpoint.json and RESUME_HERE.md for exact commit/graph/next-target pins.
Keep `func_1514EECC` parked. The 90% goal remains active; no push is performed.
