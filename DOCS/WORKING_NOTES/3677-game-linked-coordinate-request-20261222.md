# Linked coordinate request - 2026-12-22

## Game slice 1E58B0

func_151C0698 calls func_151B8668 at 0x151C0E54 with an owner pointer, byte priority and context. The wrapper builds a 28-byte request at stack offset 0x18 in a 0x38-byte frame. The first three fields point at the owner's live coordinates at offsets 0x38, 0x3C and 0x40. The radius is 10, the scale is D_800AA4C8 times D_800DCA24 and the lifetime is 300. Correction from [Note 3981](3981-game-projectile-launch-20261224.md) - the caller stores the returned pointer at projectile payload +0x8C for cleanup.

On allocation success func_15134908 sets bit 1 of byte 0x16, copies the request and snapshots the three floats. It also stores the reciprocal diameter and clears the last float. Allocation failure leaves the destination untouched.

## Assembly inventory checkpoint

The 541 symbols from the [original audit](3626-assembly-ef2126c6.tsv) still match their original section, address and full slot SHA-256 in the ELF. Of these, 97 have moved to C. The remaining 444 slots occupy 299,532 bytes.

| Section | Remaining | Classification |
| --- | ---: | --- |
| Game | 396 | 286 frame candidates, 38 leaves, 22 register reviews, 21 handwritten markers, 8 entry reviews, 8 shared-control cases, 6 exit reviews, 3 retained handwritten routines, 2 mixed code/data, 1 ABI review and 1 syscall |
| Init | 47 | 30 retained, 10 shared decoder routines, 5 shared diagnostics, 1 MMIO review and 1 bitmap review |
| Debugger | 1 | 1 retained |

A frame candidate still needs caller and control-flow review before conversion. A handwritten marker alone does not settle eligibility.

## Verification

All 35 instructions matched with five relocations and no guards. The MIPS harness executed the real receiver and memcpy with controlled allocation outcomes. It verified the request and the complete 64-byte destination over 3,072 cases spanning all priorities and six scales. Native tests passed 131,072 calls and rejected 16 mutations at two optimization levels.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,607/5,607 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.
