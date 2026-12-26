# Update a delayed actor sound

`updateDelayedActorSound` (`func_1000EDA0`) now matches all 52 instructions and three relocations directly. The 40-byte frame and seven-word callback interface from [Note 592](592-init-packed-timer-callback-match-20260930.md) remain unchanged. The delay path in `func_10010720` passes this function as argument eight to `func_1000FA64`. On expiry, it calls `func_10010630` with the pending ID, owner and sound parameters.

Copy the expired ID from the seventh argument's output into the record. Repeating the shift caused a register rotation requiring 11 guards. Use unsigned arithmetic for the high-half shift and timer subtraction before narrowing the countdown to signed 16 bits.

## Verification

- `scripts/verify-delayed-actor-sound.py` checks unpadded code, bindings, the registration site and all Init bytes. It runs 960 combinations per retail and linked MIPS image and per native SDK32 level (-O0, -O2, -O3). Cases cover replacement IDs, signed wraparound, timer expiry, all record bytes on MIPS and the five dispatch arguments. Dispatch is modeled. Playback remains untested.
- The private padded object and all 1,475 production object hashes match the preceding build. The linked ELF, map, extracted image and progress rows are unchanged. All 5,919 linked C functions match and the assembly retention audit preserved 132 slots. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- Init reaches 426 of 492 direct matches and the project reaches 4,547 of 5,919 (76.82%). There are 93,977 guard rows across 1,372 C functions.

## Debugger follow-up

Before adopting the Init change, a private IDO screen compiled the two complete Debugger source units under 88 flag combinations including the default. No combination produced a direct match for any of the eight guarded functions. The closest remaining differences are the two independent shifts in `func_16001390` and the five register choices in `func_16000F8C`. A formatter probe for `func_16001BB4` came within five differing words but advanced the format pointer twice on one path. Discard it. The retail tail advances once and loads the next byte in the branch delay slot. No Debugger guards or assembly changed.
