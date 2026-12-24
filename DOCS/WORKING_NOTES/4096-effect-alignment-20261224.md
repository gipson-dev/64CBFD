# Preserve the final effect preset alignment - 2026-12-24

[Note 3809](3809-game-effect-and-ray-guard-reduction-20261222.md) left one inserted alignment word at the end of func_151DC484. The original 134 executable words and 12 relocations already matched. The compact IDO object has a 14,464-byte text section. Its final function starts at offset 13,916 and ends at 14,452. The first four of the twelve following zero bytes complete the 540-byte retail slot ending at 0x151DC6A0.

Tools commit 81943dd7 adds an opt-in final alignment rule. The game_2062D0 recipe uses it to retain the actual compiler bytes. The rule accepts only an unpatched primary function at the end of the object with sufficient zero padding up to the next 16-byte boundary and no relocations in that padding. It emits no new instruction. The existing C body is unchanged.

Five padder tests passed, including enabled and disabled symbol sizes and rejection of invalid extents, nonzero padding and trailing relocations. Both private and production builds reproduced the original object. All 1,475 object hashes, ELF, map, extracted image, progress files and 189,088 protected bytes were unchanged. All 5,916 C slots matched. The 63 direct streams and full US ROM passed. SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Guard-free C is 4,285 of 5,916 (72.43%). The ledger contains 96,933 rows across 1,631 functions. This change removes an alignment insertion only.

## Init trials

A private sweep of six bitmap loops, four tail expressions and four IDO profiles did not recover the three-word store, branch and delay increment in func_10005BE0. Separate magnitude and scale temporaries in func_10010E78 also failed to recover the retail multiply order. Both production implementations remain unchanged. The Init and Debugger verifier passed the ordered device stores, 160 bitmap comparisons and 130 TLB snapshot comparisons.
