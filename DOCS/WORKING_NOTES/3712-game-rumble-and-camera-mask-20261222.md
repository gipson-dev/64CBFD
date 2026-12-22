# Rumble timing and camera mask - 2026-12-22

## Rumble Pak timing

func_151D8868 and func_151D8A24 submit player levels through func_1501C010. Level zero sets zero on time and 99 off. Levels eight and above set 20 on and zero off. The intermediate levels divide a nine-unit period using the original single-precision factor from D_80096960. func_1501C0F0 maps the player to a controller port, checks motor availability and resets the cycle on that port. The two routines match all 56 and 35 words with three and fourteen relocations respectively.

The MIPS harness ran 24,576 calls from the two linked JAL sites, including the delay-slot loads. It checked every byte level, four players, six mappings and both availability states against the full 84-byte controller region. This covers timing state in memory. Physical motor behavior remains untested.

## Linked actor camera mask

func_151C455C dispatches func_150FC368 through D_8008FBD0 index 4 at 0x8008FBE0. A live actor with a matching unique ID, valid associated state and camera clears the camera bit from the eight-bit mask. All failed checks leave the mask at 0xFF. An explicit byte access preserves the unique-ID load order. The callback matches 52 words with one call relocation.

The MIPS harness checked 4,608 cases through the linked dispatcher with a controlled submission boundary at func_151C3B0C. It checked every argument and the unchanged effect record across all gates and shift counts 0 through 31. Two earlier pointer warnings remain in calls to func_150FC974. The two native harnesses ran 262,144 calls and rejected 32 mutations.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,655 converted functions matched with zero address drift. Of these, 3,949 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
