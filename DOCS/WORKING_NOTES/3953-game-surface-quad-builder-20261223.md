# Surface quad builder - 2026-12-23

The last assembly provider in game_169510.c, func_1513E2AC, is now C. See [Note 3944](3944-game-surface-quad-20261223.md) for the three wrapper contracts. All pass a byte angle through the existing s32 parameter and zero for indirect. Subtracting 64 unsigned preserves the low byte. The packed path builds and normalizes a pair of axes. The alternate path projects each corner onto the two slopes. Success updates only the three position halfwords per vertex at record + 0x40. Failure leaves the record untouched.

## Compiler and build

IDO emits 269 words with six JAL relocations and a 272-byte frame. After binding, 100 words match at identical offsets. The 91 checked rows insert six words and omit four to reach the original 271. They cover the low angle byte, private vertex pointer spill at SP+0x70, basis register allocation and schedule, corner and slope arithmetic, branch displacements, and the likely loop branch with the next index shift in its delay slot. No helper relocation changes. This is a guarded match. A future compiler-only pass should recover the early Z square and magnitude and the branch-likely loop.

Placing the definition last preserves the register allocation of func_1513FAB4. The owner now uses the plain C rule. The existing no-constant-in-register pass for func_1513D6FC moved to that rule. Both passes ran. The full owner still produces pointer and intrinsic warnings before the new definition.

## Checks

Run these from the repository root with the US binaries, IDO, tools, Unicorn and Capstone available.

- python3 -B scripts/verify-1513e2ac-quad.py compared unpatched C with retail across 1,536 direct cases and 72 wrapper cases. It executes the actual guest math helpers. Slope success uses synthetic indirect input.
- python3 -B scripts/verify-1513e2ac-schedule.py compared helper arguments, branch decisions, ordered halfword stores and return state across 259 modeled paths. It visited 270 of 271 retail and 268 of 269 compiler words. In each body the skipped word duplicates the zero assignment in a likely branch delay slot. The model assumes ordinary disjoint memory, ABI-conforming helpers, finite geometry and masked floating exceptions. It permits exchanging squared terms in a sum without reassociation. Four separate probes rejected angle, basis sign, bias and store offset changes.
- A private native 32-bit replay with recorded basis and slope outputs matched 1,536 records per profile at -O0 and -O2. Three mutations failed at each setting. No gameplay or rendering acceptance is claimed.

Targeted Make preserved all 1,475 objects, ELF, map, binary and 189,088 protected data bytes. Only the builder language changed in progress. The recount found 5,890 of 5,890 exact, including 5,217 Game. There are 95,723 guard rows and 4,104 converted functions without rows. The 541-slot inventory leaves 161 assembly entries (120,440 bytes), including 26 frames for further review. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The follow-up dry run was current. The sibling port was left untouched.
