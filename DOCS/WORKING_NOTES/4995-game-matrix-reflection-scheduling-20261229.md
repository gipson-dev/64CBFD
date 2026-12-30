# Game matrix reflection scheduling

[reflectMatricesAndFade](../../conker/src/game/generated_61D10.c#L278)
(`func_15034F30`) reloads the volatile mode before testing the near fade.
Comparing the mode-zero result explicitly with zero keeps that single read
and changes IDO register allocation. The 486-word body still has a 400-byte
frame and the same 16 relocation sites. One newly differing word at +0x184
pairs with the delay slot at +0x188. IDO tests the mode in the delay slot
and branches to +0x360 for the subtraction. Retail uses a branch-likely
instruction with the subtraction in its delay slot and targets +0x364.

The [verification script](../../scripts/verify-matrix-reflection.py) checks
fresh IDO output and all 153 remaining guards, down from 230. The raw and
fitted routines agreed with retail on public memory and helper calls across
4,800 guest cases, 48 alias cases and 18 live argument cases. Caller checks
cover 19 argument slots. Native tests covered 256 fixtures each at -O0 and
-O2 with four negative controls.

The private object and ELF matched the baseline byte for byte. A focused
Make rebuild preserved all 1,475 object hashes, the ELF, map, binary and
progress CSV. All 5,919 converted functions match, including 845 guarded
functions. The US ROM passed the 67,108,864-byte comparison with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
