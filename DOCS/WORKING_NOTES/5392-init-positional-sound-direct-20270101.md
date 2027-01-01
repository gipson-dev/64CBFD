# Init positional sound request

[allocatePositionalSoundRequest](../../conker/src/init_EB00.c#L504)
(func_1000FA64) now emits all 109 words and 17 relocations directly
under the existing IDO profile. This retires the last 35 guards.

The reserved index stays fixed even when the active count changes.
Writing the payload through D_80041FE0[index] lets IDO group argument
loads before the field stores. The earlier flag writes and final handle
read still use the pointer to that same array element. The failed lookup
still leaves the reservation counted. The 40-byte frame is unchanged.

## Verification

- [Request verifier](../../scripts/verify-init-sound-request.py) now
  rejects any guard row and requires exact raw bytes and relocation
  bindings. Retail and raw MIPS each passed 128 cases. Native execution
  passed 128 cases and two negative controls per profile at -O0, -O2
  and -O3.
- [Actor caller](../../scripts/verify-actor-sound.py) passed 504 cases
  per guest stream and 2,560 SDK32 cases per optimization profile.
  These tests use modeled helpers and do not exercise audio playback.
- All three compiler profiles retained the 53 neighboring routines and
  their relocation maps. The existing pointer/integer warning at the
  func_1000FD38 call also occurs in the original source.
- The private object, ELF and code image matched production. Targeted
  Make preserved all 1,475 object hashes, ELF, map, binary and progress
  CSV. All 5,919 linked functions match. The 67,108,864-byte US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
  Debugger floating-point and assembly retention checks passed.

Private evidence is in conker/build/asm-5398-private.
