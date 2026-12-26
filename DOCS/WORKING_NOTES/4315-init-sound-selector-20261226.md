# Init nonrepeating sound selector

[Note 607](607-init-nonrepeating-random-selector-match-20260930.md) recorded eleven guards on `func_1000F568` (`selectSoundVariant`). Keeping the two mask copies as signed words, resetting both and shifting an unsigned one recovers the missing reset, branch distances and operand order. The pointer is computed after the null check. The current compiler emits all 84 words, 83 directly matching retail, with three original relocation sites. Both compiler profiles preserve the 53 neighboring raw functions.

One guard remains at 0xB8. The initial bit test reads a0 while retail reads v0. Both hold the same byte from the state table or the same reset value of 255. The verifier checks their equality at the instruction. The other 83 words and all relocations agree without edits. No function receives new direct credit.

Run `python3 -B scripts/verify-init-sound-selector.py`. The verifier compares the caller instruction and delay slot at 0x10011F7C, the fresh IDO object, fitted slot, ELF and US image. For choice counts two through seven, all 256 mask bytes and every initial choice are covered. Additional cases exercise the first, final and out-of-range base indices, null state, single choices and larger counts. The random provider is modeled. As in retail, the divisor must be nonzero. No audio playback or hardware testing was performed.

Both guest images passed 7,020 cases each. Native SDK32 passed 7,020 cases and rejected three incorrect controls per profile at -O0, -O2 and -O3. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing pointer warnings remain. The 5,919 linked slots still match, with 132 retained assembly routines. The complete 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,499 guard rows remain across 1,218 functions. Init stays at 433 of 492 direct matches.
