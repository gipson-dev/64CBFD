# 3253 - Oscillator constructor

Recovered `func_151B8DB0` in `generated_1E6260.c`. The first two callers select positions 0 and 1. The third selects positions 2 through 5 using the table at 0x80095B70. The constructor initializes a random phase and places 36 bytes of state at effect offset 0x170 for `func_151B9214`. The 12-byte link at record offset 0x18 stores the effect, child and reciprocal scale. Either allocation failure returns early. A null child is retained.

## Verification

- IDO emits 281 words with a 448-byte frame. After binding, 270 words match directly. Eight guarded words reorder independent operations. Three save and reuse the payload address at sp+0x40 in place of the record base at sp+0x104. Both forms store the child at record+0x1C. Eighteen relocation entries bind nine verified float constants starting at 0x800AA540.
- Five pairs of links agreed. Four neighboring routines stayed fixed. The three call sites at 0x1500982C, 0x15009858 and 0x1500A2DC and the seven helper bodies match retail.
- Across 128 cases with modeled helper calls, retail, raw C, padded and linked code agreed on calls, output and coverage of all 281 words. The 32-bit native harness passed at -O0, -O2 and -O3 and caught six mutations.
- Mirror and production Make agreed with the independently predicted image across 1,455 objects. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Two symbol entries changed order. Production ELF SHA-256 is `e05430fcd15dbec29d715b17501def736e693eef04eb03eaa1f475cfc6cfb03b`.
- The sibling recompilation configuration already lists this function. The PC port was unchanged. No gameplay or hardware tests were performed.

The recount gives 5,217 / 5,527 overall (94.39%) and 4,544 / 4,854 Game (93.61%). Another 34 matches reach 5,251.
