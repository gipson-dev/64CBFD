# Actor point emitter matches directly in C - 2026-12-24

Casting the mode to a byte at both calls lets IDO preserve the value at SP+0x24 in the 88-byte frame. The point selector must succeed before the primary effect runs. Amounts of 76 or more also emit a second effect using the updated position and metadata.

## Verification

- Run `python3 -B scripts/verify-point-emitter-150beacc.py` from the repository root. All 89 words agree between the unpatched compiler output, padded owner and US ROM. Changing the two candidate stack slots independently confirms that each stream reloads the retail slot.
- The fixture checks the callback and count at ROM offset 0x22EBFC. Two dispatcher windows passed 320 cases. The guest oracle covered all 89 words in 16,384 cases per stream, including upper mode bits, both stack alignments, provider mutations and the 75/76 threshold. Floating-point conversion uses a bounded model.
- Native 32-bit tests at -O0, -O2 and -O3 each passed 5,120 cases across all 256 mode bytes. The selector and emitters are modeled. These checks do not establish gameplay behavior.
- Run the verifier after linking. The first production run overlapped linking and failed to resolve `func_150BE9B0`. After confirming the finished ELF hash matched the baseline, the unchanged verifier passed.
- Make rebuilt one owner. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,644 word guards across 1,778 functions and 4,137 guard-free functions.
