# Note 3349 - Health pickup callback

The retail table at `0x80088D50` references `func_15119FC0`. No direct Game JAL was found. The callback animates a health pickup and tests each active, eligible player against an 80-unit horizontal radius and vertical overlap. A player at six health leaves the pickup in place with distance-dependent opacity. Successful collection awards one point, triggers sound and effects, and either schedules respawn or records removal. The timer consumes the first tick on the same update.

## Match

The 276-word routine uses an 88-byte frame. IDO emits 256 matching words directly. A permutation moves the phase wrap constant load ahead of the Z rotation calculation and swaps two independent setup instructions. Three register edits use F12 for the vertical bound instead of F14. The 20 guards cover six input relocation sites. All 32 relocations passed seven link placements. Wrong word and binding controls were rejected at +0x78. The other 83 functions in the object retained their code and bindings.

## Verification

The unguarded and reordered MIPS versions matched retail in 2,048 fixtures covering zero to four players, phase wrap, health limits, contact, removal and countdown. The original trigonometry and health helpers ran in the emulator. Dimensions, removal, sound and effects used controlled hooks. There were 259 health checks and 152 successful pickups, including 59 removal calls. Native 32-bit GCC at O0 and O2 replayed the captured trig results with the recovered health helper and detected four mutations. No live gameplay test was performed.

The dimensions helper `func_1507C3E0` still differs in 312 of 320 words. The graph records its call at +0x1D4 with no helper credit. A second 2,048-case comparison ran the retail and production dimensions implementations for active actors of type 4. Both the unguarded callback with the retail helper and the production pair agreed with retail on the pickup record, actor buffers and observed calls. Other actor types remain unverified.

The independent image prediction includes the target slot, symbol size and 14 reordered symbol and string entries. It agrees with the isolated and production Make builds on ELF SHA-256 `e88e4f1c688217174e72a29b085b679cb854a4b707b011e39c399f8d2bb42cd7`. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,311 / 5,526 (96.11%). Game 4,638 / 4,853 (95.57%).
