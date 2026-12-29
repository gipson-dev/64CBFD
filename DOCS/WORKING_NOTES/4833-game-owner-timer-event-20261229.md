# Game owner timer event

[dispatchOwnerTimerEvent](../../conker/src/game/generated_1BA1D0.c#L2500) (func_15191980) now captures the forwarding pointer after the 0x0D timer path. The release paths still read the live event for the owner and ID comparisons. The fallback forwards the saved pointer and reloads the command byte. See [Note 2075](2075-game-owner-event-dispatch-guarded-match-20261104.md) for the original recovery.

IDO now emits 36 of 65 words directly. Both release calls land at the retail offsets +0xB0 and +0xCC, and the forwarding call stays at +0xE8. All three relocations match directly. No new offsets were guarded. The 29 remaining guards cover branch scheduling, register allocation and argument setup. The frame remains 40 bytes.

## Verification

After a US build, run `python3 -B scripts/verify-owner-timer-event.py --replay` in WSL. The [verifier](../../scripts/verify-owner-timer-event.py) checks the compiler output, guard metadata, linked and fitted bytes, and callback pointer at 0x8008BB44.

- Each raw, fitted and retail stream passed 2,048 guest cases across all 256 commands, four owner matching combinations and two stack phases. Retail coverage reached 63 words. The two unvisited scheduling words are +0x6C and +0xC0. Fault checks exercise the retail stream only.
- Native 32-bit builds at -O0, -O2 and -O3 passed 4,096 cases each under UBSan. The fixture uses its concrete record type for the release stub. Eight historical negative controls failed as expected. No hardware gameplay test ran.
- The adjacent [release-first callback](4832-game-owner-release-event-20261229.md) passed its linked verification. The independent 61-function object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, ELF, map, extracted binary and progress. All 5,919 converted functions match with zero drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
