# Ground oscillator random draws

[notifyOrCreateGroundOscillator](../../conker/src/game/generated_1D6E80.c#L647)
now captures the third random value before calling the effect factory.
The first draw supplies the low byte. The third and second provide bits
one and zero of the next argument. IDO now spills and reloads the first
two draws at retail stack offsets 0x4C and 0x50. Only instructions at
0x1E8, 0x1F0, 0x1F4 and 0x1F8 changed. All 16 relocation sites and the
other 40 functions stayed fixed. Six guards remain for the floating-point
base and range loads and stores. IDO emits 160 of 166 words directly.

Run python3 -m unittest tools.tests.test_game_ground_oscillator_schedule
with PYTHONPATH=. after building. The seven-path proof now compares raw
state without correcting stack offsets. The tests include 1,094 guest
and 228 dispatcher cases per version. The private native harness passed
608 cases per profile at -O0, -O2 and -O3. Six mutations failed as
expected, including exchanging the first and third draw uses. The
helper models do not establish gameplay or hardware behavior.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines match. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5396-private.
