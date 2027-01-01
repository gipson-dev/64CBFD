# Init audio task submission stack layout

In func_100095A0 the physical buffer address now spills at sp+0x3C
instead of sp+0x38. Declaring the command pointer after the count array
and consistently using its middle element lets IDO emit the retail accesses
at 0x20, 0x38, 0x50 and 0x68. The n_alAudioFrame implementation in
src/libultra/audio/n_synthesizer.c writes one count through cmdLen.
67 of the 139 instructions still use guards.

The screen used 288 declaration, count and boundary variants plus the
control. Separate screens of 1,400 channel-reset variants and 1,852
sequence-replacement variants did not improve func_1000E934 or
func_10008CE8. Neither was changed.

Both compiler profiles for init_8F90 were fitted together. The object,
private ELF and code image matched production. Targeted Make preserved
all 1,475 object hashes, ELF, map, binary and progress. A private native
harness exercised 64 combinations of threshold, cooldown, physical
alignment, command output, queue index and completed buffer on each
version at -O0, -O2 and -O3. It uses modeled services and simplified
structures. The audio-thread verifier covers the caller with submission
stubbed. Playback was not tested.

All 5,919 linked functions match. The 67,108,864-byte US ROM retains
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Init has 6,263 guards.
The US ledger has 66,834 rows, 64,093 modifying and 2,741 check-only.
Guard-free C remains 5,162 / 5,919 (87.21%).
Private evidence is in conker/build/asm-5373-private.
