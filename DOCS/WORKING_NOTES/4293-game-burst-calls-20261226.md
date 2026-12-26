# Game burst, camera and resource calls

| Entry | Name | Words | Guards removed | US caller or pointer |
| --- | --- | ---: | ---: | --- |
| `func_1513A48C` | `submitActorPointBurst` | 66 | 16 | Two calls, first at 0x1643E8 |
| `func_151DCDE0` | `submitRaisedPointBurst` | 66 | 16 | Call at 0x82D2C |
| `func_151254F4` | `bindCameraTargetAndResetAngles` | 40 | 4 | 21 calls, first at 0xC486C |
| `func_150FB188` | `initializeScaledResourceMatrix` | 24 | 17 | Pointer at 0x22F870 |
| `func_151B4EA4` | `spawnReversedDirectionEffect` | 79 | 7 | Call at 0x1E233C |

The two burst functions load their initial scale as a literal and retain independent vertical and spread references. The camera converts both angles before calling the reset helpers. The matrix callback submits equal 0.3f scale values. The direction effect uses the precise retail 0.20500001f scale and retains the five ordered random calls.

## Object and behavior checks

Raw IDO produced all 275 words. All 47 relocations resolved to their original offsets and targets after the normal literal bindings. Each zeroed literal failed the pool check. Of 1,475 production objects, 1,474 retained their hashes. For `game_161520.c.o`, the LO16 relocation for `D_800A4260` at 0x64E4 moved ahead of the HI16/LO16 pair for `D_800A4264`. Only entries 694 through 696 in `.rel.text` changed order. All bytes outside that section, the full relocation multiset and the parsed code and bindings matched. Production reproduced the separately audited object exactly.

Run `python3 -B scripts/verify-game-burst-calls.py` with Unicorn and native32 dependencies. The verifier executes 64 inputs per routine with controlled callee returns. All 4,928 observed values matched at -O0, -O2 and -O3. Flipping one expected result for each routine was detected. This tests the calls and data flow with finite inputs and stubbed helpers. No live gameplay test was performed.

Focused Make preserved the ELF, map, binary and progress CSV. Existing Make and unrelated compiler warnings remain. All 5,919 linked C functions match with no address drift. The inventory retained 132 assembly slots. Independent US ROM verification matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

There are 1,236 guarded functions across Game (1,173), Init (59) and Debugger (4), using 92,313 rows. The next two unqualified scan hits are `func_150E5AE0` and `func_150EBC80`.
