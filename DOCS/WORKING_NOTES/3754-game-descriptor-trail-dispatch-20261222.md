# Descriptor trail dispatch - 2026-12-22

func_15071360 calls func_150FF084 at 0x15071388 with the current actor, slot 255 and context 1. A missing descriptor ends the operation before any counters change. Otherwise the function updates the control counters, obtains three axes via func_150FF2AC and calls func_150FF2D4. The local frame wrapper now names its actor and vector arguments and uses pointer types throughout.

The trail submission uses a projection flag based on the returned direction pointer and selects one of five variants starting at 0x327. Even the fallback origin supplies a trail. Only successful descriptor transforms trigger the additional effects. The matrix address uses the bank reloaded after func_151D3F14 and the unsigned third descriptor byte scaled by 64.

The null-first projection expression and explicit matrix bank load recover all 129 words and 13 relocation bindings directly with a 304-byte frame. The full padded object is unchanged. No new guards were used.

The 2,048 MIPS cases ran the original slot setup, call and delay slot with linked counter, descriptor wrapper, transform, fallback and projection code. The harness supplied lookup results, axes, matrix outputs and RNG, and intercepted effect endpoints. Checks covered all 256 matrix indices, missing descriptors, missing banks, failed and successful transforms, projection availability, counters and call order. The 32-bit native harness passed 65,536 cases each at -O0 and -O2 including bank replacement by an effect. Eight mutations failed at each setting.

The neighboring point transform, origin fallback and burst scale harnesses also passed on the production object. The scoped production Make invocation retained the previous CSV dependency exclusion (-o retail_word_patches.us.csv). The CSV itself was unchanged. The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,695 converted functions matched with zero address drift. Of these, 3,989 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
