# Height effects and debugger rectangle

## Game

The two attached height effects now keep the descriptor initialization and factory call in one scope after the ground query. Both name effect kind 10 locally. `createSmallHeightEffect` (`func_150C5F94`) keeps size 25 and variant 4. `createLargeHeightEffect` (`func_150C68C4`) keeps size 80 and variant 5. Each emits 81 words and nine relocation sites directly, retiring 29 guards from [Note 2345](2345-game-paired-height-descriptor-match-20261112.md).

`scripts/verify-height-descriptors.py` compares the raw compiler, retail assembly and both padded object layouts. For each function it checks 96 ordinary cases, 80 original caller cases, 80 connected factory cases, memory fault prefixes and 12 GNU links at three bases. The alias fixture completes 638 cases per routine. Ten overlapping cases per routine remain incomplete. Native 32-bit checks passed 96 cases and five mutation controls per optimization profile.

## Debugger

`fillDebuggerRectangle` (`func_16001390`) now emits all 88 words and seven relocation sites directly. An outer while loop bounds the signed row countdown. The pixel counter's lifetime ends before decrementing the row count and advancing the destination. This places the signed shift at +0x13C before the stride shift at +0x140, preserving the branch-delay pointer update and retiring both [Note 003](003-debugger-rectangle-fill-byte-match-20260924.md) guards.

No direct call or aligned function pointer was found in the retail image. `scripts/verify-debugger-rectangle.py` invokes the linked routine with the original framebuffer locator. It compares the full test buffer across 3,780 cases including both banks, three strides, rejected coordinates, signed extent wrap and all four unroll remainders. Native checks passed 2,520 cases per profile and three mutation controls. Both scripts exercise -O0, -O2 and -O3.

## Production verification

The other 40 compact functions retained their instructions and function-relative relocations. All 1,475 production object hashes, ELF, map, binary and progress rows stayed identical. All 5,919 C slots match with zero drift. The 132 assembly slots are unchanged. Independent US ROM verification passed at 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,301 guarded functions use 92,956 rows. Debugger has six guarded functions with 424 rows.
