# Note 3452 - Light selection and shadow projection

## Behavior and caller

Retail func_15186794 calls at 0x15186B8C with actor and shadow indices, three extents and the previous distance. It reads f0 and stops on zero. Its production C placeholder remains outstanding. The recovered helper selects the closest eligible light beyond the previous pass, falls back only on the first pass, fits the projection to eight corners and computes opacity. The clipper now explicitly reads opacity once per output vertex to preserve its original code with the volatile declaration.

## Match audit

The 368-byte frame and all 674 final words match ROM 0x1B1818 through 0x1B229F. Before normalization 644 words match. Thirty expected-word changes cover 26 vector-scaling words, two perspective argument moves and two commutative opacity operands. Four additional relocation entries bind the vertical scale at D_800D3680 + 4 without changing linked values. The nine literals starting at D_800A7354 agree with the existing 36-byte pool.

Symbolic checks for both distance branches compared the arithmetic sequence, memory effects and live registers. Retail loads delta.x before the branch and retains the scaled result in f20 until its store. The compiler loads it inside the branch and stores it earlier. Both reload f20 in the delay slot at word 249. Registers f0 and f2 are overwritten before subsequent use. No neighboring function bytes or relocations changed.

## Validation

The retail, raw and guarded routines agreed on 1,024 MIPS cases using retail math code, including 403 nonzero returns. Separate 32-bit native checks with controlled helpers passed 1,024 cases each at -O0 and -O2. Tools commit 6130e633 checks the linked function, fallback, strict distance boundary and opacity. The retail integer distance estimate for (180, 240, 0) is 301. All 66 selected tests passed. Gameplay rendering remains untested.

Independent prediction, isolated Make and production ELF SHA-256 agree at `f491c42588f60eebfbbf116c6d2e499402ba597c6e48ca04e7e053b1b84a2078`. The comparison accounted for eight reordered symbol records. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged.

Total 5,404 / 5,513 (98.02%). Game 4,731 / 4,840 (97.75%). All 109 remaining differences are in Game.
