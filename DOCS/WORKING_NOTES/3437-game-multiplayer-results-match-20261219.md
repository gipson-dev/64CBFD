# Note 3437 - Multiplayer results

## Behavior and reachability

The results caller func_151E1214 invokes func_151E43DC at ROM 0x20F74C without using its return value. The alternate CBFD-Recompiled source helped identify the menu branches. The retail loads establish a signed halfword scene ID and two signed byte sequence choices. The first menu state submits the selected sequence and returns early. Later states draw the standings, toggle the replay choice on a new horizontal crossing beyond +30 or below -30 and force exit after 2,400 ticks.

Replay copies the character and team arrays together. A temporary prefix of n entries sets the destination to n, the source to 2n and the exclusive destination limit to 16 minus n. Prefixes from 8 through 16 make no copies. Replay selects func_151E2834. Exit sets menu byte 63 and selects the next state according to the results mode.

## Byte comparison

The former 12-byte placeholder now occupies 511 words from ROM 0x21188C through 0x212087. The 96-byte-frame C build emits 405 identical words. The ledger verifies 106 adjustments with 37 relocation bindings. Of these, 98 adjust register allocation and four move the score and time pointer spills up one word. Two independent pairs exchange address setup and the previous-axis and outgoing-argument stores. The branch destinations and replay loop operations already agree before adjustment. A control-flow comparison checked reaching definitions including delay slots, accounting for the no-argument controller reset at word 479. The adjusted output matches all 2,044 bytes. The other 41,796 text bytes and their relocations are unchanged.

The format parameter of func_15042D94 is a byte pointer passed to func_15042ECC. Updating the definition and menu declarations preserves the complete game_70200 object. Other translation units with pre-existing integer declarations have not been migrated.

## Verification

Raw and guarded MIPS each passed 4,640 simulated comparisons with retail, including 544 dedicated replay cases covering offsets 0 through 16. The replay oracle checked both arrays and the write addresses. Native GCC at -O0 and -O2 with undefined-behavior checks and strict aliasing disabled also matched the recorded calls and outputs across all 4,640 cases per build. Tools commit b8a49e7e adds 85 linked checks for threshold crossing, held input, replay, exit and timeout. All 51 regression tests passed. Helper calls were simulated. Live multiplayer, rendering, audio and hardware remain untested.

The independent image prediction accounted for four symbol-table rotations involving 12 records. Predicted, isolated Make and production ELF SHA-256 is `123ad72d388e2fb1a3e2e0f261efb333b060e9d74425001c17b85dd3a55cddd2`. The comparison preserved 5,925 other named functions, the other 1,454 objects and 189,088 protected bytes.

Total 5,389 / 5,513 (97.75%). Game 4,716 / 4,840 (97.44%). All 124 remaining differences are in Game.
