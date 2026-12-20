# Actor orientation dispatch

The wrapper `func_1503A7F0` saves the pass byte, clears it and calls `func_15036F34` at 0x1503A808 before restoring it. The recovered dispatcher takes no arguments. The actor type at byte 4 selects a pair of indices and query parameters. Unsupported types return without advancing the pass.

## Query and apply paths

The first pass calls `func_1503B708` with a distance initialized to 1,600,000,000. The dispatcher adjusts the returned Y coordinate and submits the vector to `func_15038620`. Later passes normally reuse the vector. Actor 123 has separate handling for subtypes 7, 9 and 20. Other subtypes on later passes publish -99,999 in each coordinate. Actor 138 checks both the global disable flag and the actor field at +0x2E8.

## Compiler layout

The original 160-byte frame is unchanged. IDO emits 472 words. Retail word 168 branches to the instruction immediately after its delay slot. Both versions execute the profile 11 assignment exactly once. The 29 checked rows restore that branch, adjust the 22 forward branches crossing it and bind the six relocations for the distance, switch and sentinel. The raw object and retail jump tables agree on all 177 destinations after accounting for the one-word shift. Five existing expected offsets for `func_1503A830` moved by 0x2CC in the compact constant pool. Its final instructions and all 17 other neighbors remained unchanged.

## Verification

Tools commit `623ed4fc` adds the checks. Run `python3 -B tools/tests/game_orientation_dispatch_15036f34_native.py /tmp/orientation.bin` and then `python3 -B tools/tests/game_orientation_dispatch_15036f34_guest.py /tmp/orientation.bin` on Linux with Unicorn. Keep the generated sibling `.table` file for the second command. Native tests passed at -O0 and -O2. The MIPS harness runs the retail call and delay slot with controlled pass values, using each build's own switch table. Query and apply are test doubles. The 1,044 comparisons cover all 256 actor IDs at pass 0, 1, 2 and 255, plus subtype and disable conditions. The probe detected a deliberately redirected table entry. Gameplay remains unverified.

All 473 words at ROM 0x643E4 through 0x64B47 match. Isolated Make, the independent image prediction and production agree at ELF SHA-256 `665bc1af42349f8b6a7c3cec30a87df52c07271a0b067edb5539e62e9d6ec486`. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes. The existing host recompilation output includes the dispatcher. No host files changed.
