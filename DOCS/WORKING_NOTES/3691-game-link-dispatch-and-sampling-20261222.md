# Link removal, dispatch and sampling - 2026-12-22

## Three compiler matches

The previous trials shared a scheduling problem. Declaring the temporary inside the branch where it is used changes IDO's instruction scheduling at the join. This recovered all three routines without changes to compiler flags, word guards or padding rules.

| Function | Words | Relocations | Scope change |
| --- | ---: | ---: | --- |
| func_150FDB0C | 37 | 0 | Keep the first endpoint local to the swap and the removed pointer local to command zero. |
| func_151CAACC | 43 | 4 | Decode the owner pointer inside command 0x21. |
| func_151CC1D4 | 47 | 4 | Compute the percentage fraction only on the interpolation path. |

## Caller and data checks

- In generated_129EE0.c, func_1513DF9C routes category 11 with flag bit 22 through D_80089F64[9] at 0x80089F88 to func_150FDB0C. Command 0x2D swaps the endpoint and index at actor offset 0x110. Command zero clears only the target when either the pointer or the index matches. The two payloads use byte 4 differently.
- In generated_1F4650.c, func_15155564 routes selector 7 through D_8008AD04[7] at 0x8008AD20 to func_151CAACC. Commands 0x21 and zero may call func_1516972C before the selector at 0x7D is read. A release hook changed that selector to check the order. Slots 1 and 2 both ran the real reset callback from Note 3688. Slot 0 is null and slot 3 was intercepted.
- func_151CC1D4 has four direct callers, func_151CB970, func_151CBBE0, func_151CBC60 and func_151CD224. Flag 4 selects a signed byte index into 0x44-byte percentage records. Otherwise the sample is the mean of struct108 fields unk19C and unk1A0. The lower bound takes priority over the upper bound.

## Verification

The link and dispatcher each passed 12,288 guest calls. The sampler passed 4,096 direct guest cases with all signed byte indices, both modes and four bound pairs, including reversed bounds. Native 32-bit tests at two optimization levels passed 393,216 calls and rejected 32 mutated builds. The guest tests used controlled resource release and do not establish gameplay behavior.

Both padded objects matched production. Make preserved all 1,475 object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,628/5,628 exact with no drift. Of these functions, 3,922 have no CSV guard entry. The complete 67,108,864-byte US image matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
