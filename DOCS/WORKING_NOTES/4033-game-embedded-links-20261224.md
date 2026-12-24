# Embedded link handlers match directly in C - 2026-12-24

Saving the event's original pointer inside the first comparison lets IDO emit the retail load order and reuse that pointer on the reverse path. This resolves the two outstanding loads in [Note 4032](4032-game-payload-links-20261224.md) and removes four guards per function. Each handler has 43 instructions, a 24-byte frame and one release-helper relocation.

| Function | Dispatcher | Slot | Link offset |
| --- | --- | --- | --- |
| func_150CE694 | func_15160090 | 2 | 0x18 |
| func_150D6E60 | func_15131C2C | 8 | 0xA8 |
| func_150F088C | func_151416E8 | 10 | 0x170 |
| func_15193234 | func_15149434 | 16 | 0x28 |
| func_151932E0 | func_15149434 | 22 | 0x28 |

## Verification

Run `python3 -B scripts/verify-identity-swaps.py` against the current sources.

- All 215 instructions and the final alignment word after func_151932E0 match the linked ELF and retail image. The five callbacks passed 5,120 cases through original dispatchers and tables. The harness sets the enable bit for func_15131C2C and checks post-callback commands in func_151416E8. Release targets and arguments are checked with simulated returns.
- Across all thirteen handlers, 13,312 MIPS cases and 39,936 native cases passed. Native testing uses 32-bit UBSan builds at three optimization levels with strict aliasing disabled. Gameplay was not exercised.
- All four raw objects differed only at the twenty former guard locations. Symbols and relocation maps were unchanged. Tools commit `f276e23a` pins the new FB600 text and handler hashes. The previous and new profiles both rejected mutations to the handler, bounds routine, literal and relocations.
- All four private padded objects matched production. Make rebuilt the four units and the companion 1028F0 object. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,381 word guards across 1,725 functions and 4,190 guard-free functions (70.84% of 5,915).
