# 3321 — Four effect submissions

`func_1500E470` dispatches through `D_80082D90` at 0x1500E55C. Slot 13 at 0x80082DC4 selects `func_150113E0`. It calls `func_151407D0` four times with different positions. Each success copies seven floats (28 bytes) to result + 0x170. The prior commented draft copied only 12 bytes. A failure leaves subsequent submissions enabled.

## Stack copy boundary

The helper copies 0x7C bytes from sp + 0xAC to result + 0x110. The 0x108-byte frame supplies 0x5C bytes, so retail reads 32 bytes from the caller stack. The 28-byte copy to result + 0x170 overwrites the final 28 of those bytes. The preceding four bytes at result + 0x16C can retain caller data. The IDO build preserves the retail layout. Native builds extend the source buffer to cover the entire copy and zero-initialize it. The native tail is a deliberate deterministic choice. No claim is made that padding or caller data matches on native builds.

## Verification

IDO emitted 223 words. The raw linked function matched 183 positions. The 41 guards cover floating-point register allocation and independent scheduling, including one relocation-only change. Seven entries touch relocations. There are 44 relocation sites, no inserted or omitted words and no neighbor changes. Five paired link layouts passed. The padder rejected stale word and relocation inputs.

Across 256 guest cases, each of 16 allocation masks ran with 16 stack patterns. Retail, compact and padded code reached all 223 instructions and agreed on initialized fields and call order. Native i386 GCC at -O0 and -O2 reproduced 245,760 observation bytes with simulated helpers. The native test separately checks the extended tail. Gameplay remains unverified.

The predicted image, isolated Make build and production ELF share SHA-256 `7d71ac516b6671a4766dcecefc28af27607c5a890396e049cbdcc17e9eaf77e6`. Forty symbol positions moved. All 5,947 other checked slots and 189,088 protected data bytes stayed unchanged. All 768 tests passed.
