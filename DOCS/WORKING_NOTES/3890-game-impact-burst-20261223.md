# Impact burst and surface marks

Both retail calls come from func_15137610. The call at 0x151377F8 selects kind 1 for actor types 5, 173, 174 and 175. The call at 0x15137824 selects kind 0, including world hits. The callee masks the selector to one byte. Both calls supply start, end, an optional direction, selector, slot and context. The aligned ROM scan found no pointer reference.

func_15137C64 returns zero for an unusable segment. Otherwise the routine emits a primary effect and four to seven particles. Result 2 skips both the secondary scatter and surface probes. A zero override can leave both transverse axes unwritten in func_15146078. IDO retains the original stack reads. Other compilers initialize both to zero to avoid undefined reads. That fallback can differ from retail stack residue.

With a complete basis the secondary scatter emits four to seven particles. If D_800BE616 is set, three to six probes can produce marks. Each requires a hit, an accepted material and a distance strictly below 1999. The zero-width random draw still advances the generator. The non-IDO path sequences the draws explicitly.

The existing strict IEEE profile emits the full 432 words with a 344-byte frame and 49 relocations. Twelve guards bind six ROM-checked floats. Four reorder the independent surface pointer, radius and point setup at words 301 through 304. Two existing expected offsets in func_15137610 and func_1513A5E0 advance by 24 bytes. The padded object matches the previous object exactly. Corrupting either the expected load or its relocation caused rejection.

The MIPS harness ran both dispatcher paths across 256 cases with controlled basis, random, polar, probe, material and effect helpers. Retail, raw and padded traces agreed on all 89,168 trace words. Native 32-bit -O0 and -O2 matched the same traces and detected mutations to the distance cutoff and result-2 branch. The controlled basis returns defined vectors even on result 2. These tests do not verify arbitrary stack residue or visible gameplay.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected data bytes stayed identical. Only this function changed language in the progress tables. All 5,834 converted functions match without drift. The independent US ROM check matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory accounts for the original 541 slots. There are 217 remaining assembly functions covering 178,644 bytes with 78 frames.
