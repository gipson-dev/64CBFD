# Cached resource index

[findCachedResourceIndex](../../conker/src/game/generated_AEB40.c#L1524) (func_15084CB0) now produces all 19 instructions, including the return delay slot, and four relocations directly from IDO. The 20th word is alignment. This supersedes the seven guards in note 145.

The loader in generated_43D00.c records distinct resource IDs in D_800BE598. The call at 0x1508309C stores the resulting index at actor offset 0x288. An empty cache, a miss and a first-slot match all produce zero. Comparing the signed index to the last valid index (count - 1) keeps retail's signed comparison. The count comes from an unsigned byte and the loop runs only for positive counts.

## Verification

Run PYTHONPATH=. python3 -B scripts/verify-cached-resource-index.py under WSL with Unicorn installed.

- The verifier checks fresh IDO output against the production object and all 80 linked bytes against retail. The 3,096 MIPS cases checked the complete read sequence, first match, misses, duplicate IDs and full-width inputs. Counts beyond the eight adjacent slots use synthetic storage.
- Native tests passed 65,792 cases per profile at -O0, -O2 and -O3. Three mutations failed as expected. The first test draft incorrectly treated a duplicate key as absent when only its earlier occurrence was in range. Correcting the expected first index resolved the test failure without changing production source.
- The only object change among 1,475 was generated_AEB40.c.o. Text and relocation maps stayed identical for all 31 functions. The private and production ELF files agreed. The only ELF difference from the prior build was one byte in the function symbol size, now 76 instead of 72. The map, progress CSV and decompressed image stayed identical. Existing Make recipe warnings remain.
- All 5,919 linked C functions match with zero drift. All 132 assembly slots remain. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,882 guard rows cover 1,054 Game, 57 Init and one Debugger function.
