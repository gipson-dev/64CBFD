# Game owner timer forwarding

[dispatchOwnerTimerEvent](../../conker/src/game/generated_1BA1D0.c#L2501) (`func_15191980`) now emits 43 of 65 retail words directly, up from 40 in [Note 4895](4895-game-owner-timer-schedule-20261229.md). The frame remains 40 bytes with three direct call relocations.

The callback captures the forwarding argument before testing release commands. IDO folds the jump to the adjacent label. The forwarding call passes the owner pointer slot at offset `0x10` and the adjacent ID at `0x14` in the 32-bit record. This record layout differs from the [release callback](5046-game-owner-release-scheduling-20261230.md).

The new schedule removes guards at words 27, 56 and 59. Four existing rows now check different compiler words. The 22 remaining offsets were all previously guarded.

## Verification

Run `python3 -B scripts/verify-owner-timer-event.py --replay` after linking. The [verifier](../../scripts/verify-owner-timer-event.py) checks the compiler hash, fitted bytes, guard metadata, call bindings, linked slot and callback registration. Two new controls independently corrupt the forwarded addresses.

- The raw, fitted and retail streams each passed 2,048 cases covering every command byte, four owner comparisons and two stack phases. The two unreachable scheduling words remain at offsets `0x6C` and `0xC0`.
- The 32-bit native harness passed 4,096 cases per profile at -O0, -O2 and -O3. All ten negative controls were detected. The neighboring release callback also passed its replay.
- All 60 other functions retained their instructions and relocations in each of three compiler profiles. The private padded object and linked ELF matched the baseline byte for byte.

Production retained all 1,475 object hashes, ELF, map, extracted binary and progress CSV. All 5,919 converted functions match with zero drift. The complete 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The existing duplicate Make recipe warnings concern other objects. No host-port or retained assembly changes were required.
