# 2836 - Weighted vertex callback and channel state 0x21 C match

Accepted 2026-12-02. `func_1500BC7C` in `conker/src/game_36680.c` replaces its
zero-return placeholder with weighted vertex publication and a final write of
`0x21` to `D_800DDBD0[channel]`. Its parameters name the count, flags, channel,
texture, vertex index, and three-point descriptor. The stale target declaration
is removed. All 81 neighboring functions, including Notes 2832-2835, and literal
pools are unchanged. The caller `func_1500BEC0` and publisher `func_1500AF08`
remain unrecovered and receive no credit from this change.

Production is **4,811 / 5,525 (87.08%) total**, **4,138 / 4,852 (85.28%) Game**,
with zero drift and 714 different functions. Init remains 492/492 and Debugger
181/181 exact. **162 more matches reach the 4,973/5,525 threshold for 90%.**
The wider goal remains active.

## Retail slot and source qualification

VA `1500BC7C..1500BE40`, prepared ROM `3912C..392F0`: **113 words / 452 bytes**,
frame **0x50**, no alignment tail. Original SHA-256:
`1712a8b5e08d112394f0b46d1835d6e79c37eae439a31eb39f80ec7a5496732c`.

The stock O2/g3/mips2/o32 source emits 114 words with the correct frame.
**89 checked scheduling/register replacements and one redundant return-reload
omission** produce every original word and relocation. Twenty-four aligned
words emit directly. This is a **guarded semantic C match**. No insertion,
profile/header/layout change, conversion-row change, or blanket code exclusion
is used. Previous guard rows remain an unchanged prefix of the manifest.

The typed six-word interface is `s32 (s16 count, u8 flags, s32 channel,
s32 texture, s32 vertexIndex, const InterpolationPoints36680 *points)`.
Each iteration reloads the three point pointers and signed halfword coordinates.
Preserve single-precision rounding at every operation:
`base = (second - first) * edge + first`, then
`coordinate = trunc((third - base) * blend + base)`.
X additionally narrows through signed16; Y and Z retain their full integer
transport words. The nine publisher words are current index, channel, texture,
x, y, z, zero alpha, low8 flags, current index. Carry the provider's returned
index into the next iteration and advance the weight pair by eight bytes.
After all calls, write the selected channel byte and return the last result.

The frozen 96-byte coefficient object agrees between ELF and prepared ROM,
SHA-256 `fbd4ed514f3df99a249371bc9e93dc2686f313ea518bbc11fe2d79f0173b92b5`.
This callback uses its first **six** finite pairs in [0,1]. Finite addition
commutations are bounded before proof; no reassociation is assumed.

## Caller domain and zero-count boundary

There are no direct target JAL sites and exactly one aligned pointer at prepared
`2319B4`, VA `8008CEF4`: callback index **5** in the twelve-byte-stride table.
Every frozen descriptor selecting it supplies a count in **1..6**. The original
caller rejects a zero channel nibble and subtracts one, producing channels
0..14. The state object is 16 bytes, so object-domain tests also cover channel15.
The complete 198-word original caller and actual six-word JALR transport are
verified; its production placeholder stays unchanged. Forged indirect calls or
corrupted descriptors are outside this inferred valid-input contract.

**Zero-count C return parity is not claimed.** Retail does not establish V0 on
that path, whereas this source defines an incoming-index return extension.
Raw word 101, `0x8FA20060`, reloads the last provider V0 saved at raw word 97.
No intervening instruction changes V0 or that private home on any qualified
positive-count path; its omission is proved before normalization. The normalized
zero path is still literally retail and is checked separately in machine and
access-cut tests. Raw C is excluded from zero-return comparisons.

## Fresh evidence

- Symbolic positive-path proof and loop induction preserve all nine publisher
  words, current-index/count/weight roles, final state byte, last-provider return,
  saved registers, and SP. Every private read is initialized. Providers may
  mutate ordinary point memory between iterations and clobber volatile registers
  and nine outgoing homes. All 114 raw and 113 retail words are covered.
  Five independent weight/state/helper placements and eight effective bad
  instruction controls pass.
- 640 guest cases / 2,560 executions compare original, raw, and both padded
  streams. Counts1..6, channels0..15, signed extrema, argument upper bits, point
  aliases, point/descriptor/state mutation, arbitrary helper returns, and two
  stack phases pass. Original and normalized complete machine states agree.
  Actual caller-window executions:24; original/normalized access cuts:255.
- 352 SDK32 cases / 1,056 native executions pass O0/O2/O3, strict aliasing, SSE
  single precision, disabled FMA contraction, and trapping UBSan. Each provider
  checks all state bytes before mutating them, exposing premature target stores.
  Nine helper words, return, point bytes, pointer identities, marker, and all
  sixteen final state bytes agree. All eleven bad sources are rejected.
  Fresh native entry disassembly verifies stack alignment and a real call to C.
- Both complete padders equal independent original-ASM substitution byte for
  byte. All 81 neighbors and pools are preserved; twelve word/omission/binding
  controls are effective. Sixteen real GNU links qualify five relocation sites.
- Five actual Make stages preserve all 82 raw function payloads/bindings and
  predict every compact byte, including 44 timestamp records. Independent full
  original-ASM and actual C images equal production. Exactly 357 ELF bytes
  change:355 target code bytes and two symbol-size bytes, 12->452. No symbol or
  string permutation, address move, growth, or exclusion. All 720 protected data
  owners / 189,088 bytes retain SHA-256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both tools roots pass four fresh pre-install and four fresh installed tests with
equal canonical reports and closed imports/data. The packet pins 5891
inputs, 68 independent qualified artifacts, 101 independent initial screens,
3,765 isolated twin dependencies, and 13 copied task files. Shared tools-check
passes. The real dirty sibling is preserved; historical broad suites are reused
only as pinned evidence, not called fresh. Claude calls:0.

Scope is valid ordinary point/state objects and the fixed coefficient table.
Hidden private-frame observers, asynchronous/MMIO behavior, enabled FP traps,
FCSR observers, portable C fault-prefix parity, and gameplay acceptance are not
claimed by these checks. Native signed narrowing follows measured SDK32 rules.

Source SHA-256: `55159e59e2b28564618f6fbf71f6d8137f9f78af722a142440b47a0186f9d49c`.
Raw owner: `3553f51420449105238151b4636785e217de6fb97ad6652266d744d9f2dbcee3`.
Padded owner: `b128986437f0fb5cacef4999da58cfbcf38c5f4b26b29d6396bae4b8714a5f8c`.
ELF: `6ff95aacab57c8c8e9f5907d07a55ee57f38629f5dac5d0be41be1e10022a877`.
Tools commit: `7d3565c2b557123e9c168d0398986769861c7608`.

Evidence: `conker/build/game-weighted-channel-state21-1500bc7c-n186-private/`. Graphify reconciliation retains all old IDs.
The root README receives only two aggregate-row changes. Parked N138/N147,
real saves, dirty sibling tools, and frozen host Release remain protected.
No host edit/build/launch or push. Continue the active 90% goal from this bank.

Earlier authorized cleanup retains all 102 old graph copies with unchanged
hashes, sizes, timestamps, and file identities while reducing reported allocation
by 3,316,649,218 bytes (about 3.09 GiB). The 80 before-copies and 22 final copies
have separate receipts under `_cleanup-20261202-completed-replays`; their pointer
files remain in the N185 bank. No graph file or frozen evidence was removed.

This stage also losslessly compressed 64 additional old graph copies outside
frozen banks, initial screens, parked work, and the active candidate. All hashes,
sizes, timestamps, and file identities were reverified; no file was removed.
Their 4,898,350,762 logical bytes remain available, with reported allocation
reduced by 3,678,783,146 bytes. The pass ended with 4,327,526,400 free bytes.
The exact path/hash receipt is named by `old-graph-compression-receipt-path.txt`
in this target bank and stored under `_cleanup-20261202-completed-replays/`.
