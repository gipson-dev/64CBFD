# Selector 12 view-facing strip renderer - 2026-12-20

The callback at 0x1519B4B8 now draws a camera-facing strip through the active ring points in generated_1C2C60.c. It checks visibility before allocation and splits a vertex pair when the floating texture coordinate wraps. The shared 40-byte record now names width, opacity and texture U. See [3496](3496-game-view-strip-study-20261220.md) and [3497](3497-game-view-strip-path-comparison-20261220.md) for the initial reconstruction and comparison model.

## Compiler and layout

Giving the scaled X offset a separate lifetime closed the four-word gap. IDO emits the complete 601-word body with a 312-byte frame. All eight helper calls align. After binding, 223 words match directly. The remaining 378 use expected-word guards for instruction scheduling, register allocation and stack layout. The visibility setup moves five relocation sites. No guard adds or removes instructions. The other 68 functions in the raw owner retain their bytes and relative relocations.

## Verification

The selector 12 regression in tools checks the production slot, dispatcher, table entry and raw IDO output. Symbolic comparisons passed 125 setup paths and 16 arbitrary loop paths and rejected 16 mutations. The model assumes separate input and output buffers and opaque helpers. It excludes timing, exceptions and unused stack padding.

Unicorn passed 288 paired dispatcher cases. A separate interpreter compared 256 cases and visited 599 positions in each stream. Positions 24 and 191 duplicate branch-delay loads. Native 32-bit GCC passed the 256 fixtures at -O0, -O2 and -O3 and rejected five mutations. These tests use simulated services. Live gameplay and hardware remain untested.

The selector 2 regression now replays the original adoption order. Removing selector 2 in isolation changes how IDO schedules the later selector 12 body. Each of the two transitions checks all 68 neighbors. The three strip owner tests passed under WSL and their dispatcher tests passed with Windows Unicorn.

The predicted image, Make mirror and production ELF agree at SHA-256 `bdaa2e8251f72116ffaab5599d309e47613fd8f19b6c274ee2f12a158ec1153d`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were preserved. The production recount gives 5,420 / 5,512 overall and 4,747 / 4,839 in Game. The host port was unchanged.
