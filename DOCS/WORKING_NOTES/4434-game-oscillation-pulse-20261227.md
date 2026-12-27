# Particle oscillation and scale pulse

The [earlier recovery](464-game-oscillation-angle-update-match-20260929.md) left seven guards. Writing the expression as base + amplitude * sinf(phase) restores the floating-point register order under the existing IDO profile. updateOscillationAndPulse (func_151B8BE0) now matches all 29 words and five relocations with a 24-byte frame.

The retail table at 0x80089760 contains the callback at index 23 (ROM 0x22E27C). The dispatcher func_151303EC passes the particle and previous position at 0x15130A38 and tests v0 at 0x15130A44. The former void declaration lost this contract. The callback now returns the result of func_151D9450. Both translation units include the particle and vector definitions moved to particle_update.h.

## Verification

Run `python3 -B scripts/verify-oscillation-pulse.py` under WSL.

- The [verifier](../../scripts/verify-oscillation-pulse.py) checks both raw IDO slots and the linked retail instructions. It ran 216 cases from the dispatcher selector load through its result branch with the original sine, angle wrapping, pulse and table lookup routines. The reference uses the guest sine result. Checks cover the entire 256-byte fixture, phase wrapping, both scale axes, frozen effects and context forwarding.
- Native 32-bit tests with controlled helpers ran 2,145 cases per profile at -O0, -O2 and -O3 including signed return forwarding. All three mutations failed as expected.
- The private four-function callback object, 31-function dispatcher object object and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 89,015 guard rows cover 1,066 Game, 57 Init and one Debugger function.
