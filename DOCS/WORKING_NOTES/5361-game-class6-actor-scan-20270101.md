# Class-6 actor scan

[Site 37](5360-loop-continue-screen-20270101.md) led to a reduction from
27 to eight modifying guards in [func_150A0D8C](../../conker/src/game/generated_CDE80.c#L171).
A single early continue brought the fixed-offset differences to 17.
Writing the record base before the byte offset in three address calculations
brought that to 14. Separating the interaction and actor type checks restored
the compiler's register choices for the loop bound and effect mode.

The remaining eight words at +0x224 through +0x240 reorder independent
arguments to the type-1 effect call. All 512 combinations of introducing
local copies for the nine arguments after the mode left at least eight
differences in the batch screen. No extra locals were adopted. The final
single-unit compile matches 165 of 173 words directly. The 128-byte frame
and 14 relocation sites are preserved, including the radius literal binding.

## Verification

The private replay in conker/build/asm-5366-private used the historical
class-6 oracle with the current declarations and void effect provider.
Retail, raw and fitted execution passed 311 scenarios covering all 173
instructions. The connected checks passed 24 cases including the effect
provider's early return. The fault tests covered 692 execution cuts on
retail and fitted code. Native 32-bit runs passed 203 cases at each of
-O0, -O2 and -O3 and rejected eleven negative controls.

Both compiler profiles preserved all 27 neighboring bodies and relocations.
The fitted object, private ELF and code image matched. Targeted production
Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 functions match after linking. The 67,108,864-byte US ROM retains
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Game now has 60,578 guard rows. The total is 66,924, including 64,220
modifying rows. The scan still uses guards, so guard-free C stays at
5,161 of 5,919 (87.19%).
