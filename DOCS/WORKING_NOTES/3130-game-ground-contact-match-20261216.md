# 3130. Ground contact at `func_150E5810`

December 16, 2026 · US Game · N494

## Callback contract

The [recovered callback](../../conker/src/game/translation_units/111670_ground_scatter.c) occupies slot 3 of [D_80089934](../../conker/asm/data/22E370.rodata.s). Both the retail ROM at `0x22E400` and the linked image at `0x80089940` contain the pointer `0x150E5810`. Direct-call searches miss this entry.

The [retail dispatchers](../../conker/asm/15F680.s) select the callback from a byte at effect offset `0x73`. They pass the effect and three previous coordinates in integer registers, followed by the contact height from `+0x110` and the triangle address at `+0x114` on the stack. The callback ignores the previous coordinates and returns 1. The dispatch at `0x151339B0` in `func_15133894` is present in the production image. The other dispatch at `0x1513300C` is retail evidence only. Its caller `func_15132DDC` remains a placeholder.

## Contact response

The callback sets Y to the surface height plus 1.1 times the field at offset `0x10`. When vertical velocity exceeds −2, it zeros velocity and clears flag bits `0x6F`, leaving spin unchanged. Exactly −2 takes the bounce path.

With a triangle, the routine converts three contiguous signed halfword triples to floating-point coordinates, then passes the plane by value. It negates the resulting normal and measures its length. A length above 0.00001 enables reflection. The reflected velocity is scaled by restitution, with a further 0.8 horizontal multiplier. A degenerate triangle leaves velocity intact. With no triangle, the routine reverses the vertical component and applies restitution without the horizontal multiplier. All three bounce paths scale spin by restitution.

The grouped layout names `func_150AD8B0` for the address range containing two helpers. The actual calls go to [vector length at 0x150AD930 and dot product at 0x150AD900](../../conker/asm/DADB0.s). The call targets, operand order and in-place subtraction were checked independently.

## Verification

- IDO emitted the 152-byte frame and 178 instruction words. Of these, 174 words match directly. Four guarded rows move the triangle null check ahead of independent address setup and preserve the branch target. Two trailing alignment words match separately. All eight word and relocation guard corruptions were rejected.
- The padded object and retail assembly reference agreed across all nine functions. Five placements passed ten GNU links. The 18 relocation sites remained intact.
- The [contact tests](../../tools/tests/test_game_ground_contact.py) exercised 336 combinations of surface normal, speed, restitution and flags. Retail and raw compiled guest instructions covered every instruction and agreed on the ordered helper arguments, return value and external memory changes. Native 32-bit C passed at both `-O0` and `-O2` with undefined-behavior checks. Ten deliberate instruction mutations were rejected. These bounded tests use controlled helpers and do not establish visual behavior.
- The isolated and installed suites each passed 239 tests. The audit rechecked 11,399 unchanged shared files by hash. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes across 720 owners remained fixed.
- The private build, assembly substitution, full-image prediction and ordinary production build agreed without exclusions. The image stayed the same size. Its 552 changed bytes comprise 526 code bytes and 26 symbol and string bytes. No additional compilation was scheduled.
- ELF SHA-256 is `de36405c91e00dc80cc5e5df544578abf1e4496602e39cb43b9bc7dadc79bef7`. Private qualification archive SHA-256 is `bde434d0b9d29fce5b57d3931aad115ea57d6ba8ca625deb4f216553fde2b1da`.

## Checkpoint

All 6,432 bytes of [the 111670 slice](../../conker/asm/111670.s) now agree with the retail ROM, including alignment. All nine functions match. Only the newly recovered callback receives credit here.

The production recount is **5,094 / 5,527 (92.17%)** overall and **4,421 / 4,854 (91.08%)** in Game. Init remains 492/492 and Debugger 181/181. There are 433 remaining differences and zero address drift. Reaching 5,251 requires 157 more matches.

Next inspect `func_150E5AE0` in [generated_112F90.c](../../conker/src/game/generated_112F90.c). Check timer updates, random draws and the camera-relative calculations against its 316-word slot. This target remains uncredited.

The sampled PC-port drawroot output still contains an empty callback stub. Active host build provenance remains unconfirmed. The host source, frozen Release, saves and separate tools working tree were left untouched.
