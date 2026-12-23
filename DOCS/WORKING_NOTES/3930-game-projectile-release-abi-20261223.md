# Projectile release interface - 2026-12-23

func_15073FA0 takes no arguments. Both direct callers ignore the result. The animation dispatcher invokes it through a void callback at D_800863FC[155]. The routine can exit after failed lookup or creation without setting a consistent return value. Corrected the owner and generated_11FF10 declarations to agree with generated_90840 and the dispatcher.

| Caller | Transfer | Detail |
| --- | --- | --- |
| func_15065A5C | 0x15069F78 | Command store in the delay slot |
| func_150F34F4 | 0x150F40E4 | Cooldown store in the delay slot |
| func_1506AD30 | 0x1506AEC0 | Table lookup at 0x80086668 |

## Reproduction

Run `python3 -B scripts/verify-15073fa0-release.py` with Unicorn. Each decompressed US image passed 768 cases starting at the direct calls or the event lookup with prepared registers. The test executes the delay slots and release body, models allocator, transform, audio, random and effect helpers, and stops at the return address. It checks failed lookups, joint and fallback origins, fuse transfer, angle wrapping, special modes and target writes. It does not exercise full caller setup or gameplay.

## Remaining work

The private C candidate passed the same cases when bound in isolation. It emits 433 words with a 136-byte frame against 425 retail words. Compare global pointer reloads, speed spills and the two sound branches next. Keep the two random draws in explicit order. The production body remains assembly. No guards or conversion credit added.

Two IDO compiles preserved all 1,475 objects, the ELF, map, progress files and 189,088 protected Game bytes. All 5,875 converted functions still match with 176 assembly routines remaining. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
