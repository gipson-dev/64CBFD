# Debugger page scan and framebuffer comparison

[Note 4313](4313-debugger-loop-relocations-20261226.md) left 164 instruction differences after symbol resolution in `func_16000B14` (`runDebuggerLoop`). The new source matches 242 of 286 words directly and reduces the guard count to 44. Both Debugger routines remain guarded. No additional function is credited.

The page scan now uses one 32-entry loop. IDO generates the four-way unroll. First align the PC to a 4 KiB page. Save bit 12 to select the even or odd entry and clear that bit with XOR to compare the 8 KiB pair address. A scoped framebuffer local captures the active buffer for comparison. Keeping the function address on the left of the equality recovers the register schedule through the input loop and return.

The remaining differences are concentrated at 0x090 through 0x124 and 0x224 through 0x2AC. The verifier enforces guard-free ranges between and after them. All 59 compiler relocation sites and 61 fitted sites remain accounted for. The other 22 raw functions retained their bytes and relative relocations.

Run `python3 -B scripts/verify-debugger-loop.py`. All 576 guest comparisons passed with modeled helpers. Native SDK32 passed 512 cases per profile at -O0, -O2 and -O3 across all 32 slots, both pages, validity states, exception causes and framebuffer outcomes. Four controls per profile rejected wrong page selection, alignment, framebuffer and PC advancement. No live hardware run was performed.

Focused Make preserved all 1,475 production objects, ELF, map, binary and progress CSV. Existing pointer warnings remain. All 5,919 linked C slots match without drift. The 132 assembly slots remain unchanged. The complete US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,509 guard rows cover 1,218 functions. Debugger now has 49 rows across this loop and the five remaining on `func_16000F8C`.
