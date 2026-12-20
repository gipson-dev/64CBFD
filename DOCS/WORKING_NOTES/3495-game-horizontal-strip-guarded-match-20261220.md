# Selector 3 horizontal attachment strip - 2026-12-20

The dispatcher at 0x15147C4C selects `func_1519D9F4` through 0x8008A2B0 (ROM 0x22ED70). The recovered callback uses the 36-byte particles maintained by `func_1519D240` and `func_1519D454` in generated_1CA420.c. The preset bytes copied to payload offsets 0x5C through 0x5F are now named for their forward and backward fade counts and steps.

## Behavior

A signed count below two or a failed vertex allocation returns the incoming display list unchanged. Flag 2 writes opacity from the oldest sample forward. Flag 4 scales existing opacity from the newest sample backward, including any overlap. Both passes enter once even when the count is zero. The backward pass stops on returning to the head or exhausting its count.

Owner bit 1 selects the actor position for the first pair, using the newest sample's phase, opacity and width. Otherwise the first pair starts at the newest saved position. Width comes from the particle scale and the view-indexed X and Z factors. Y stays unchanged. On a phase wrap the renderer preserves an unshifted copy before subtracting 0x4000 from the emitted pair's U coordinates.

## Verification

The raw IDO build emits 512 words with a 200-byte frame and all seven calls in their retail slots. 296 words match directly. The other 216 use expected-word guards for register allocation, scheduling, and the seam-copy spills. There are no insertions, omissions or relocation moves. All 19 relocation sites and all 22 neighboring functions were checked. The guarded result matches all 2,048 retail bytes.

Tools `5954bf10` includes the [selector 3 regression](../../tools/tests/test_game_horizontal_strip_1519d9f4_study.py) and [shared instruction checker](../../tools/tests/strip_mips.py). Both tools import roots passed. Symbolic comparisons covered 6 entry paths, 14 forward-fade paths, 6 backward-fade paths, 6 setup paths and 16 drawing paths. Eleven mutations were rejected. The model assumes disjoint buffers and opaque helper calls and excludes timing and exceptions.

The original dispatcher passed 288 Unicorn comparisons with simulated helpers. Independently computed opacity, vertices, texture seams and untouched buffer tails agreed. A separate interpreter passed 256 cases and visited 511 positions in each stream. Word 182 is bypassed by the likely branch and the live endpoint jump. Native 32-bit GCC passed 256 fixtures at -O0, -O2 and -O3 and rejected seven mutations. The selector 2 regression was rerun after sharing the instruction checker. The focused callback-table test passed 1,344 cases using a fresh dispatcher compile, independently of its missing historical class fixture. No live gameplay or hardware validation was performed.

The isolated link, Make mirror and production ELF agreed at SHA-256 `f7423b06c3ab9fc18b0f30baec82c8bb9b1e1810a6a09d7907b9c76644f5371c`. All 5,925 other named functions, 1,454 other objects and 189,088 protected data bytes were unchanged. No host-port files changed.
