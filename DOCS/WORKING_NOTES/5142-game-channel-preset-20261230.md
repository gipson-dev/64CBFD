# Channel preset initialization

[initializeChannelPreset](../../conker/src/game_36680.c#L648)
(`func_1500AD84`) saves the caller's options before testing preset 255.
The compiler folds the jump to that test. An explicit destination pair
and two signed halfwords keep both coefficient loads ahead of the stores.
The sentinel path still clears the channel value and both paths clear
the pending flag and write the two base bytes.

The compiler now matches words 1, 2, 52, 56?62, 66 and 67 directly.
Word 45 needs a new source-register adjustment for the first coefficient
store. Its temporary changed from t9 to t0 alongside the load at word 39.
All 32 raw relocation sites are unchanged from the previous compiler
output. The net guard count fell from 47 to 36 across the 97-word slot.

Run `python3 -B scripts/verify-channel-preset.py` after building the US
image. The [verifier](../../scripts/verify-channel-preset.py) checks the
source object, ledger, fitted bytes, ELF, retail image and call site.
All 3,240 guest cases matched the ordered memory trace and exercised
every instruction. Private replay covered 3,240 call windows and 32
runs of the 15-channel loop at 0x1500BF40 in `func_1500BEC0`.
These checks cover the loop only. The native harness used synthetic
preset storage and 3,240 cases with 12 mutation checks at each of -O0,
-O2 and -O3. Its second-byte mutation followed the current variable
name `preset` in place of the historical `base`.

The other 81 functions retained their raw bytes and relocations.
The fitted object, all 1,475 object hashes, ELF, map, binary and progress
matched the baseline. All 5,919 converted functions matched with zero
drift. The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
