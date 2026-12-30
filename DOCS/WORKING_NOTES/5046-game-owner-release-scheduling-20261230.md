# Game owner release scheduling

[dispatchOwnerReleaseEvent](../../conker/src/game/generated_1BA1D0.c#L2535) (`func_15191A84`) now emits 37 of 66 words directly, up from 32 in [Note 4832](4832-game-owner-release-event-20261229.md). The timer store finishes before the enable flag is written. Forwarding uses the address of the owner slot and the adjacent ID at record offsets `0x28` and `0x2C` on the 32-bit target.

Five guard offsets were removed at words 41, 46, 47, 48 and 60. Eight expected words changed within the existing guarded range. The 29 remaining guards cover owner address calculations, registers and branch scheduling. All three call bindings and the 40-byte frame are intact.

## Verification

Run `python3 -B scripts/verify-owner-release-event.py --replay` after linking. The [verifier](../../scripts/verify-owner-release-event.py) checks the current raw schedule, guard rows, linked function, 74-entry callback table and dispatcher. The three new negative controls mutate the forwarded ID address, timer value and enable flag in the current body.

- The raw, fitted and retail streams each passed 4,096 command cases, 1,008 overlapping record cases and 432 dispatcher cases. Guest coverage reached 65 words. The instruction at offset `0x8C` remains unreachable.
- All 286 fitted fault prefixes agreed with retail. Raw fault order and hardware behavior remain unverified.
- Each native 32-bit profile (-O0, -O2 and -O3) passed 4,096 cases under UBSan. All 15 negative controls were detected.
- All 60 neighboring functions retained their instructions and bindings across three compiler profiles. The private padded object and linked ELF were byte-identical to the baseline.

Production preserved all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions match without address drift. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. No retained assembly or host-port changes were needed.
