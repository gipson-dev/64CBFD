# 3306 — Burst timer and decay

The owner `conker/src/game_18D770.c` now implements `s32 func_151630F4(struct225 *record)`. The creator `func_15162FAC` populates a struct241 payload. The dispatcher `func_151603FC` checks the callback result. Slot 13 of D_8008B0F0 at 0x8008B124 holds 0x151630F4.

The callback returns one. It leaves mode 1 unchanged. Otherwise it writes the output byte before applying one decay step per tick. Both timers trigger strictly below zero. Retail computes two stack values before calling `func_1000E770` with two null pointers. The C locals preserve these stores. Their purpose is unknown.

The raw compiler emits 198 words with a 48-byte frame. A register mapping and instruction permutation account for all original compiler words. The padder applies 47 guards including five relocation-bearing positions and inserts two no-ops, one after the byte store and one in the delay slot of the random helper call. All 12 relocations agree with the original assembly in five link layouts.

The raw and padded guest runs matched retail on 2,304 simulated cases with modeled helpers. They reached 195 of 200 words. A separate zero-divisor case reached the break instruction in all three versions. Indices 13, 40, 94 and 164 were unvisited. Native GCC at -O0, -O2 and -O3 reproduced 1,728 representable cases each, including intermediate payload snapshots and helper order. Invalid divisors and out-of-range conversions were tested only in the guest. The native harness uses native pointer storage and a typed payload. Gameplay remains unverified.

The other 77 owner functions, 5,947 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged. The independent prediction, private Make and production ELF share SHA-256 `44135fc24f45290cc57e35f50ac7df2fc88962cc35be9f53d401b5f1443cd5a1`. No symbol table entries moved.
