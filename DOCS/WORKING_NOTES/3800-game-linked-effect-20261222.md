# Linked effect creation - 2026-12-22

The only direct Game call is at 0x151C0E10 in func_151C0698. Its delay slot loads the source pointer from sp + 0xC8. The caller stores the result at offset 0x88 in its state. The image contains no aligned pointer to func_151B8400.

The request initializes both position vectors from source + 0x38 and scales the three components at +0x44 by one quarter. The allocator receives the source channel and context and a four-byte payload size. On success memcpy writes the source pointer to effect + 0x110 for func_151B85AC. Failure returns NULL and skips the copy.

IDO emits all 107 words with a 176-byte frame and four relocation bindings. The order of the effect and payload locals places the 88-byte descriptor at sp + 0x50 without guards.

Raw and padded MIPS each passed 2,048 cases at the function and the caller fragment. The allocation hook checked all twelve arguments and every initialized descriptor field. The retail memcpy ran on success. Tests checked the caller store, the result and adjacent memory on both paths. Native SDK32 tests at -O0 and -O2 each covered 65,536 channel and context combinations, including a follow-up update on success. Both caught changes to the rate, request type and saved pointer. The allocator itself and rendering remain outside these tests.

The frozen 541-slot inventory has 301 assembly entries covering 247,580 bytes with 166 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,750 converted functions matched with zero address drift. Of these, 4,019 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
