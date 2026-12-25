# Descriptor effects, node removal, scaled rectangles and motion

The unguarded count advanced to 4,380 of 5,919 (74.00%). The remaining 96,054 guard rows cover 1,539 C functions. At this denominator 60 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150F9950 | 49 | 5 | 5 | submitActorDescriptorEffects |
| func_1516968C | 20 | 1 | 2 | removeNodeForMatchingKey |
| func_150F1684 | 22 | 1 | 7 | removeNodeForMatchingIdOrKey |
| func_151E86E4 | 175 | 4 | 4 | drawScaledScissoredTextureRect |
| func_150C8350 | 105 | 6 | 2 | advanceReflectedMotionEntries |

The descriptor index precedes the actor table pointer in the address calculation. The compiler emits the original 49 words followed by three alignment words. The opcode handlers retain the key-byte lookup and the ID or key comparison. Reading the node field through its byte address gives IDO the original load order. The rectangle renderer reuses the horizontal scale for both coordinates and the texture step. The ten-entry motion loop computes a signed step direction before its unsigned multiply.

The inferred aliases in conker/include/cbfd_function_names.h preserve retail symbols. Direct callers appear in generated_50D80, game_1944C0, generated_215960 and generated_F5800. No direct C caller was found for func_150F1684. Its signature is unchanged.

Run python3 -B scripts/verify-node-motion-rectangle.py for 371 raw words, 17 relocations and 14 guest cases per image. Tests cover both descriptor early exits, helper arguments and order, opcode filtering and key mismatches, six graphics words at two scales, both reflection limits and positive and negative speed changes. External helpers are modeled. Run python3 -B scripts/verify-native-node-motion-rectangle.py for 32-bit checks at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
