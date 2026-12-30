# Init channel slot order

[initializeAudioChannelState](../../conker/src/init_B1B0.c#L1743)
(`func_1000E934`) advances both slot cursors before filling the first
pair through index -4. Advancing the 0x8000 cursor first and using a
folded jump to the pair stores recovers the retail increment at +0x94
and store at +0x9C. The two cursor variables are independent. Each
still advances four elements and the table writes retain their order.

IDO supplies 86 of 88 words, all 22 relocation sites and the 112-byte
frame. The comparison and state cursor increment at +0xBC and +0xE0
still trade places. The padder rejected a stale expected word at
each remaining site. All 49 neighboring functions retained their raw
bytes and bindings.

Run `python3 -B scripts/verify-init-channel-state.py` to compare the raw
and fitted words, simulate five paired MIPS cases and test the native
body at -O0, -O2 and -O3 with three negative controls.

The private and production links reproduced the baseline ELF. All
1,475 production object hashes remained unchanged. All 5,919 converted
functions match with zero drift. The 67,108,864-byte US ROM matches
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
