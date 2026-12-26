# Script sound and linked record validation directly from C

| Function | Name | Raw words | Relocations | Frame | Guards removed |
| --- | --- | ---: | ---: | ---: | ---: |
| `func_1509F6B0` | `playScriptSound` | 14 | 1 | 32 | 7 |
| `func_151002BC` | `validateLinkedRecord` | 26 | 2 | 0 | 7 |

## Sound wrapper

The two calls at 0x1509F020 and 0x1509F07C in `func_1509EFF0` pass sound, volume, pitch and pan as promoted O32 words. The wrapper retains its named parameter types and the default IDO profile. Holding pitch in a signed word and narrowing it for the fourth audio argument recovers the retail spill and reload order. `func_10010F30` receives sound, unsigned halfword volume, byte pan, signed halfword pitch and zero. The returned handle passes through. See [Note 3023](3023-game-script-sound-dispatcher-natural-match-20261213.md).

## Linked record callback

The table at 0x8008A620 holds 0x151002BC. The validator marks stale links invalid and decrements the countdown for a valid owner with a child. IDO -O2 without -g3 emits the shared -1 sentinel and the original branch delay slots, including the child load on matching IDs. Only this function uses the extra object. The neighboring event callback retains -O1 -g3 and the other functions retain their default profile. All 26 executable words match. The three trailing layout words from [Note 289](289-game-linked-record-validation-match-20260927.md) remain untouched.

## Verification

Run `python3 -B scripts/verify-game-sound-and-link.py`. Fresh IDO bodies and relative relocations match their production objects with zero guards. Independently resolved bytes and the three references match the linked ELF and retail image. MIPS emulation passed 1,536 wrapper and 320 record cases. The SDK32 driver passed all 65,536 pitch values and 320 record cases at each of -O0, -O2 and -O3 with undefined behavior traps. Swapped pitch and pan and a wrong owner-ID offset failed at every level. The audio endpoint is modeled. No playback or live gameplay was tested.

The 16 sound neighbors and three callback neighbors retained their raw bytes and relative relocations. Both complete objects were identical. Focused Make preserved all 1,475 production object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The inventory retained 132 assembly slots. Independent US ROM verification matched 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

There are 92,145 rows across 1,228 guarded functions, including 1,167 Game, 59 Init and two Debugger routines.
