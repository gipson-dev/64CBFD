# Matrix-to-quaternion private qualification and build cleanup

Date: 2026-12-08. Consumer baseline `9b6453f6188281e0c82652f163b422a84e70d001`;
tools/pin `e48843519b29a091ce610e7897fbd48a2c4b309d`.

## Result and credit boundary

`func_15049CB8` has a private semantic matrix-to-quaternion reconstruction with
passing guest and SDK32 checks. It remains **uninstalled and uncredited**:
the selected candidate emits **138 words / frame 96**, exceeding its
**137-word / 548-byte** retail slot by four bytes. Only 30 of the first 137
bound words currently match at the same positions; the extra word is not the
whole remaining mismatch. Register allocation, spill layout and scheduling
still differ. No new normalization guards were added.

Production remains **4,915 / 5,527 (88.93%)** total and **4,242 / 4,854
(87.39%)** Game, with zero drift, 612 different and **60 more matches** to the
current 90% threshold. The 90% goal stays active. The final absolute-C symbol
and progress-span audit remains open.

## Original routine and recovered behavior

- Owner: `conker/src/game/generated_770F0.c`; original `conker/asm/770F0.s`.
- VA `15049CB8..15049EDC`; ROM `77168..7738C`; 137 words, frame 96.
- Original slot SHA-256:
  `391cf4a190dacd9e1805952ffe0e198738f7be052b651207e717bce9ca6f4089`.
- Incoming arguments are matrix and output pointers in GP4/GP5. The recovered
  output is scalar-first `[w,x,y,z]`, from a flat four-by-four float matrix.
- The only helper is `sqrtf`, at `10026530`. Its entire four-word production
  slot is literal retail: return, `sqrt.s F0,F12` in the delay slot, two nops.
- The sole original caller is the complete 1,293-word `func_15038620`.
  Calls at `150397B0` and `150397BC` pass stack matrices at SP130/SP170 and
  quaternion outputs at SPB8/SPA8, followed by sign selection, interpolation
  and quaternion-to-matrix conversion. Complete caller execution and return
  liveness qualification are still pending.

The positive trace path uses the original 0.01f threshold and stores the
scalar component before loading the remaining matrix elements. The fallback
copies the original cyclic table `[1,2,0]`, selects the largest diagonal with
strict comparisons, and also publishes its first component before later
loads. Preserve that order when output overlaps the input matrix.

The fallback cross sums are `q[j+1] = (rowJ[i] + rowI[j]) * scale` and
`q[k+1] = (rowK[i] + rowI[k]) * scale`. An earlier private draft swapped
these; it was rejected before installation. The native negative control
confirms that the swapped sum is observable.

## Compiler evidence

The frozen three-stage, one-compiler owner recipe reproduces the complete
baseline padded object byte for byte. Its profile is IDO 5.3 O2/g3/mips2/o32.
All three other raw owner functions and all pools remain fixed under the
selected recovery. The owner has no prior word guards.

The SDK header makes `sqrtf` intrinsic. An established, bounded
`#pragma function sqrtf`, followed by restoring `#pragma intrinsic (sqrtf)`,
preserves the two original library calls without changing the owner profile.
An index-dependent row selection restores the original fallback diagonal
reload. No artificial helper arguments, volatile accesses or dummy operations
were introduced.

One tool-disabled, packet-only Claude advisory proposed that reload change;
Codex compiled and independently tested it. The suggestion restored the load
but did not recover the saved output-pointer register. Retail holds it in S0,
with S0/RA at SP18/SP1C; the candidate spills it to the incoming argument home.
Register annotations, explicit returns, ordinary row forms, bounded block-order
changes, no-unroll and standard O3 have not closed the 138/137-word boundary.
O1 changes neighbors and produces 191 words/frame 80. Do not repeat these
completed probes as fresh progress.

Selected full-owner source: private `candidate-v18-flip.c`, SHA-256
`3d35c513d42d3ed5fd46b220cdd9db800af718a313569d915052cac1b8b6f51b`.
Raw owner SHA-256:
`f1cc6250dbc3cbb59f2281bffab085862d4bdb20b08c00df8165618efe65fd78`.

## Fresh qualification and limits

- `guest-v16.json`: 595 cases / 1,785 executions across original and two
  initial corrected streams; all 137 retail instructions exercised.
- `guest-v21.json`: 595 additional executions of the selected reload-preserving
  candidate. Public bytes, square-root arguments and helper-entry snapshots,
  saved registers and live caller storage agree with the independent reference.
  Tests connect the actual square-root leaf and separately check an explicit
  ABI clobber contract.
- `native-v21.json`: 586 cases per O0/O2/O3 profile, 1,758 executions, using
  actual SDK32 widths, a separate typed caller, LTO, strict aliasing and
  trapping UBSan. Flat float backing supports overlapping input/output buffers.
- Five compiled negative controls are effective: swapped fallback cross sum,
  reversed diagonal selection, wrong half scale, threshold equality and moving
  the scalar store after the matrix loads.

The native harness copies inert float guard words as bytes: passing arbitrary
guard patterns through the i386 float-return ABI can quiet signaling NaNs and
was a fixture issue, corrected in v21. Finite output words compare exactly;
nonfinite output NaNs compare by class. These checks do not emulate FCSR
exceptions or establish hardware NaN sign/payload behavior, complete parent
execution, transitive gameplay, installed padding, strict image or production
adoption. Candidate output streams were compared in memory to avoid large
new build files.

## Old-build cleanup and custody

User-authorized cleanup compressed **287 distinct old generated i386 test
builds**, across 294 compaction operations. Their stored size decreased by
**1,217,189,588 bytes**. Every file's SHA-256 was verified before and after;
none was deleted. Sources, frozen baselines, recovery banks, live repositories
and saves were excluded. Final bank-time C: free space was 1,196,646,400 bytes;
this is a point-in-time measurement, not the cumulative reduction.

Receipts are `cleanup-old-native-v7.json`, `cleanup-old-native-v23.json` and
`cleanup-old-native-v24.json`, with per-file journals and `cleanup-summary-v25.json`.
They are in the ignored working directory
`conker/build/game-next-function-15049cb8-n303-private`.

`bank-v25.json` independently verifies 352 archived entries / 20,540,746
logical bytes, including the private source, commands, objects, tests,
receipts and selected frozen inputs. All 14,074 recorded live input hashes
and 14,030 frozen copies were rechecked; other frozen inputs remain in the
immutable baseline. Dirty sibling Git state was preserved. Production source,
ELF, profiles, guards and graph were unchanged at that audit.

- Archive: `qualification-bank-v25/private-investigation.tar.gz`, SHA-256
  `4640b7e1365e19e7ca4c204d5c7c3f6718eba836bdf608e01a051d7fb6fbdd6b`.
- Manifest SHA-256:
  `81df0d011be246dac272798e1598952201873c890f07eeddbb3fe327f239c3b2`.
- Production ELF SHA-256 remains
  `3a34df2e88624a02b57e60f878c51b809b1c50da7a010d821eb3312ced0e43fa`.

## Resume

- [x] Recover and test the full mathematical behavior, aliases and library calls.
- [x] Preserve owner neighbors/pools, independently bank evidence and clean old builds.
- [ ] Resolve the saved output-pointer lifetime and 138/137-word boundary.
- [ ] Complete caller, object/padder, symbolic/normalization and relocation gates.
- [ ] Run actual candidate Make, strict image, both-namespace and installed
  production gates; recount before adding any matching credit.

The source remains a production stub. Root README aggregate rows stay unchanged;
the private recovery narrative belongs here. No host-port build, Release action
or push was performed.
