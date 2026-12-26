# Game source actor and fixed debug packets

| Entry | Descriptive name | Words | Frame | Guards removed |
| --- | --- | ---: | ---: | ---: |
| `func_1519EB8C` | `spawnSourceLinkedActor` | 102 | 184 | 14 |
| `func_1519ED24` | `updateSourceLinkedActor` | 24 | 0 | 5 |
| `func_151A0E40` | `submitFixedDebugPacket` | 58 | 120 | 10 |
| `func_151A0F28` | `submitAlternateFixedDebugPacket` | 58 | 120 | 10 |

## Recovery

The call at US offset `0x54D98` supplies the source, resource, lifetime, channel and context. The constructor stores the live source pointer at actor offset `0x170` after successful allocation. The callback referenced at `0x22E3C4` refreshes the dimensions, vector and position. Both use `0.1f` with separate bindings at `D_800A8CD4` and `D_800A8CD8`. Keeping the constructor in the primary unit also preserves the relocation order around `D_800A5480`.

The two display wrappers send the same 28 arguments to the retail stub. Separate `2.019f` literals preserve their original addresses at `D_800A8D20` and `D_800A8D24`. No direct JAL or full address pointer was found for either wrapper in the US image. Their tests exercise the entry points directly and establish no live gameplay reachability.

## Evidence

All 242 raw words and 14 relocations matched after literal binding. Each changed pool was rejected when independently zeroed. Both complete objects matched exactly. Run `python3 -B scripts/verify-game-source-packets.py` with the native32 and Unicorn dependencies for 512 guest calls and 1,536 native calls at three optimization levels. The tests include allocation success and failure, actor refreshes, and all outgoing display arguments. The earlier 912 math cases also passed under all three profiles.

Focused Make preserved the 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. The recount matched all 5,919 linked C functions with no drift. The assembly inventory retained 132 slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The 1,241 guarded functions use 92,373 rows across 1,178 Game, 59 Init and four Debugger routines. A separate private screen of 288 mask and zero-test variants for `func_16000F8C` failed to improve its five register differences. No Debugger change was installed.
