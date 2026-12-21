# Multiplayer hit scoring and voice selection

## Caller and behavior

The sole aligned direct call in the US ROM is at 0x1505BE00 in `func_1505B9C4`. The caller uses the source or its one-based owner, the target in s0 and the event byte at sp+0x67. It ignores the return register. The recovered void routine also resolves an out-of-range source through its owner byte. It rejects invalid slots before recording the attacker with bit 7 set in the target's attribution byte.

The routine separates the active slot count from the count used for statistics. Opposing teams increment the hit counter, with a separate event-0x2E counter. A defeated teammate increments a different counter unless the event is 0x2D. Defeating an opponent can increase the score up to 9,999 and trigger the team update. Self hits, targets without control data and defeated attackers skip voice selection after accounting.

Character IDs 0x75, 0x80, 0x3B and 0x88 use different voice tables, delays and random conditions. Event 0x33 has its own target sound. The byte at control offset 0x1AC lies just beyond the named struct126 fields. The test uses extended backing storage for that byte.

## Verification

IDO 5.3 emits all 604 instructions directly with an 88-byte frame. No retail word guards were added. The 2,416 bytes at ROM 0x2134A4 match SHA-256 `cf683c8f5972bd4b01946adf3bb3a70cc088ec86c825bf60c313033e61801c1c`. All 59 neighbors remained unchanged.

Tools commit `c7ddd3e6` checks the linked caller, compact IDO output, padded object and ELF. Run `python3 -B -m unittest tools.tests.test_game_hit_151e5ff4` from the built US checkout with Unicorn and 32-bit GCC. The 4,096 cases compare retail MIPS with native C at -O0 and -O2 using controlled random values and helper returns. They compare the statistics buffer, attribution bytes, control flags and helper calls. Removing the attribution store fails the replay. Audio playback and gameplay remain untested.

The independent prediction, isolated Make and production ELF agree at `b359cc3ab7aa11f21899b1fe88813d16e093bb1796ccd9e0ed9f96c5af87f16b`. The checks preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. No symbol positions moved. The production recount reports zero drift and 42 remaining Game differences.
