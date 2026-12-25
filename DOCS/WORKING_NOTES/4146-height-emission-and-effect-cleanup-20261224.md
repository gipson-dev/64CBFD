# Height emission and linked effect cleanup

The unguarded count advanced to 4,421 of 5,919 (74.69%). The remaining 95,652 guard rows cover 1,498 C functions. At this denominator 19 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150E971C | 91 | 4 | 24 | advanceAndEmitBelowHeight |
| func_1519F108 | 24 | 1 | 8 | clearEffectSlotAndRequeue |
| func_1519F168 | 24 | 1 | 8 | clearEffectSlotAndFree |
| func_1519F48C | 25 | 0 | 4 | detachLinkedEffect |

The height callback at D_800898B0 slot 17 advances movement before testing height. Below the threshold it emits only when the low five flag bits equal 10. Declaring the state pointer first and dropping four unused scratch bytes restores the 128-byte frame and the 40-byte descriptor at sp + 0x54. Two zero alignment words follow the body. See [Note 2405](2405-game-height-emitter-match-20261114.md) for the original constructor and dispatch analysis.

The callback pairs at 0x8008A308 and 0x8008A358 clear the first or third linked pointer for state 6 or 7. Reading through the link directly lets IDO share the base at offset 0x58. The first callback ends in a list transfer through func_15169804, the second in unlink and free through func_15169824. The direct detach helper also clears the link, resets the effect byte and updates both flag fields. Callers in generated_1CC440.c use it for linked resource cleanup.

Run python3 -B scripts/verify-height-emission-and-effect-cleanup.py for raw compiler checks and 48 cases per image. Two stack patterns verify that eight unassigned descriptor bytes survive through the constructor call boundary. Run python3 -B scripts/verify-native-height-emission-and-effect-cleanup.py for 48 cases at O0, O2 and O3. Native checks cover initialized fields only. Indeterminate stack contents remain platform dependent. External helpers are modeled and live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
