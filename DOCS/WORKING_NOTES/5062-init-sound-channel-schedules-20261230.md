# Init sound and channel schedules

| Function | Direct words | Guard rows | Frame |
| --- | ---: | ---: | ---: |
| [Submit sound request](../../conker/src/init_EB00.c#L504) | 66 to 74 of 109 | 43 to 35 | 40 bytes |
| [Initialize channel state](../../conker/src/init_B1B0.c#L1743) | 70 to 84 of 88 | 18 to 4 | 112 bytes |

IDO folds the jump to the discarded request return. The channel initializer advances independent cursors in a different source order and separates the slot fill, pointer advance and channel clear. The remaining four channel guards exchange a store with its pointer increment and a loop comparison with an independent pointer increment. All 22 channel bindings match directly.

## Verification

- The [sound request verifier](../../scripts/verify-init-sound-request.py) checks every changed word and relocation against the 35 guard rows and checks the caller at ROM 0x10320. Raw and retail code each passed 128 cases. Native C passed 128 cases and two negative controls per profile at -O0, -O2 and -O3.
- The [channel verifier](../../scripts/verify-init-channel-state.py) checks the four precise raw instructions and retains the earlier direct cursor checks. It compares both callers with retail and runs five memory patterns on each stream. Native C passed all three profiles with three negative controls.
- The sound request preserved 53 raw neighbors under three compiler profiles. The channel initializer preserved 49 other compiler functions before assembly processing. Both complete fitted objects and the private ELF matched the baseline.
- Production Make preserved 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions match without drift. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

No handwritten assembly or host code changed. Guard-free coverage remains 5,086 of 5,919.
