# Scaled black overlay callback

drawScaledBlackOverlay (func_1510448C) now matches all 26 words and the relocation to [func_1517F08C](1473-color-overlay-draw-direct-match-20261017.md) directly. [Note 337](337-game-byte-scaled-dispatch-match-20260927.md) documented the guarded version. Expressing the scale as multiplication by 63 lets IDO expand the constant multiply into a shift and subtraction in the outgoing argument register. The maximum product is 16,065, so the signed calculation is safe. All six register guards were removed.

The US image contains the callback pointer at file offset 0x2313C0. No aligned direct JAL was found. The callback skips nonzero signed channels before reading owner byte 0x1B. Zero input returns the original command cursor. Inputs 1 through 4 still append five commands despite scaling to alpha zero.

## Verification

Run [the verifier](../../scripts/verify-scaled-black-overlay.py) with `python3 -B scripts/verify-scaled-black-overlay.py` from the repository root under WSL.

- Fresh unpadded IDO output and relocations agree with production. Both the callback and the 788-byte draw helper agree with the retail image.
- All 1,280 MIPS cases passed across five channels and every input byte. The test executes the actual draw helper and checks all 255 emitted packets, the unchanged buffer on skips, stack restoration and cursor advancement. Gated cases use an unmapped owner.
- The native SDK32 harness uses a draw spy and passed 768 cases each at -O0, -O2 and -O3. It rejected altered scale, record offset and zero-gate behavior.
- The private four-function object and independently linked ELF were byte-identical. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,932 guard rows cover 1,060 Game, 57 Init and one Debugger function.
