# Three-axis travel and sound callback

The primary pointer in preset 29 of `D_80088C90` is at ROM 0x22D8AC. The two dispatch sites at 0x15113EE8 and 0x15113FC0 pass the record in a0 through the function pointer at offset 0x38. The callback returns void. IDO produces all 428 words of the 152-byte frame routine in `conker/src/game/generated_142560.c` directly. No guards or compiler changes were needed.

## State and timing

The configuration word at +0x3C contains signed Y, unsigned duration, signed Z and signed X bytes in big-endian order. The offsets use 64-unit steps. A zero saved XY word initializes the origin. Flag 4 starts travel from rest. The high bytes at +0x80 hold progress and a signed timer. The low half stores the original Z coordinate. The output halfwords at +0x5A, +0x5C and +0x5E report displacement this frame.

Progress advances by the truncated quotient of 255 and duration. On reaching 255, the forward hold stays at 100 until the next update. On return the negative hold advances immediately from -100 to -99. The high half of +0x84 carries the sound handle and the low half the sound ID. Stopping a live handle also plays sound 131. Failed starts leave a zero handle and can retry.

## Verification and host precision

Tools `01419876` adds two probes. Run `python3 -B tools/tests/game_travel_1511575c_native.py /tmp/travel.bin` with IDO and 32-bit capable GCC, then `python3 -B tools/tests/game_travel_1511575c_guest.py /tmp/travel.bin` with Unicorn. The native probe compares the raw relocated body and runs complete cycles for durations 1 through 255 at -O0 and -O2, including sound and displacement checks. Zero duration is outside these tests. Retail divides by the configured duration without a zero check.

The guest probe exercises both dispatch fragments across 1,920 paired cases and detects a hold-length mutation. The explicit endpoint case moves (20, 1000, -30) to (532, 744, 162). Optimized 32-bit x87 arithmetic failed the Y check for duration 1. Using SSE2 single-precision operations at both levels matched the observed retail endpoint. A host build should retain those rounding boundaries. Sound calls are simulated, so playback has not been verified.

Independent prediction, isolated Make and production ELF agree at SHA-256 `3ae0e550bcc778c817b21f5bd50b052767f9e0430234153ec232fc977676d269`. All 83 neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
