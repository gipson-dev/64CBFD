# Triangle bounds across display lists - 2026-12-23

## Decision

Keep func_15001460 in assembly pending a solution for incoming scratch state. The 1,296-byte frame routine is compiler-shaped. This is a review hold, not a handwritten classification. No conversion or matching credit changes. The inventory still contains 155 assembly slots (114,700 bytes), with 18 other Game frames to investigate.

## Source of the dependency

func_15003668 calls the same routine at 0x150036C4, 0x150036EC and 0x150037C0. The first two passes read D_800B0E00[0] and [3]. The last pass visits eligible object records. It sets D_800D2C68 to one and clears D_800D2C2C, so a segment-one vertex reference can resolve to a small offset.

The vertex load command fills pointer slots at sp+0x94. Commands 5, 6 and 0x1x emit one, two or four triangles. At 0x15001734 the unsigned address in slot zero controls bounds generation. For values below 0x100001 the branch at 0x15001744 skips directly to 0x1500183C. The vertex references are still copied. The six halfwords at sp+0x70 and sp+0x68 still feed the XZ and Y outputs. This decision precedes the D_800DBE63 override.

## Reproduction

Run scripts/verify-15001460-bounds.py under Python with Unicorn. The harness executes the retail caller, count and partition helpers, context switches and all three builder calls. Only allocate_memory is substituted with a fixed arena. Each synthetic list loads all three referenced vertices first. No values are injected into the callee after the caller begins.

The 54 cases per image combine three triangle encodings, two incoming stack patterns, three resolved addresses and three prior-list choices. Both the retail and linked images produce the following results.

| Prior pass | Slot zero | Observed bounds |
| --- | --- | --- |
| Neither | 0x1000 or 0x100000 | Six caller-entry scratch values, varying with the seed |
| First or second | 0x1000 or 0x100000 | Earlier extrema, X -10..9, Y -8..11, Z -30..33 |
| Any | 0x100010 | Fresh extrema, X -9..10, Y -11..8, Z -33..30 |

Changing the comparison constant to 0x100000 fails the equality case. The inventory check pins all three calls and the segment reset. The synthetic inputs establish a reachable machine-code path. They do not show its frequency or use in shipped levels.

A zero initializer loses the observed cross-call values. An uninitialized C array also cannot guarantee the original stack reuse. Before converting, establish an asset or caller invariant excluding the affected reads, or preserve the incoming state explicitly and validate both cold and prior-list paths. The N64 build and sibling host sources are unchanged.
