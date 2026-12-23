# Source particle and generated_1E58B0 completion - 2026-12-23

func_151B8908 was the last assembly function in this unit. All six functions now have C definitions with no word guards. Make compiled the generated slice directly and used the standard layout padder. The reference assembly remains available.

The only direct Game caller is func_151C0698 at 0x151C0D60. Its delay slot loads the source from sp+0xC8. The following call stores the result into the record at offset 0x84 in its delay slot. There are no aligned pointer literals in the decompressed image. The constructor selects one of four styles from D_800AA4B8, copies the position from the existing source layout, uses the same randomized size for both dimensions and independently selects two render bits. The two random draws are sequenced explicitly.

## Compiler and layout

Spelling out the 0x4000 and 0x8000 bits and declaring the render temporaries in reverse order recovered the register and spill assignments. IDO emitted 141 words with nine relocations in the original 176-byte frame. The retail end label precedes one zero alignment word. The full slot is 568 bytes. The old wrapper included that word in the symbol size and the C build reports 564 bytes.

Before installation the verifier independently predicted the owner and ELF by changing only the named symbol size. Production matched both predictions exactly. Only byte 0x99F in the object and 0x2A7D97 in the ELF changed. The new ELF SHA-256 is 85d01365e721e67c684cadcce08c6cadcf82076eedbeba2a56fdf3b5ca713b02.

## Checks

Retail, raw relocated and padded MIPS each passed 384 cases through the real call and result store. The harness mocked the random generators and factory, checking the 103 initialized descriptor bytes, argument order, channel, context, stack restoration and both pointer and null returns. Native 32-bit tests passed 128 cases at each of -O0 and -O2 with undefined-behavior traps. Both rejected mutations to lifetime, size bias, render bit and callback. No gameplay test was run.

The other 1,474 objects, the map and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,769 existing word guards. All 5,798 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 253 assembly functions occupy 211,668 bytes, including 116 frames for further caller and ABI review.
