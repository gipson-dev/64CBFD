# Timed HUD fade and effect height

| Native name | Retail name | Words | Relocations | Guards removed |
| --- | --- | ---: | ---: | ---: |
| drawTimedHudFade | func_151EC178 | 30 | 6 | 19 |
| updateEffectHeightByte | func_1518B1D8 | 35 | 0 | 10 |

The retail Game tables at 0x8008FFF8 and 0x80089924 hold these entry points. No direct J or JAL targets were found in the retail binary. The tests use the table entries and model the two downstream drawing services.

[Note 510](510-game-timed-hud-fade-helper-match-20260929.md) describes the white text fade. Reading the timer directly and scaling the same alpha temporary reproduces IDO's register choices. The unsigned shift preserves the low 32 bits before the signed upper clamp. The callback returns the same display list, including when it skips drawing through tick 1500.

[Note 684](684-game-clamped-height-byte-match-20261002.md) describes the height byte. Choosing the smaller value after both clamps recovers the branch and delay slot. Multiplication by four keeps the signed 16-bit limit well-defined even below zero. Negative inputs leave the byte unchanged.

## Verification

- `scripts/verify-hud-fade-effect-height.py` compares raw IDO bytes and relocations for both slots. Each retail and linked image and each SDK32 profile (-O0, -O2, -O3) passed 1,024 timer and 1,024 height cases. Cases include signed timer extremes, fractional heights and both signed limit extremes. The guest check compares all 0x174 bytes of the effect. Three controls rejected changes to the fade threshold, text index and height multiplier.
- `scripts/verify-pool-bindings.py` passed the shared source unit regression, including 420 caller prefixes per image, 2,048 native cases per profile and five negative controls. These are focused execution tests. Visual gameplay remains untested.
- Both symbols now include their existing zero return-delay word. Only the predicted two size bytes changed in the ELF. Both owner objects matched their predictions. The 1,473 other objects, map, binary and progress rows were unchanged. All 5,919 linked C functions match. The inventory retained 132 assembly slots. The independently reproduced 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Direct matches total 4,572 of 5,919 (77.24%). Game has 3,972 of 5,246 (75.71%). The 1,347 remaining guarded functions use 93,645 rows.
