# Type 0x27 slot effect update

## Dispatch and behavior

`func_151670C0` saves the next list node before invoking `D_8008B4A8[column].unk0(node)`. The US pointer at ROM 0x230754 is the first field of the 0x34-byte descriptor for column 0x27. The recovered callback accepts a struct102 pointer and uses the same 128-byte layout as `func_150E3020`.

The signed countdown skips -99. Expiration calls `func_150E3514` and continues this update. In contrast, a missing tracked object or an expired continuation timer releases the slot and returns. On contact with a tracked target the effect detaches and continues for 30 ticks. The first loop samples the path and ground height, then retries the initial emission mode until allocation succeeds. An external position pointer suppresses the second loop. Both loops require an accumulator strictly above one.

## Qualification

Using the dispatcher's argument type improved the in-place result from 403 to 477 of 566 words. IDO emits the original 472-byte frame. Tools commit `fbfaed1f` derives the remaining 89 expected-value guards from the compact object. They reschedule the travel stores, sound position copy and ground query arguments, move the inverse-length output from sp+344 to sp+332, reassign floating temporaries, and put the first sound-position load into the taken loop delay slot. The second loop hoists the two constant loads into saved floating registers and adjusts its branch offsets. The emitter's random calls retain their order. All 12 adjacent payloads and relocations match.

Run `python3 -B -m unittest tools.tests.test_game_slot_effect_150e3738` with the US files, built ELF, IDO, Unicorn and 32-bit GCC. Raw and adjusted guest code agree with the reference across 512 scenarios, 891 primary emissions and 416 secondary emissions. Changing the continuation timer from 30 to 31 fails case 2. Native -O0 and -O2 builds with undefined behavior checks matched 285,934 trace bytes. These are controlled helper fixtures. Live gameplay remains untested.

The 2,264-byte US slot beginning at ROM 0x110BE8 has SHA-256 `1f005ead689243de3b13c202a98fa5ecc3e19390202d2dc27f0e845ba9ad6b91`. The independent prediction, isolated Make and production ELF agree at `ca96c89f935db0946c81b7f80bafc632e0aaef06540ea9505be32582c6f0b7ff`. The audit preserved 5,922 other functions, 1,454 other objects and 189,088 protected bytes. Thirteen symbol metadata positions moved. The production recount reports 5,463 / 5,511 with zero address drift.
