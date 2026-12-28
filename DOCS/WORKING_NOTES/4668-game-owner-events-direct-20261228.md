# Game owner events direct - 2026-12-28

| Callback | Dispatcher | Slot | Release command | Guards removed |
| --- | --- | ---: | ---: | ---: |
| [dispatchLinkedOwnerEvent](../../conker/src/game/generated_12D630.c#L42) (func_15100230) | 15149434 | 59 | 0x48 | 6 |
| [dispatchEffectRayOwnerEvent](../../conker/src/game/generated_124260.c#L204) (func_150F7310) | 15149434 | 55 | 0x3E | 6 |
| [dispatchOwnerEvent](../../conker/src/game/generated_11C2B0.c#L1223) (func_150F15F8) | 15149434 | 58 | 0x43 | 6 |
| [dispatchAttachmentOwnerEvent](../../conker/src/game/generated_204660.c#L196) (func_151D7538) | 151D73A8 | 0 | 0x3D | 14 |

All four emit 35 words, a 32-byte frame and two direct calls from ordinary IDO -O2 -g3. The first three use the struct260 callback type from D_8008A8D8 and the embedded record at +0x28. D_8008FCA4 takes a byte pointer and uses +0x40. IDO now supplies the previously inserted attachment pointer advance.

## Recovery

The packet address is a plain s32 matching both dispatcher declarations. The expression (&owner)[0] reads that same parameter through its address. It recovers the second stack load before the word comparison while keeping the actual ID byte access conditional. This avoids the volatile qualification problem in [Note 4667](4667-game-linked-owner-events-20261228.md). The event byte stays volatile. Slot 58 loads the packet word first into a local. All four release on either match and forward the other commands unchanged.

## Verification

- [The combined regression](../../scripts/verify-linked-owner-events.py) checks freshly compiled IDO bytes and relocation targets, production objects, both US dispatchers and their tables, and the linked slots. Each handler passed 1,024 cases per MIPS stream with unmapped packet and identity probes, plus 1,024 SDK32 cases each at -O0, -O2 and -O3 with UBSan traps and three negative controls. [The direct slot 58 regression](../../scripts/verify-owner-event.py) passed independently. Helpers are modeled. No hardware or gameplay check was run.
- All four predicted objects and all 1,475 production object hashes stayed identical. Predicted and production ELF bytes including 20,292 symbols, map, binary and progress CSV stayed identical. Existing unrelated pointer and duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The assembly inventory retains 132 entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The analogous argument and temporary access trials for Debugger func_16000F8C left five register differences. No Debugger changes were installed.
