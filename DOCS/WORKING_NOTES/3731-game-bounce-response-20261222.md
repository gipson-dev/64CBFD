# Bounce response - 2026-12-22

func_15133B98 places the actor at the contact height plus its radius. It multiplies velocity and spin by bounceScale at offset 0x14 and reverses the vertical component. If the resulting vertical speed is strictly below 4, it clears flag bits 0x69, velocity, spin and gravity. Exactly 4 keeps the motion active. Naming bounceScale uses four bytes of the former padding without moving subsequent fields.

IDO's fabsf intrinsic emits the absolute-value instruction. All 48 words match with no relocations or guards. The MIPS harness exercised the three call sites at 0x150C0988, 0x15133C84 and 0x15133D4C, including their delay slots. It verified the full 0x14C-byte record and return value in 5,184 cases. Of these, 2,916 stopped motion. Native 32-bit tests passed 65,536 inputs at each of -O0 and -O2 and rejected eight mutations at both settings.

The existing IDO warnings at lines 211 and 215 come from passing integer fields to func_100043B4 in an earlier cleanup routine. The first 445 lines match the prior source. The neighboring func_15133D20 callback passed its 4,096 guest cases again.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,676 converted functions matched with zero address drift. Of these, 3,970 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
