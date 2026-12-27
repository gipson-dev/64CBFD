# Game signed halfword approach

[approachRecordValue](../../conker/src/game/generated_142560.c#L1797) (`func_151193F4`) now emits all 56 words directly with no relocations. This retires all 32 guard rows from [Note 1871](1871-record-signed-halfword-approach-match-20261030.md).

The callback keeps its void(u8 *) interface for slot 38. A local record view names the signed value, packed rate, flags, step, scale and tagged origin. Using the value field directly and masking the origin before sign extension restores the original register allocation and comparison order.

The origin initializes even with a zero step. The product wraps before signed division by 256. Reaching the target during a move keeps the low flag bits clear until a subsequent comparison finds equality. The apparently redundant OR with zero preserves a retail read and store.

## Verification

Run `python3 -B scripts/verify-record-halfword-approach.py` after building. It checks the direct IDO output against the production object, ELF and 224 retail bytes at 0x1468A4. The current verifier checks the installer and dispatcher windows in the linked image without relying on the obsolete placeholder assertion in the historical test.

- Private and installed runs passed 2,968 cases per stream covering all 56 instructions and 48 access prefixes including seven delay slots.
- The 22-word installer window selected slot 38 at 0x80088E58. The five-word indirect call window passed 64 cases per stream. Only these windows were exercised in the parents.
- Native SDK32 tests passed 524,288 cases per optimization level at -O0, -O2 and -O3 with UBSan. Nine deliberate mutations were detected. No gameplay or hardware tests ran.

Focused Make preserved the complete 84-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,569 guard rows remain across 993 Game, 57 Init and one Debugger function.
