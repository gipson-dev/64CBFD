# 3267 - Text anchor positioning

## Screen and projected coordinates

Both retail call sites (0x1516ABAC and 0x1516B6A0) are in `func_1516AA70`. They pass the text record in a0. The caller is still a placeholder in C. This recovery covers only `void func_1516CC58(TextClampRecord *record)` in generated_197C20.c at ROM [0x19A108, 0x19A57C).

Flag 0x8000 selects percentage coordinates with inverted vertical placement. Flag 0x10000 enables viewport clamping on that path. The projected path calls func_1501A764 on each update but saves both coordinates and the relative angle only when the byte at 0x1F is clear. The branch delay slot sets up the camera address. The first coordinate store follows the delay slot and is skipped on later updates. Moving that store into the initialization block resolved all remaining differences.

After angle folding, projected text always goes through func_1516D0CC. Only the final horizontal draw offset is truncated to an integer. The vertical offset retains the fractional component.

## Verification

IDO emitted all 285 words in an 88-byte frame with 31 relocation sites and no new guards. The Makefile maps the single 0.01f constant to D_800A6DBC. All five link layouts matched, and all 11 other functions retained their compact and padded identities.

The MIPS harness checked 128 cases with controlled projection, clamp, sine and cosine results across retail, compact, padded and linked code. Coverage reached 270 instructions. Two branch copies and 13 correction instructions after unsigned halfword loads cannot execute. The 32-bit native replay passed at -O0, -O2 and -O3 and rejected six mutations.

The production ELF matched the whole-image prediction, including 42 reordered symbol entries. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `fd3aebf3843303c3c3202885b48935e0c5f4956fd4e5b4525ba32f6d49e4c701`. The sibling port references the function in recomp_scene. This change covers the N64 build only. Gameplay rendering was not tested.
