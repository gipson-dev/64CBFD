# 3183. Oscillating particle emitter in slot 50

December 17, 2026 · Game · `func_150D2924` · `conker/src/game/generated_FFBA0.c`

## Record lifetime and output

The [factory in Note 2717](2717-game-randomized-effect-factory-match-20261126.md) builds the 96-byte payload at record offset `0x28`. It supplies a command address, random phase, rate, reciprocal interval, signed angular step, transform and RGB values. The two floats the factory clears at payload offsets `0x14` and `0x18` serve as the emission accumulator and age. The record dispatcher `func_15149264` calls the handler at `0x151492B0` through `D_8008A4E8[50]` (VA `0x8008A5B0`, ROM `0x22F070`). The return register is ignored. All 11 direct calls resolve to five byte-exact providers.

The callback adds the rate times the frame step to the accumulator and adds the frame step to age. It processes pending units while the accumulator is strictly greater than one. For each unit it computes a timer of 22 minus age. A positive timer permits emission. Expired timers and failed allocations still advance phase, subtract one interval from age and consume one unit. An expired attempt can therefore be followed by a live one in the same update.

The first three signed command halfwords give the origin. The fourth is the radius passed to `func_1514373C`. The fifth supplies the vertical offset. `func_150A7960` transforms the offset using the 64 bytes at payload offset `0x1C`. Seven float draws determine the size, two base coordinates, two amplitudes and two phase speeds. The two speed multipliers at `D_800A09B0` and `D_800A09B4` both hold 0.001. An unsigned conversion supplies the low opacity byte from nine times the remaining timer.

On success, `func_1513D2F0` returns a record that receives exactly 48 bytes at `0x110`. The existing `func_150D317C` consumes the same oscillator layout. The local table argument follows the target's pointer and SDK32 address conventions. Unwritten descriptor bytes are left alone.

## Match evidence

The function spans ROM `0xFFDD4–0x10021C` (exclusive end). IDO emits a 312-byte frame, 272 instructions and 19 relocation sites. None of 320 additional source variations produced the two retail no-ops directly. The 37 guarded positions cover saved-register order, the allocation of the command and record pointers to s2 and s3, independent scheduling, and branch distances. Two guards also insert zero words at retail indices 41 and 239 immediately after the zero loads into f0. All 272 original instructions are accounted for once. There are 235 unpatched positions and no omissions, relocation edits or trailing alignment words.

Both padders and the separately assembled retail body gave identical linked code in 15 GNU links across five placements. Each of the 37 guards rejected a stale instruction and a stale relocation. All five neighboring slots stayed fixed. Five of six functions in this owner now match. `func_150D2D6C` remains a placeholder.

| Check | Result |
| --- | --- |
| Raw and retail guest streams | 1,225 cases each, including threshold equality, multiple units, mixed timer expiry, signed inputs, allocation failures and four rounding modes |
| Coverage | 271/272 raw and 273/274 retail. The only unvisited word is the duplicate conversion result transfer at retail index 214, bypassed by the branch to index 215. |
| Linked payload handoffs | 96 factory cases, including successful and failed allocations. Copied each 96-byte factory payload into the emitter and ran the oscillator with 96 resulting 48-byte payloads. Each routine ran separately against the installed words. |
| Dispatcher | 384 cases per stream with lifetime, death handler, revival and release paths |
| Faults | 838 paired access cuts with matching public memory, calls, observations and floating-point status. Internal PCs and volatile register states were excluded. |
| Connected providers | 768 cases per stream with all 25 words of the original random generator and all 11 words of memcpy exercised. Axis, transform and constructor calls used models. |
| Native SDK32 | 167 cases per profile at `-O0`, `-O2` and `-O3`. Out-of-range opacity conversion was tested in the guest only. |
| Mutation controls | 22 instruction changes and 10 C changes detected |
| Regression | 432 tests in each of the isolated and installed environments, with 11,459 unchanged helper and fixture fingerprints checked |

The signed radius conversion in the axis call's delay slot clears the preceding floating-point cause while preserving sticky flags. The guest reference accounts for this before comparing call snapshots. All evidence is local. No external review was used.

Production Make recompiled one owner. Its full ELF matched the isolated build, the independent prediction and the link with the original assembly substituted. Of 872 changed bytes, 851 belong to the callback. The other 21 bytes are ten symbol-table bytes and eleven string-table bytes, explained by the function size and four reordered names. All 1,454 other objects and 189,088 protected bytes across 720 owners stayed fixed. A subsequent dry run requested no compilations. Make retained its existing duplicate recipe warnings for `generated_12D630`, `generated_F44D0`, `generated_F5800`, `generated_111670` and `generated_49D30`. This change leaves those recipes alone.

| Evidence | SHA-256 |
| --- | --- |
| Installed ELF | `898de03c7c3078bf0b9e1710fc17e47ffd50470e14579d0c2ef8208cc22d81f0` |
| Private qualification archive | `44c1abc75da548022527c868494527d368a127b29c99f3f57d1aa067fd3b434d` |

The sampled host source still has an empty callback. The port, frozen Release, saves and separate tools checkout were left untouched. No gameplay or hardware claim follows from these checks.

## Progress

**5,147 / 5,527 (93.12%)** overall and **4,474 / 4,854 (92.17%)** in Game. Init and Debugger stay exact. All 380 differences are in Game, with zero address drift. Another 104 matches reach the 5,251 needed for 95%.

Next, qualify `func_150E114C` in slot 31. Its 265-word slot differs at 252 words and its nine direct calls all resolve to byte-exact functions. The private draft carries no credit.
