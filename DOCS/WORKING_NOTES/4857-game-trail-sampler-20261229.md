# Game trail sampler

[sampleOwnerMotionTrail](../../conker/src/game/generated_1E73B0.c#L1005)
(func_151BC794) reads the saved phase before copying the previous position.
Both reads precede the first ring write. IDO now needs 29 of the previous
33 guard rows by count. All seven relocation sites match directly.

Run `python3 scripts/verify-trail-sampler.py` with the US build and Unicorn.
The raw and retail routines produced identical return values and 512-byte
fixture images in 128 cases using the retail distance helper. The cases
include invalid owners, identity mismatches, ring wrap and phase wrap.
Three existing trail sampler tests verified the linked callback table,
dispatcher, coefficient and helper. A private 32-bit GCC comparison of the
old and new C passed 128 cases each at -O0, -O2 and -O3 with UB traps.

The private object and ELF matched the baseline. Production Make preserved
all 1,475 object hashes, the ELF, map, linked binary and progress CSV.
All 5,919 converted routines match. The independent US ROM check passed
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The assembly retention audit and Debugger float regression also passed.
No host-port or gameplay change was tested.
