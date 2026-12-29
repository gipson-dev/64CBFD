# Game region height bounds

[emitHeightSampledRegionParticles](../../conker/src/game/generated_1D2B10.c#L57)
(func_151A5660) now sequences the mode 2 upper and lower height assignments
in one comma expression. IDO emits words 192 and 194 directly, leaving 33
guarded words out of 403. The 264-byte frame, 36 relocation sites and
random draw order remain intact. See [the earlier recovery](4642-game-region-particles-20261228.md).

Run `python3 scripts/verify-region-particles.py` after linking. It now checks
the expected and replacement instructions and relocations for every guard.
The proof covers seven opening paths and 42 iteration paths with the two
commuted multiplies normalized to retail order. The raw, fitted and retail
streams passed 793 guest cases and 384 connected caller cases each. The
native harness passed 764 cases per profile at -O0, -O2 and -O3 and caught
eight deliberate changes. These checks do not model hardware exceptions.

The private object and ELF matched the baseline. Production Make preserved
all 1,475 object hashes, the ELF, map, linked binary and progress CSV.
All 5,919 converted routines match. The independent US ROM check passed
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The assembly retention audit and Debugger float regression also passed.
No host-port or gameplay change was tested.
