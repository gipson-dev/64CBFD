# Note 3334 - Radial sprite emitter

This resolves the timing issue in [Note 2982](2982-game-radial-sprite-emitter-private-recovery-and-lifetime-hold-20261211.md). The emitter builds a 56-byte sprite packet, chooses the direction and velocity, preserves the starting Y in the packed settings and submits the packet to the factory. Orientation 2 selects RGB 104, 56, 16. Other orientations use white.

## Caller and capture

Both calls in `func_151B9CB0` supply a signed halfword speed from the record. The callee reads it through a volatile parameter to preserve the snapshot before the second random draw. Heading range and the two vertical inputs remain full words at the interface and narrow to signed halfwords at use. This matters when the second burst scales the vertical values. All three other owner bodies and their relative relocations stayed fixed.

The earlier draft failed all eight incoming speed mutations at the second draw. The new raw body passed those eight and 12 ordinary cases. Across 1,024 additional guest cases the calls and 47 defined packet bytes agreed, including scaled vertical inputs. Nine untouched bytes were excluded. Native 32-bit GCC at -O0 and -O2 reproduced those 47 bytes in every fixture. Four negative controls caught changes to color, Y increment, initial Y preservation and horizontal velocity. Trigonometry, random draws and packet submission were mocked. Retail, raw IDO and padded code reached the same BREAK 7 sites at 0x151B96F4 and 0x151B9800 on zero heading and vertical ranges. These are guest checks. Portable C requires nonzero divisors.

## Production evidence

The raw IDO body has 181 words and a 144-byte frame. 135 words match directly. Of 46 checked rows, two reuse the expired radians spill at sp+0x24 for the captured speed instead of sp+0x38. Two restore commutative operand order. The rest change register allocation. All 181 words matched at seven link placements with 11 relocations. Stale word and relocation controls failed as intended.

The independent prediction, isolated build and production Make produced ELF SHA-256 `1217c02a29307c49293679fa00dd7557603903ffb15af1db7e2f20e2db47d629`. Maps agreed between Make runs. All 1,454 other objects, 5,947 unrelated function bodies, 189,088 protected bytes across 720 owners and all progress CSVs remained unchanged. A repeat dry run planned zero compiles.

Total 5,297 / 5,526 (95.86%). Game 4,624 / 4,853 (95.28%). All 229 remaining differences are in Game. No address drift.

## Separate rotation experiment

The five retail calls to `func_150A7DF0` in `func_1512C490` use the same stack buffer at sp+0x158. The private Mtx candidate takes three single-precision angles in degrees. Hoisting the conversion constant produced 152 IDO words. With the original sinf and cosf, 4,096 cases agreed on the six calls, return values and all 64 matrix bytes. Native checks replayed the recorded trig outputs at two optimization levels. Four negative controls fired. No words match at their original offsets. The 72-byte compiler frame differs from the original 32-byte base with temporary pushes to 48 bytes. This remains uncredited. Next inspect `func_15019F20`.
