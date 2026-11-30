# Record preset-effect initializer direct byte match - 2026-11-30

Accepted production is **4,753 / 5,528 (85.98%) total**, **4,080 / 4,855
(84.04%) Game**, Init **492/492**, Debugger **181/181**, zero address drift
and **775 different**. One additional C routine matches. Conversion rows and
denominators are unchanged. **223 more** reach 90% at **4,976/5,528**; the
wider goal remains active. Tools commit `8b16eadbc0cdf8c6548b3e12b3f319fdcd331690` precedes adoption.

`func_150139AC` in `conker/src/game_40490.c` replaces its zero-return stub
with a complete preset-driven effect initializer. All **163 words / 652 bytes
emit directly from semantic C**, with **zero guards, insertions or omissions**.
VA is `0x150139AC..0x15013C38`, ROM `0x40E5C..0x410E8`, with no alignment
words. The original **192-byte frame**, S0/RA lifetime, stack layout and
unchanged O2/g3 profile are preserved.

The supported ABI is `s32(DispatchRecord40490 *)`, record stride 52. Its sole
aligned literal callback is `D_80082E30[42]`, VA `0x80082ED8`, ROM `0x227998`;
no aligned direct JAL targets it. Original 45-word `func_15013000` supplies
the record pointer in its JALR delay at `0x1501307C` and ignores the result.
The existing dispatcher and all 31 owner neighbors remain unchanged.

The callback marks record byte+0x16 with mask 4 and snapshots the full unsigned
preset index at+0x18. Low two bits of kindFlags select the area/upper fields:
mode 0/1 uses signed width squared times backed `D_80096648`; mode 2 uses the
signed width/extent product times 4; mode 3 uses area 1 and upper 1000. Modes 0/1/2
form upper from the full signed32 sum of height and Y, without signed16 wrap.
No bounds clamp is added to the retail index. Guest tests qualify emitted
32-bit index wrapping; native tests use valid table indices.

The preset table `D_80095FA0` has **six 56-byte records / 336 bytes**, ending at
the next named data symbol `D_800960F0`. Its complete bytes and the two backed
float words `D_80096648`/`D_8009664C` are verified against pristine ROM at
their actual `.game_data` addresses. All three symbols are SHN_ABS while
physically backed; that tag is not treated as evidence of missing data.
Private structure views state only widths/offsets constrained by retail.

| Payload offset | Value |
| --- | --- |
| 00 | Original record pointer |
| 04 | Selected area |
| 08,0C,10 | Preset value, zero float, selected upper |
| 14..20 | Four preset float words |
| 24,26 | Two preset signed16 code fields |
| 28..3C | Six preset float words |
| 40..42 | Three preset color bytes |
| 44 | Returned u16 sound handle, or zero |
| 48 | Backed scalar word |
| 60,64,65,68 | Zero word, two zero bytes, zero word |
| 6C | Spatial leaf pointer, or null |
| 43,46..47,4C..5F,66..67 | **25 unwritten bytes**, copied without clearing |

All 112 bytes are copied on successful effect allocation, including the 25
unwritten bytes; 87 bytes are initialized. The source uses byte arrays for
unwritten regions and does not fabricate zero initialization. Spatial flag
preset+0x34 controls `func_1510F800(0)` followed by `func_1510FD20` on reloaded
signed X/Z coordinates. The recovered local `void(s32)` setter prototype
matches its provider and leaves every emitted neighbor body unchanged.

The original preset pointer survives both helpers. Sound flag preset+0x33
is reloaded afterward, so provider mutations remain visible. A nonzero flag
submits sound 0x4D at current signed X/Y/Z with `(24000,1000,300,0,NULL,0,0,0)`;
the returned low 16 bits populate the packet. The factory receives
`(300,-1,6,0,10,112,255,0)` through `func_151491F4`. On success, 112 bytes copy
to result+0x28. The input pointer variable is reused only after its last
record read. Both allocation outcomes return 1.

Source screens recovered the original case 2-before-case 0/1 switch order,
then the 192-byte frame by reusing the final result variable. Reversing
equivalent integer operands recovered the final six load-order differences.
The final typed source directly emits all 163 words. Private failed probes
remain uncredited; complete-owner checks caught an over-broad scratch edit
and a private audit-helper address substitution before any production change.

Acceptance evidence:

- **714 guest cases / 2,142 executions**, all 163 words, **212 access-cut pairs**,
  all six retail presets/four modes, all flag bytes, signed limits, index wrap,
  staged mutations, aliases and 41 faults. Original/raw/padded complete machine
  state and ordered traces agree. All 112 payload bytes compare with **256
  distinct 25-byte stack patterns**. Eight effective instruction controls pass.
- **636 SDK32 cases per wrapper/profile / 3,816 executions** at O0/O2/O3 use
  exact source, separate caller/target/provider TUs, strict aliasing, LTO ABI
  checks, binary32 SSE and trapping UBSan. Both direct and existing C wrappers
  pass. All 87 initialized payload bytes, record/table/output state and 12 sound
  arguments compare. Native checks exclude the 25 indeterminate bytes; guest
  tests compare all 112. Eight effective source controls include a cached-sound
  regression that fails after a context provider changes the sound flag.
- **388 connected cases / 1,164 executions**, plus six empty/null callback runs,
  execute original dispatcher 45/45, target 163/163, spatial setter 8/8,
  spatial query 58/68, factory wrapper 28/28, factory 47/49, memcpy 11/11 and
  sound queue 88/109 words. Relative links, null lookup, queue full/drop/success,
  allocation failure and legitimate external provider mutations are covered.
  The executed spatial query is read-only; abstract query mutation cases stay
  in the guest/native boundary tests. Context selection, allocation, zeroing,
  ratio and queue-provider leaves remain explicit contracts. Hardware audio
  and complete level gameplay are not claimed.
- Both complete-owner padders equal independently assembled retail code and
  the actual five-stage Make recipe. All31 neighbors, two GLOBAL_ASM entries
  and pools are preserved. **16 actual GNU links** cover entry rebases and
  signed-LO seams; no new guard rows exist. Owner remains 32 compiled functions
  and 30 C definitions.
- Four fresh preinstall and three installed tests pass in each isolated tools
  root with closed imports/data. Installed ELF/object execution adds 1,428 runs
  and repeats live-source native checks. The 240 immutable qualification
  snapshots are explicitly reused, including provenance for uncredited probes.
  The real dirty sibling Tools checkout remains preserved. The isolated replay
  exposed three undeclared spatial-oracle dependencies; their clean tracked
  fingerprints were added to the frozen baseline/overlay before fresh replays
  of both roots. `closure-extension.json` records this explicit augmentation;
  all prior sealed inputs and immutable snapshots remain intact.
- Independent original-ASM and C complete images agree. Strict prediction
  explains **504 changed bytes: 488 target code and 16 metadata**, with **zero
  exclusions**. Metadata is extent 12 -> 652 plus the named serialization cycles
  `(D_80095FA0,D_800999A0)` and `(D_8009664C,D_8009621C)`. All other definitions,
  addresses, extents, bodies and string multiplicities remain intact, together
  with all prior guard bytes and **189,088 protected Game-data bytes / 720 owners**.

Production ELF SHA256:
`a0f14c66474d200a87d6ddbcab72918d7b3a51a20e9d05309279aaeb3d1672a5`.

Claude calls: 0. Graphify uses a scoped AST refresh retaining prior IDs, with
current-definition review after actual hook writers exit. Host applicability
is sampled read-only; Release remains frozen with no host source/build/launch
changes. Read the ignored N122 bank's final-checkpoint.json and RESUME_HERE.md
for exact commit/graph/next-target pins. Keep func_1514EECC parked. The 90%
goal remains active; no push is performed.
