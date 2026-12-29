# Game owner release event

[dispatchOwnerReleaseEvent](../../conker/src/game/generated_1BA1D0.c#L2529) (func_15191A84) compares the event's owner and ID against the record and captures the forwarding argument before testing command 0x0D. This preserves the release-first order, short-circuit owner checks and timer update described in [Note 2088](2088-game-owner-event-release-first-guarded-match-20261105.md).

IDO now emits 32 of 66 words directly. Words 16, 21, 22, 37 and 38 no longer need guards. The 34 remaining guards restore register choices, owner address calculations and branch scheduling. No new offsets were introduced. Both release calls and the forwarding call retain the retail relocations and the frame remains 40 bytes.

## Verification

After a US build, run `python3 -B scripts/verify-owner-release-event.py --replay` in WSL. The [verifier](../../scripts/verify-owner-release-event.py) checks the raw compiler output, guard metadata, fitted object, linked slot, 74-entry registry at D_8008A8D8 and 23-word dispatcher against retail.

- Each guest stream passed 4,096 command cases and 1,008 aligned overlap cases. Coverage reached 65 retail words. The instruction at +0x8C remained unreachable.
- The dispatcher passed 432 cases per stream with other callbacks modeled. All 286 fitted-versus-retail fault prefixes matched. This does not establish raw fault order.
- The native 32-bit fixture aliases struct102 to its record type for the release stub. Each of -O0, -O2 and -O3 passed 4,096 cases under UBSan. The 12 original negative controls failed as expected. No hardware gameplay test was run.

The independent 61-function object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, ELF, map, extracted binary and progress. All 5,919 converted functions match with zero drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
