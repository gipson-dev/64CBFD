# Nine-sprite marker - 2026-12-22

func_151CC840 submits nine sprites after [the paired arms](3739-game-paired-marker-arms-20261222.md). Both callers use the same color, alternate flag and selector as for the arms. The calls are at 0x151C9D40 in func_151C9BA0 and 0x151C9E5C in func_151C9DE8.

| Resource | Positions in submission order | Side | Orientation bits |
| --- | --- | ---: | --- |
| 100 | (0, 0) | 12 | 0 |
| 157 | (55, 0), (-55, 0) | 7 | 0, 2 |
| 156 | (0, 55), (0, -55) | 7 | 4, 0 |
| 158 | (44, 44), (-44, 44), (-44, -44), (44, -44) | 6 | 6, 4, 0, 2 |

Each successful allocation receives 88 bytes of additional state at offset 0x70. The descriptor is reused across submissions. Explicit zero orientations preserve compiler scheduling. The player bit assumes a valid slot. All 311 words and 18 relocations match with no guards.

The MIPS harness exercised all 512 allocation masks for direct entry and each linked caller, totaling 1,536 cases. It ran the linked sprite creator with controlled allocation, memcpy and unrelated effects. It checked argument order, all nine output regions including untouched bytes and the unchanged owner. Native 32-bit tests passed 65,536 cases per optimization level and rejected eight mutations at both -O0 and -O2.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,684 converted functions matched with zero address drift. Of these, 3,978 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
