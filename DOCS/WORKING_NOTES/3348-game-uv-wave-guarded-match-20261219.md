# Note 3348 - Vertex UV wave callback

The callback table at `0x80088D80` references `func_1511D394`. The Game scan found no direct JAL. The callback selects a linked record with the low byte of the word at +0x3C. Its next byte indexes a 20-byte preset. The existing declaration of `func_151149AC` accepts a word in this file while the definition takes a byte. The explicit mask keeps the passed value within the byte range.

On first use the callback caches the original S coordinates. Later calls limit the rate of change toward the horizontal target. The active buffer receives the cached S coordinates minus the new offset and the other buffer's T coordinates plus a vertical shift. The timer at preset offset 17 advances even for a zero vertex count after successful lookup. Retail assumes allocation succeeds and a readable first vertex exists.

## Match

The preset declaration at `D_80089444` now describes two wave records. The preceding animation lookup uses this address as its end marker via an explicit cast. Its object code is unchanged.

The 120-byte frame contains a phase spill. Of 266 words, 219 match directly. The 47 guards rotate temporary registers, move that spill from SP+32 to SP+36 and reorder independent instructions around the cache assignment and active-buffer lookup. Two guarded address instructions keep their bindings. All 11 relocations passed seven link placements. Stale word and relocation checks failed at +0x34. No instructions were inserted or omitted.

## Verification

Both unguarded and reordered MIPS code matched retail across 2,048 cases with the original trigonometric helpers and controlled lookup and allocation. The cases included 512 early returns, 256 allocations and 1,280 cache hits across both presets and buffers. Native 32-bit GCC at O0 and O2 replayed captured helper results. Four mutations were detected. Live rendering remains untested.

The isolated Make build, production build and independent prediction agree on ELF SHA-256 `510704f4e1f62410f0f34a5fb9ee5e15300770e888870b16653dddd7ad28fcb8`. Only the function slot and symbol size changed. All 5,947 other functions and 189,088 protected bytes stayed fixed.

Total 5,310 / 5,526 (96.09%). Game 4,637 / 4,853 (95.55%).
