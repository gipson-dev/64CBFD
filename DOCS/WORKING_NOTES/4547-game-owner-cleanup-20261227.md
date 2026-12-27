# Game owner cleanup

The [two cleanup callbacks](../../conker/src/game/generated_1F4650.c#L873) now use the existing state pointer for the first resource after unregistering. State +0x34 is owner +0x144. Removing the redundant state assignment lets IDO schedule both routines directly. Each load stays after the preceding helper, which can change the next slot.

| Function | Name | Finalizer | Direct words | Guards removed |
| --- | --- | --- | ---: | ---: |
| func_151C94D4 | releaseResourcesAndDestroyOwner | func_1513CA6C | 65 | 4 |
| func_151C95D8 | releaseResourcesAndDestroyAlternateOwner | func_1513CAA0 | 65 | 4 |

Both prologues allocate 32 bytes (0x27BDFFE0), correcting the frame size in [Note 2012](2012-game-resource-cleanup-callback-pair-guarded-match-20261102.md).

## Verification

The [regression](../../scripts/verify-owner-cleanup.py) checks the callback registrations at ROM offsets 0x22E9D0 and 0x22EA04, 130 direct words and 26 relocation sites. It compares the raw object with production and the bound instructions with retail and the linked ELF.

- The MIPS oracle visited every word across 618 cases per callback, including all 512 null patterns, 90 live mutations and 16 stack or seed cases.
- The native harness tested the current source in 2,560 cases per callback at each of -O0, -O2 and -O3 with UBSan. It rejected eight deliberately incorrect variants per callback. Gameplay and hardware were not tested.

Focused Make rebuilt the owner and marker tint companion. The complete 46-function object, all 1,475 object hashes, ELF, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,026 guard rows remain across 972 Game, 57 Init and one Debugger function. Direct matches total 4,274 Game, 435 Init and 180 Debugger.
