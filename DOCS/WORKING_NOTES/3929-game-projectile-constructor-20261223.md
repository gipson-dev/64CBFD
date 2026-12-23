# Projectile constructor - 2026-12-23

Recovered func_1506C460 in game_981E0.c using the six callers and shared declaration from [Note 3928](3928-game-actor-launch-abi-20261223.md). The function counts active projectiles, selects or reuses a slot, transforms the launch origin, chooses the model, applies targeting overrides and initializes the resulting actor.

## Launch and aiming

An explicit origin takes priority. Otherwise the source actor supplies a joint matrix or a fallback point 50 units above its position. D_80099AD8 provides signed XYZ offsets and the joint for each command. D_800C3E90 selects packed fixed-point or floating-point matrices. The height parameter sets a lower bound relative to source Y.

Automatic targeting excludes commands 4, 5, 9 and 10 and variants with bit 0 set. Commands 2 and 18 lower the target by 30. Variant bits 1 through 5 independently control the player heading, vertical correction, heading spread, four-frame lead and target slot copy. Predictive aim replaces the preceding trajectory.

## Matching evidence

The 643-word IDO body has a 256-byte frame, 95 relocations and both retail switch layouts. The raw 17 and 16 destinations and all 113 neighboring destinations match retail after rebasing. Six adjacent float constants are unchanged. Ten existing LO16 expectations moved by 132 bytes. No instructions were inserted or removed. The 305 new guards cover compiler register allocation, scheduling, stack offsets and relocation aliases. The result is a linked match with substantial compiler-only work remaining.

The expanded `scripts/verify-1506c460-launch.py` passed 984 cases on each decompressed image. These include 640 selection and origin cases, two ride callback paths, 38 matrix cases and 304 targeting cases. The matrix tests run the game transform and packed conversion. Allocation, effect, search and trigonometric helpers are modeled. This is not gameplay validation.

The private tests in conker/build/asm-3929-private also compared all 26 actor records and helper call sequences between raw MIPS and retail in each case. Native 32-bit -O0 and -O2 builds matched 797,384 bytes of selected actor records across the 982 direct cases with modeled helpers. Both builds caught mutations to the reuse threshold and target height adjustment.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,875 converted functions match. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 176 remain in assembly totaling 135,612 bytes. The stack frame queue now has 40 entries.
