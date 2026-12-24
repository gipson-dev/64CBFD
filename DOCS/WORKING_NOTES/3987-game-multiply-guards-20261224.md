# Two Game multiply guards removed - 2026-12-24

Reversed the operands of one single-precision multiply in each function without regrouping the arithmetic. The production IDO flags are unchanged.

| Function | Expression | Offset | Previous raw word | New raw and retail word |
| --- | --- | --- | --- | --- |
| func_15131DEC | Record multiplier times square root of timer | +0x24 | 46002302 | 46040302 |
| func_15179CB0 | 160.0f times viewer distance | +0x60 | 46080282 | 46004282 |

Both compiler bodies have 62 words. The second slot also includes two alignment words. Comparing the complete compact objects' text, function metadata and relocations found exactly the listed single instruction change per owner. Both final objects matched the previous production files after deleting those CSV rows. The remaining 97,916 rows cover 1,802 converted functions. 4,113 converted functions have no word guards. No new conversion credit.

Private native comparisons at -O0 and -O2 covered 512 synthetic inputs per routine and checked record bytes and the timer return. Both builds rejected a changed distance coefficient and replacing the timer multiply with addition. The comparison is limited to the tested finite inputs.

Production Make compiled both owners and left all 1,475 object hashes, ELF, map, extracted image and progress files identical. The 189,088 protected Game data bytes and all 541 inventory slots passed. Linked recount remains 5,915 of 5,915. The complete 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The follow-up dry run was current. No host-port or runtime changes.
