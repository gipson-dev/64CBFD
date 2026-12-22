# View effect reset - 2026-12-22

## Game slice 1F4650

func_15155564 dispatches selector 7 through D_8008AD04[7] to func_151CAACC. The latter uses the byte at resource offset 0x7D to index D_8008FC10. Slots 1 and 2 at ROM 0x2346D4 and 0x2346D8 both select func_151CB918. Slot 0 is null.

Only command 0x37 can reset the effect. The selector in the first event byte must match resource byte 0x7E and the pointer at event offset 4 must match the view at resource offset 0x70. On success the callback sets bit 0 at offset 0x7C and clears the two floats at 0x80 and 0x84. Other bytes remain unchanged.

## Verification

IDO produced 22 exact words without relocations or guards. The padded object matched production. The 12,288 guest cases entered through both real dispatchers and checked all 256 command bytes, both callback slots, the null slot, selector and pointer mismatches, existing flag bits, the full 256-byte resource and the eight-byte event. Inputs for release commands deliberately avoided freeing the resource. Two native 32-bit builds ran 131,072 callback cases and rejected 16 mutations.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. The linked recount reached 5,623/5,623 exact with no drift. The 67,108,864-byte US image matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host port or gameplay test was run.

## Open dispatcher

The private func_151CAACC candidate produces 42 of 43 words. After the first release call IDO restores the event pointer in the branch delay slot. Retail restores it before the branch and loads the selector in the delay slot. The three branch displacements and this schedule explain the difference. The dispatcher and the sampler from Note 3687 remain assembly.
