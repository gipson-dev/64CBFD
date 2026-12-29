# Init channel state relocations

[initializeAudioChannelState](../../conker/src/init_B1B0.c#L1739) (func_1000E934) groups the initial channel index and six table pointers into a single comma expression. C sequences those assignments in the existing order. IDO now schedules the low halves of the addresses and the counter reset in retail order. The table writes, player stops and record sentinel loop are unchanged.

Compared with [Note 4632](4632-init-channel-state-scheduling-20261228.md), the guards at +0x44, +0x48, +0x4C, +0x54, +0x58 and +0x5C are gone. All 22 relocation sites and 70 of 88 words match directly. The 112-byte frame remains intact. The remaining 18 guards cover the inner slot loop and post-stop state clear scheduling.

## Verification

After building US, run `python3 -B scripts/verify-init-channel-state.py` in WSL. The [verifier](../../scripts/verify-init-channel-state.py) now requires the entire opening 24 words and all bindings to match directly. It checks the linked slot, two static callers, five paired MIPS cases and native builds at -O0, -O2 and -O3. Each native profile rejected three negative controls. The player stop and memory clear calls were modeled. Hardware audio and gameplay were not tested.

The independent 50-function object and linked ELF matched the baseline. Production Make preserved the plan, all 1,475 object hashes, ELF, map, extracted binary and progress. The assembly inventory passed. All 5,919 converted functions match with zero drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Debugger follow-up

Private variants of func_16000F8C using unsigned shifts, masks, magnitude temporaries and combined predicates retained at least two differences. The current pair remains in place. The [float verifier](../../scripts/verify-debugger-float.py) passed 6,144 cases per stream and detected both one-word omissions. The smallest positive subnormal and negative zero still distinguish the two partial patches.
