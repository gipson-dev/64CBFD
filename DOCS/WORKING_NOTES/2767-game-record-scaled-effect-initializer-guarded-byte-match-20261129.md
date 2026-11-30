# Record scaled-effect initializer guarded byte match - 2026-11-29

Accepted production is **4,747 / 5,528 (85.87%) total**, **4,074 / 4,855
(83.91%) Game**, Init **492/492**, Debugger **181/181**, zero address drift
and **781 different**. One matching C function is added. Conversion rows and
denominators are unchanged; **229 more** reach 90% at **4,976 / 5,528**.
The overall goal remains active. Tools commit `9ea403b6e9f2a3f7cb41df980e00e666c2e4dc57` precedes adoption.

`func_150142EC` in `conker/src/game_40490.c` replaces its zero-return stub
with a record scaled-effect initializer: **115 words /460 bytes**, no alignment,
VA `0x150142EC..0x150144B8`, ROM `0x4179C..0x41968`. Semantic C emits 115
words and the original 112-byte frame with the unchanged **O2/g3** profile.
**112 words match directly**; three expected-word guards close one scratch
register allocation role. The declaration and definition now use the supported
**s32(DispatchRecord40490 *)** interface and describe the local payload fields.

The routine sets mask 0x04 in record byte+0x16, returns 1 if signed 32
`D_80082FA0 >=2`, then applies the context-byte+0x11/mask 4 and selection 19
gate. Otherwise it snapshots both unsigned 16 halves of record words+0x1C
and+0x20 and scales them by `D_80096680`. It calls float-returning
`func_1514462C`, then builds the complete 24-byte payload: owner pointer,
two first-word values multiplied by the returned factor and `D_80096684`,
the two second-word values, and zero. Binary 32 intermediate rounding and
the post-call constant read are preserved. It calls `func_15149130` with
`(300,-1,0x29,-1,0,0,24,255,0)` and copies all 24 bytes to result+0x28
only for a nonnull result. It always returns 1.

The existing factory header carries its size in a pointer-typed seventh
argument. The recovered call explicitly documents/casts that ABI word; the
target never dereferences it. The original factory allocates 64 bytes and
initializes its header and 16-byte zero region before the payload copy.
Its legacy C spill trick and the shared header are left unchanged. Original
factory instructions, rather than that C implementation, supply connected
guest evidence.

The sole literal callback is `D_80082E30[19]`, VA `0x80082E7C`, ROM
`0x22793C`; the pristine image has no aligned direct JAL to the target.
The full 45-word original `func_15013000` dispatcher calls through JALR at
`0x15013078`, computes the 52-byte-stride record pointer in its delay slot,
and ignores target return registers. Its existing typed C interface and
entire compiled body remain unchanged. The float helper uses the record's
low two shape bits and signed 16 dimensions; its 56 original words execute
in the connected corpus, with independent binary 32 shape-volume semantics.

Guard offsets+0xD0/+0xD4/+0xDC replace `8E020020/304EFFFF/00027C02`
with `8E030020/306EFFFF/00037C02`. These rename the second packed-word
load from V0 to V1 and its two consumers. No other read of that value or
V0/V1 write intervenes before the helper call. Pure derivation validates
the complete closed role and returns the normalized compiler stream before
retail lookup; a focused test forbids reading the retail binary during it.
There are **zero relocation guards, insertions or omissions**. All prior
CSV bytes remain intact. No profile change, fake volatile, inline assembly
body or padding-based replacement was introduced.

The first source shape emitted the correct 115 words with an eight-byte
oversized frame. Repeating the direct pre-scale expression improved the
schedule; removing a redundant byte-pointer local recovered the 112-byte
frame and 112 direct words. Alternate local/packed-read shapes were worse.
Those probes remain historical private diagnostics, separate from the
immutable qualified source and raw object.

All 31 neighboring compiled functions and owner pools are unchanged. The
owner contains 32 compiled functions and 30 active C definitions; original
GLOBAL_ASM neighbors `func_150151D4` and `func_15015354` remain assembly.
Both full-owner padders agree with independent original-ASM assembly and
the actual five-stage preprocessing/compiler/postprocessing/padding/assembly
Make recipe. The generated padder's reference supplies original slot
addresses, not replacement code. Twelve stale-word/relocation controls
reject invalid guards.

Both tools roots pass four fresh preinstall tests each:

- **931 cases /2,793 original/raw/guarded guest executions** cover signed
  mode boundaries, packed unsigned 16 boundaries, all 256 processed-flag bytes,
  actual retail coefficients, IEEE values, helper mutations, aliases,
  ordered calls, packet/public effects and 23 faults. **101/115 words** are
  reached in each stream. The remaining 14 are proven unreachable from a
  normal entry:13 unsigned-conversion correction words after masked values
  and one no-incoming-edge branch-delay clone. Original/guarded complete
  state and access/event traces agree, including 81 access-cut pairs. Saved
  registers and return 1 pass; eight instruction mutations are effective.
- **256 connected cases /768 executions**, plus six empty/null callback
  runs, execute original caller 45, target 115, float helper 56, factory 49 and
  memcpy 11 word bodies. Reach counts are 45/101/55/47/11. Only the external
  allocator and zeroing providers are hooks. Independent float/packet effects
  agree and original/guarded complete state/traces agree. Complete provider
  path coverage is not claimed.
- **781 SDK32 cases per wrapper/profile /4,686 executions** compile the
  exact body, separate provider/caller TUs, and existing C dispatcher at
  O0/O2/O3 with strict aliasing, LTO ABI checks, trapping UBSan and binary 32
  SSE. Both direct typed and dispatcher calls pass. All 24 packet bytes,
  128 record bytes,128 output bytes and five globals compare directly.
  Every helper argument and call order is checked. Six source mutations
  fail with 42, including stale post-call coefficient, unsigned mode gate,
  wrong half mask, wrong size, missing flag and wrong return. Literal
  aliases, faults and NaN payload identity remain guest-only checks.
- **16 actual GNU links** span four entry placements and signed-LO seams;
  original and both guarded streams agree, and raw links agree with an
  independent relocation binder. The adjacent scale-word offset is preserved.

`D_80082FA0`, `D_80096680` and `D_80096684` have verified initialized
physical backing in `.game_data` despite their SHN_ABS tags. Context and
selection are runtime words without allocated backing in this ELF. Retail
coefficients (approximately 0.001 and 1.271515948e-10) are included explicitly.

Independent original-ASM and C full images agree. The strict complete
prediction explains **397 changed bytes:358 code and 39 metadata**, **zero
exclusions**. Only target size 12->460 and two named serialization cycles
change: `(D_80096684,D_80096254,D_80097C60,D_800A81C4)` and
`(D_80096680,D_80096250)`. All other named definitions, addresses, extents,
bodies and string multiplicities are retained. All **189,088 protected
Game-data bytes /720 owners** remain exact. Production ELF SHA256:
`d28c19c89bfb2d17f68939364815012bb8cf6718fd7758d508ad5241f4f2bd22`.

Both tools roots then pass three fresh installed tests each, including
**1,862 executions** of the actual production ELF/padded object and **4,686
fresh native executions** of live source per root. The 237 qualified snapshots
are explicitly reused, not counted as fresh checks. There are 20 LF task files;
preinstall imports 323/324, installed
imports 314/315, and equal tool-data
inputs 332/330. The
extra import is the verified empty isolation shim. Closed imports/data and
child-tool paths select each intended root. Nonce/hash/time-bound native
preflights verify 4,779 inputs,4,350 frozen copies and 237 qualified snapshots.
The commit whitespace check caught one extra final blank line; preceding
receipts are archived and both preinstall suites rerun against final hashes.

Production Make/progress/recount and shared tools-check pass. Only this owner
object and linked ELF change. The actual dirty tools sibling's356 dependency
paths, two extra states, status and HEAD remain unchanged. Routine work uses
zero Claude calls. Host applicability is checked read-only; no host edits,
builds or launches, and Release remains frozen. Hardware FCSR, exception EPC
and gameplay acceptance are not inferred from these bounded checks.

Graph refresh retains all previous IDs and qualification metadata, locates
the current 30 C definitions, and preserves both assembly neighbors. Actual
detached hook producers must finish before the final retained-ID publication.
The committed bank/handoff lives at
`conker/build/game-record-scaled-effect-150142ec-private/`. Root README gets
aggregate rows only. No push; the 90% goal remains active.
