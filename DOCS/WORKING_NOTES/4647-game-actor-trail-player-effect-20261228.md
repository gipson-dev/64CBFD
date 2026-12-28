# Actor trail and timed player effect - 2026-12-28

[emitTrailAndRegisterPlayerEffect](../../conker/src/game/actor_trail_player_effect.c#L16) (func_15194810) now matches all 116 retail words without word guards. The entry remains at 0x15194810 with a 168-byte frame.

## Recovery

The callback snapshots position for actor kinds 0 through 4 and 0x53 before the surface helper can change the actor. Scoping the surface and effect records after that snapshot moves the surface pointer calculation into the call delay slot. That recovers five scheduling differences. The emitter still receives the original position with 95 added to Y. The player effect duration uses the unsigned remainder plus 20.

Building this callback as a separate literal unit binds its five-entry switch directly to jtbl_800A82D0. The compiler now produces both table references with zero addends, removing the last two guards. All five entries target 0x15194860. The shared record layouts are in [actor_trail.h](../../conker/include/game/actor_trail.h).

Removing the 20-byte table from the original unit shifted four compact LO16 addends in func_15194BF0 and func_15194FF4 by -0x14. Only their expected inputs changed. Retail targets and replacements are unchanged. The fitted object orders one interior label differently relative to five symbols. All function payloads, resolved bindings and symbol records match, and the other 1,474 objects are identical.

## Verification

Run [verify-actor-trail-player-effect.py](../../scripts/verify-actor-trail-player-effect.py) in WSL after building the US target. The fixture's source_installed flag refers to the historical [Note 2626](2626-game-actor-trail-player-effect-guarded-byte-match-20261122.md) snapshot. The live verifier compiles the split source, checks its 12 relocations and switch table, and compares the linked slot with retail.

- 3,280 guest cases per stream covered all 256 kinds, 116 instructions and 154 access fault comparisons. Two caller windows passed 160 cases and detected both delay-slot controls. The original 18-word RNG passed 480 connected cases. Other providers are modeled.
- SDK32 passed 4,288 cases each at -O0, -O2 and -O3 with strict aliasing and undefined behavior checks. Nine negative controls failed as expected.
- The adjacent func_15194794 verifier passed its two callers, 2,048 guest cases and 1,024 native cases per profile.
- The independent link and production rebuild matched the baseline ELF byte for byte with 20,292 symbols. Map, binary and progress CSV are unchanged. The existing func_15194DA4 pointer warning and Make recipe warnings remain.
- All 5,919 linked functions match with zero address drift. The inventory retained 132 assembly entries. Independent US ROM reproduction matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger contains 82,520 rows across 962 functions (906 Game, 55 Init, one Debugger). This raises the guard-free count to 4,957.

## Open scheduling candidate

For func_15140190, permuting the first six corner stores and varying local pointer and zero lifetimes left at least four differences. The four-word version also moved the matrix address setup. The original five guards and source remain unchanged.
