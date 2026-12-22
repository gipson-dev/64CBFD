# Paired marker arms - 2026-12-22

func_151CC524 submits two sprites with callback 9 and a lifetime of 300. The builders in [Note 3738](3738-game-centered-markers-20261222.md) share the same 88-byte descriptor. Four floats at offsets 0x48 through 0x54 replace the unspecified tail without changing its size. The scale and offset names describe the apparent layout. The screen appearance has not been verified.

| Game caller | JAL | Color | Alternate flag and selector |
| --- | --- | --- | --- |
| func_151C9BA0 | 0x151C9D1C | 255, 0, 0 | 1 and 255 |
| func_151C9DE8 | 0x151C9E40 | 0, 50, 255 | Forwarded from the caller |

The first descriptor uses resource 154 at (0, -37), the second resource 155 at (-37, 0). They exchange the axes for the values 28 and 4.2, and for the factors 0.2 and 1. The flags combine 0x390, optional bit 0x40 and a player bit at slot plus 11. The shift assumes a valid player slot. Each successful creation copies 88 bytes of state to offset 0x70. The second attempt proceeds even if the first allocation fails.

IDO produced all 150 words and 12 relocation bindings directly. The MIPS harness ran 768 cases through both linked callers and direct entry, including the linked sprite creator. It controlled allocation, memcpy and unrelated effects. Checks covered both 200-byte outputs and their canaries, all four allocation outcomes, four player slots, colors, selectors and the unchanged owner. The native 32-bit harness passed 65,536 cases per optimization level and rejected eight mutations at both -O0 and -O2.

The neighboring func_151CC2BC remains in assembly. Its event 0x46 candidate matches 152 of 154 words. At offsets 0x18 and 0x1C IDO reads the state owner before the event owner and assigns the temporary registers accordingly. The retail order is reversed. This callback receives no conversion credit.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,683 converted functions matched with zero address drift. Of these, 3,977 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
