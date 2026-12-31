# Init channel event timers - 2026-12-31

[updateChannelEventTimers](../../conker/src/init_B1B0.c#L850)
(func_1000CEAC) emits 50 of 275 words directly, up from 45. An IDO
label before the even timer subtraction recovers five words. The raw
frame is 160 bytes and retail uses 152. The remaining 225 guards cover
frame, register and scheduling differences.

## Queue and decode

[Game setup](../../conker/src/game_2D4B0.c#L11) registers three queues
through func_10008570 and func_10017AF0 in the sequence player's unk84.
[func_10019CFC](../../conker/src/libultra/audio/init_19B50.c#L48)
packs the sample counter, bit 4 and a three-bit selector. The sequence
player also sends [two event forms](../../conker/src/libultra/audio/n_csplayer.c#L603).
For selectors 0 and 1 with bit 4 set, retail shifts right arithmetically.
The old unsigned shift produced 0x04000000 for 0x80000011 instead of
0xFC000000. Before the fix 384 of 1,155 synthetic cases disagreed with
retail in raw IDO. The linked image already had the signed instruction.

## Verification and limits

The [verifier](../../scripts/verify-channel-timers.py) checks the caller
at 0x1000D918, the linked slot and all 37 relocations per object. Raw
IDO and 32-bit native C at -O0, -O2 and -O3 each matched retail for
1,155 cases spanning three channels, all mode branches, all selectors,
multiple messages, voice transitions and null entries. Queue receives,
voice helpers and the Game callback were modeled. The other 49 raw
functions and the data and literal sections stayed unchanged.

Selector 2 first with mask 1 and mode 0 copied the stack fill (11 or
99) into step 0 in both binaries. This is an uninitialized read in C.
The verifier keeps the compiler warning visible and checks that native
cases always seed the period before use. Only guest code runs the two
unseeded probes. Whether real sequences allow this ordering is unknown.
No speculative initial value was added. Gameplay and hardware were not tested.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 66,255 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
