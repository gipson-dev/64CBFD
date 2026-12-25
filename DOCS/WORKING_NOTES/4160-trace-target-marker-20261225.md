# Trace target hit marker

The unguarded count advanced to 4,446 of 5,919 (75.11%). The remaining 95,171 guard rows cover 1,473 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150636A4 | 19 | 2 | 3 | markTraceTarget |

func_15063628 and func_151D57F8 pass the source actor after tracing a segment. Its state at offset 0x31C holds the trace target at 0xB0. Reading the target state from the field in the null check lets IDO keep a separate pointer for the first store. The second store reloads the field. The marker is 30 and the source index uses the 0x32C actor stride.

Run python3 -B scripts/verify-trace-target-marker.py for 104 calls per image. The guest test compares the entire actor and fixture range after each call. Run python3 -B scripts/verify-native-trace-target-marker.py for the same combinations at O0, O2 and O3. Each slot has a null target, missing state, distinct target and self-target case. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
