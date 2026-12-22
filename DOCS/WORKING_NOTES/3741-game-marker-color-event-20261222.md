# Marker color event - 2026-12-22

func_151CC290 sends the owner pointer as the sole field of event 0x46. The receiving callback func_151CC2BC is slot 3 of D_8008FC10 at 0x8008FC1C. There are no direct Game JALs to it. The linked dispatcher func_151CAACC uses the byte at resource offset 0x7D and calls the selected handler at 0x151CAB60.

The [two loads left in Note 3739](3739-game-paired-marker-arms-20261222.md) now match. Expressing both ends with a shared event structure lets IDO emit the event owner read before the state owner read. All 154 words match directly with zero relocations and no new guards. The existing producer retains its original bytes.

Only a matching owner and command 0x46 trigger the update. The state begins at resource offset 0x70. The callback sets flag bit 1, writes 35.0 to state offset 0x50 and converts four saved floats at offsets 0x2C through 0x38 to unsigned values for resource bytes 0x2B through 0x2E. The unsigned conversions account for most of the MIPS instructions.

The guest harness captured events from the linked producer at the broadcast boundary and separately exercised the linked dispatcher with those owner values. All 4,096 cases checked the complete 200-byte resource plus surrounding canaries, including wrong commands, mismatched owners, fractional colors and prior flag bits. The native 32-bit tests passed 65,536 cases per optimization level and rejected eight mutations at both -O0 and -O2. Tests used finite channel values in the unsigned conversion range. They did not exercise the full broadcast traversal.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,685 converted functions matched with zero address drift. Of these, 3,979 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
