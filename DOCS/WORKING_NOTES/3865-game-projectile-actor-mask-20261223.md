# Projectile actor mask - 2026-12-23

func_151D5B6C starts with all bits set and scans actor slots 0 through 24. It skips inactive actors, byte +5 equal to 3, the owner and actors lacking bit 0x40 at +0xF8. Actor ID 255 is excluded unless D_800BE9F0 equals 35. The signed filter byte -1 bypasses the callback.

For each candidate, the sphere center is the position plus the signed Y offset at +0xD6. Its radius is twice the larger signed extent at +0xD2 and +0xD4. A hit clears that actor's bit. The existing ray helper can report the exit point when the ray originates inside the sphere.

## Filter table

D_80086C90 contains five non-null entries followed by a null word. Each callback receives the actor and two 32-bit guest words. Four ID filters previously declared unused words as bytes. The fifth, func_151C1940, previously discarded the C return value of func_151C02E4. Its corrected declaration and return preserve the value that retail passes in v0.

| Index | Function | Condition |
| --- | --- | --- |
| 0 | func_150FC930 | Reject IDs 0x12, 0x23, 0x73 and 0x8A |
| 1 | func_150FF6B4 | Reject ID 0x98 |
| 2 | func_151C6290 | Reject IDs 0x5A, 0x74 and 0x7A |
| 3 | func_151C1940 | Apply the counted exclusion list, owner, state and ID checks |
| 4 | func_150EF784 | Accept only ID 0x28 |

## Verification

The new body matched all 125 words and seven relocations without guards. Both direct call windows at 0x151C0998 and 0x151C2454 executed with seeded inputs. No aligned pointer to the function was found in the decompressed image. The latter call supplies zero context, so filter 3 was exercised only through the former with a valid exclusion list. Invalid filter indices and missing required context are outside the tested contract.

Retail, relocated raw and padded versions each passed 1,408 MIPS cases using the real filter table and sphere test. The oracle checked callback arguments, center, radius, ordering and result. With a controlled predicate the native 32-bit scan passed 1,664 cases per optimization level and rejected changes to the slot count and radius. The five installed callbacks separately passed 10,240 native checks at each of -O0 and -O2. No gameplay claim is made.

The scoped production build recompiled all six owners. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,809 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 242 assembly functions occupy 205,592 bytes, including 102 frames for further caller and ABI review.
