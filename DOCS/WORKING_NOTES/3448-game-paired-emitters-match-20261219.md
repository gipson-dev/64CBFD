# Note 3448 - Paired emitters

## Behavior and caller

Command 51 in func_1509D180 calls func_150BD070 with slot 255 and context 1. The new prototype preserves the complete caller object. The routine selects between source records 76 and 77 for each emission. It submits 13 to 21 primary effects and requests 17 to 25 secondary effects. A successful allocation receives a four-byte float at offset 168. Each closing effect reads source 76 separately.

The CBFD-Recompiled draft informed the reconstruction. Separate signed loop counters recovered the original call delay slots. The descriptor layout is shared with the neighboring routine.

## Validation

IDO emits 436 words and a 400-byte frame. Of these, 383 match directly. The 53 expected-word guards apply one consistent permutation of temporary registers. All 1,744 bytes at ROM offset 0xEA520 now match. The new literals occupy compact pool offsets 20 through 83, anchored at D_8009FEE8. Their 64 bytes match D_8009FEFC through D_8009FF3B. Earlier literals retain their individual bindings. All neighboring text and relocations are unchanged.

Retail, raw and guarded MIPS agreed on 1,024 simulated inputs. Native 32-bit checks passed 1,024 cases each at -O0 and -O2. Tools commit 09f0066c exercises the linked dispatcher, both allocation outcomes and a source mutation between closing calls. All 62 tests passed. Rendering was not tested.

Three symbol records rotated. The independently predicted, isolated Make and production ELF share SHA-256 `dd52f446af6a92b2128d3f5d657763d8431d3c9f106f29db92306765fb746c50`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,400 / 5,513 (97.95%). Game 4,727 / 4,840 (97.67%). All 113 remaining differences are in Game.
