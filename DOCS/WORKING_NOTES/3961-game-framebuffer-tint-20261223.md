# Type 0x5A framebuffer tint - 2026-12-23

Converted the last GLOBAL_ASM in generated_1D0840.c. IDO emits all 281 words of func_151A5170 and 16 words of func_151A5130 directly, including 11 and two relocations respectively. No guards changed. Only the 1,124-byte renderer earns new conversion credit.

## Caller and output

The draw slot at D_8008B4A8 + 0x5A * 52 + 8 (0x8008C6F8) selects func_151A5130. It sign-extends the view argument and dispatches selector zero through D_8008F900 to func_151A5170. The previous void declaration lost the returned Gfx pointer in C. func_151674F8 calls through t9 at 0x151677F8, consumes v0 at 0x15167820 and restores the previous cursor on overflow.

The renderer sets the primitive tint, calls scissor setup without advancing the cursor, and uses the cached mode helper before and after drawing. The first pass handles up to 256 columns in eight-row strips. The remainder uses 54-row strips. A volatile read at the start of each pass retains the separate top sample used by retail. The floating bound is reloaded after each strip. The model assumes integral viewport tops as tested. A positive fractional remainder below one row can truncate to zero and stall the original loop. No speculative fix was applied.

## Evidence

Run `python3 -B scripts/verify-151a5170-tint.py` in the project WSL environment with Unicorn and IDO. It enters the mode-one parent block at 0x151677CC and runs the real dispatch, renderer, scissor, clamp and mode helpers. An independent command builder checks every output word and both buffer canaries. Retail, raw IDO and linked each passed 280 cases covering widths 1, 255, 256, 257 and 320, seven heights, two view and framebuffer selections, cache hit and miss, and exact versus exceeded command budgets. Visual hardware acceptance remains untested.

A private 32-bit native test checked 15,840 dimensions per optimization level at -O0, -O2 and -O3. Mutations of the second strip height, pass threshold and red channel failed at -O2. Private padding and targeted Make preserved all 1,475 objects, ELF, map, binaries and 189,088 protected bytes. Only the renderer language changed in progress. All 5,895 converted functions match, with 4,107 free of guard rows. The inventory has 156 assembly routines (115,852 bytes) and 20 open Game frames. The independent US ROM check reproduced 67,108,864 bytes at SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No sibling port changes.
