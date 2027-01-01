# Init audio channel index

The mixer passes channel indices 0 through 2 as full words. The updater
indexes the slot table with the word and passes a byte to audio helpers.
The declarations for func_1000853C and func_10008C04 now match their
definitions in init_8180.c. Removing the redundant mask in func_1000DEC4
keeps its 41-word slot intact.

| Routine | Words | Relocations | Guards before | Guards after |
| --- | ---: | ---: | ---: | ---: |
| coordinateAudioChannelMix (func_1000D758) | 133 | 17 | 2 | 0 |
| updateAudioChannelSlot (func_1000D2F8) | 280 | 34 | 78 | 9 |

The remaining edits cover the pending level and volume reset at +0x94
through +0xB0 and the comparison at +0x414. Only the mixer gained
guard-free credit. The next 90% threshold is 5,328, another 178 functions
at the current denominator.

## Verification

- verify-init-mix.py passed 1,794 cases per stream and three negative controls.
- verify-init-channel-update.py replayed 1,920 cases covering every helper
  and ran 102 native cases plus two negative controls per profile. The loop
  mutation now changes the new inequality and checks that the source changed.
  Both suites exercised native -O0, -O2 and -O3.
- verify-init-callers.py passed 334 cases per image.
- Private link matched the ELF and binary. Targeted production Make retained
  all 1,475 object hashes, ELF, binary, map and progress.csv. The linked
  count remains 5,919/5,919, including 181/181 guard-free Debugger routines.
  Assembly inventory and retention checks passed.
- The complete 67,108,864-byte US ROM matched SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a. The independent clean build
  remains a separate milestone.
