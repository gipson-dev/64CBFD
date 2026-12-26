# Sequential point trail

## Game

`func_151072BC` (`emitNextPointTrail`) emits a randomized trail between adjacent points when the owner has no active trail. [Note 2902](2902-game-sequential-point-trail-emitter-guarded-match-20261205.md) documented the two radius multiply corrections at +0x128 and +0x1D0.

Both directions now share drawTrailDirection. IDO evaluates the random draws in the original order when they appear in the direction arguments. Moving the final duration, alpha and piece draws into their expressions also restores the original stack slots. All 210 words and 14 relocation sites match with the original 168-byte frame.

C does not guarantee this evaluation order. The host version explicitly draws heading, pitch and radius before reading the parameters. It also sequences the spread, duration, alpha and piece draws before reading their respective ranges. This retains the behavior when helpers change the parameters.

## Verification

- The [regression](../../scripts/verify-sequential-point-trail.py) checks the actual compiler output, complete linked Game code against the US image and callback entry 62 at 0x8008A5E0. The existing guest model ran 648 direct cases covering 205 reachable words. The 128 dispatcher cases exercised 78 release paths and 28 linked cleanups. External services including random draws and allocation were modeled.
- The SDK32 harness ran 512 fixtures through both direct and indirect calls at -O0, -O2, -O3 and -O2 with LTO. The resulting byte streams matched the independent reference. A control that exchanged heading and pitch draws was rejected.
- All 36 neighboring compact functions retained their instructions and relative relocations. Production Make preserved all 1,475 object hashes, ELF, map, binary and progress rows. Existing duplicate recipe warnings and pointer/integer warnings on calls to func_1510761C at lines 541 and 546 remain.
- All 5,919 linked C functions match without drift. The assembly inventory remains 132. Independent verification reproduced the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,273 guarded functions use 92,641 rows. Game has 1,206, Init has 61 and Debugger has six.
