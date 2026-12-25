# Audio channel mode and threshold callback

The unguarded count advanced to 4,445 of 5,919 (75.10%). The remaining 95,174 guard rows cover 1,474 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1000E2F4 | 70 | 10 | 12 | setAudioChannelMode |
| func_1000B638 | 126 | 23 | 12 | updateAudioThresholdState |

Four Game calls at image offsets 0x2D7E0, 0x46200, 0x46230 and 0x131878 select the channel mode. The enabling path reads the channel table again after func_10008EE0 because the helper can replace its entry. The disabling path resets the current entry before func_1000CC54. The mode global stores the low byte.

The callback pointer at 0x2B08C selects func_1000B638. Keep its four arguments and unsigned byte channel. Direct table accesses preserve the signed level comparison against 500 and remove the temporary pointer. Bits 0 and 1 track the threshold and scene 0x27 respectively.

Run python3 -B scripts/verify-audio-mode-and-threshold.py for 432 calls per image including replacement pointers and ordered helper arguments. Run python3 -B scripts/verify-native-audio-mode-and-threshold.py for six mode cases and 2,624 callback cases each at O0, O2 and O3. Live audio was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
