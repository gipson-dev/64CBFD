# Motion strip detachment - 2026-12-22

## Game slice 1D92F0

func_151AE264 transfers the departing actor's motion to the current strip. The previous local prototype included a second argument and an integer result. Retail reads only the actor argument. The declarations in game_77AD0.c and game_83300.c agree on void func_151AE264(struct127 *). The definition and call in func_151AE06C now use that signature.

The four direct calls are at 0x1504F448 in func_1504CB98, 0x1505BC60 in func_1505B9C4, 0x1505FFF8 in func_1505F298 and 0x151AE0C0 in func_151AE06C. The last caller detaches from the old strip before requesting another key.

The callback scales horizontal velocity by D_800A9294, copies the high byte of the movement angle and the motion byte at 0xAE, sets the strip status to 20 and clears its owner. It then clears the actor's strip key and pointer. The two former padding bytes in StripRecord151ACBD4 now have field names. A local speed variable recovers the retail floating-point register.

## Verification

IDO matched 22 instructions and two relocations without guards. The padded object matched production, including the changed caller. All 12,288 MIPS cases ran through func_151AE06C with controlled admission and reattachment. They checked denied, unattached, same-key and different-key paths, including the state visible at the reattachment call. Native 32-bit builds exercised all 65,536 angle values at two optimization levels and rejected 16 mutations.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. The linked recount reached 5,630/5,630 exact with no drift. The complete 67,108,864-byte US image matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host port or gameplay test was run.
