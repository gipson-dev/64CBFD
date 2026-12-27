# Game height offset response

[updateHeightOffsetResponse](../../conker/src/game/generated_142560.c#L501) (`func_1511617C`) now emits 66 of 86 words directly with all seven relocations intact. This removes seven of the 27 guard rows from [Note 1958](1958-height-offset-response-guarded-match-20261101.md).

Each branch names the scaled correction before adding it to velocity. The clear-flag path approaches zero. The other path approaches -20 or -40 depending on the type table. The saved Y still supplies feedback, while the gap check reads live Y after the query. Both differences wrap before conversion to float.

Four guards account for the 32-byte compiler frame versus 40 bytes in retail. Sixteen cover floating-point register choices and the operand order of the final addition. This remains a guarded function.

## Verification

Run `python3 -B scripts/verify-height-offset-response.py` after building. It checks the raw object, all 20 expected and replacement words, production object, linked slot and 344 retail bytes at 0x14362C.

- Private and installed runs each covered all 86 words across 3,072 guest cases, three address layouts and four alias settings. The 83 fault prefixes compare the guarded forms only. The historical oracle's four exact slots reuse two streams, installed and independently normalized.
- The installer selected row 51. Both indirect caller windows passed 96 cases in total. Another 1,024 cases executed the original 54-word query with four modeled services.
- Native runs passed 2,048 cases each at -O0, -O2 and -O3 with UBSan, canaries and eight effective negative controls. No gameplay or hardware tests ran.

Focused Make preserved the complete 84-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,562 guard rows remain across 993 Game, 57 Init and one Debugger function.
