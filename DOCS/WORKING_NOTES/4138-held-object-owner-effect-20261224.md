# Held object release and owner effect submission

The unguarded count advanced to 4,404 of 5,919 (74.40%). The remaining 95,871 guard rows cover 1,515 C functions. At this denominator 36 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15073A50 | 58 | 13 | 2 | releaseHeldObject |
| func_1519E464 | 67 | 3 | 12 | submitOwnerBoundEffect |

The callbacks have aligned pointers at image offsets 0x22B0DC and 0x22EFC8 respectively, with no direct JAL to either address. See Notes 3780 and 2077 for the earlier guarded versions. Both keep their original ABI.

Animation command 0x88 selects a held object using the current actor's slot byte. Using the array index and masked command directly restores the 40-byte frame. The saved payload determines the height mode and angle offset even if the callback changes the global command. The actor supplying the height and facing angle is reloaded after the call.

The effect callback reads the owner directly from its payload. Reordering local declarations and comparing the owner's identity first restores the register allocation. An invalid owner retires the record. A valid owner without a matrix leaves it pending. A submission attempt retires it even if effect creation fails.

Run python3 -B scripts/verify-held-object-owner-effect.py for 125 raw words, 16 relocations and nine cases per image with modeled helper calls. Run python3 -B scripts/verify-native-held-object-owner-effect.py for 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks. The helpers change actor and owner pointers across calls to exercise the reloads. These checks do not cover live gameplay.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
