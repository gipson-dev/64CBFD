# Game attached emitter scheduling

The attached particle emitter `func_150BB760` in `generated_E8C10.c` now matches all 255 words and 32 relocations before padding. The 248-byte frame and the other seven compiler functions in the unit are unchanged.

The jump to the adjacent label folds away in IDO and keeps the descriptor store before the random call. A separate full-width draw supplies the low six spread bits. IDO schedules the actor Y reload after the height draw in the inline expression. Other compilers retain the explicitly sequenced draw so that a callback can update Y.

## Verification

The existing emitter oracle and native harness were run privately against the current source with the spread mutation retargeted to the new local. Retail, bound compiler output and the private link passed 1,026 emitter cases including mapped null inputs, 264 caller cases and 128 factory wrapper cases. All 255 instructions were visited. The caller ignores the result. The allocator backend remains modeled. Native checks used 512 non-null cases each at -O0, -O2 and -O3 and detected all 18 negative controls.

The private object and ELF matched the baseline byte for byte. Production retained all 1,475 object hashes, the link map, binary and progress CSV. All 5,919 converted functions matched. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. No host-port or retained assembly changes were required.
