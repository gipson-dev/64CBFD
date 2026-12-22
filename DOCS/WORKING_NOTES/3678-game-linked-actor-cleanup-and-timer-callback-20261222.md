# Linked actor cleanup and timer callback - 2026-12-22

## Cleanup

func_150D4BD4 and func_150D4C00 call func_150D4C2C at 0x150D4BE0 and 0x150D4C0C before their respective teardown calls. The helper saves the pointer at actor offset 0x98 and cancels registrations matching func_150D5124 and that pointer. A signed mode below five includes 0x5B3. All modes include 0x5B4 and 0x5BC. The two optional linked actors are released in order. The second pointer must be read after the first release.

## Timer callback

func_1513CFE4 dispatches through D_80089D60 using record byte 0x71. Slot 0x27 at 0x80089DFC points to func_150D4CC4. It returns one, so this callback does not request removal. After subtracting the global step, negative signed halfword timers trigger two random draws. The first selects one of 96, 97, 98 and 99. The second resets the timer to 3 through 10. Every tick moves the value at 0x158 toward the target at 0x174 using D_800A0A14. Taking the state pointer before the timer update recovers the original base register without a guard.

## Verification

IDO emitted 38 and 37 words with 11 and 8 relocations respectively. The padded object matched the prior object. MIPS tests covered 6,144 cleanup paths including both callers, changes to the owner pointer and replacement of the second link during release. A further 960 callback cases checked the table binding, signed timer wrapping, draw count, result and all 376 record bytes. Native tests passed 262,144 calls and rejected 16 mutations.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,609/5,609 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.
