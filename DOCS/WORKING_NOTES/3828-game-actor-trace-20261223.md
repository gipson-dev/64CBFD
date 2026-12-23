# Projectile trace and fallback direction - 2026-12-23

func_151C4B0C is the final assembly conversion in generated_1EF500.c. Both func_150F7470 at 0x150F7608 and func_151C229C at 0x151C24FC supply 18 arguments and branch on the result. The US image contains no aligned literal pointer to the function. The 1,908-byte slot contains 476 instruction words and one alignment word.

ProjectilePath describes the 100-byte result. Inside the 176-byte constructor payload it starts at 0x28, placing the direction at 0x60. A prepared result is copied and rebased if its origin changed. Refresh can replace a type 2 or 3 hit. A fresh trace can instead follow the endpoint normal, normalize the return direction and add the second distance. The timing calculation precedes the final origin adjustment. On a miss the caller's mask is cleared and the fallback lifetime is stored.

## Matching and verification

- IDO emitted 475 words, a 312-byte frame and 12 relocations. Thirty expected-word guards account for the flag and argument loads, the origin store, fallback direction reloads, delay slots and corresponding branch offsets. Six insertions and five omissions leave 476 instructions. The manifest now has 93,710 rows.
- Retail, raw and padded MIPS each passed 3,200 cases through the two real call instructions with controlled inputs. The harness ran retail normalization and simulated the two collision queries and impact audio. It checked call arguments, linked record indices, flag changes, timing, return values, sentinels and the complete result. A fresh cast without either an axis or an endpoint and normal pair would dereference a missing axis and was excluded.
- At both -O0 and -O2 the 32-bit native trace harness passed 120 cases and rejected mutations to the refresh filter, distance addition, miss mask and linked stride. Constructor and flyby regression tests passed with the new trace member. No direct audio or gameplay acceptance is implied.
- Production Make rebuilt the owner. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,777 converted functions matched with no address drift.
- All 541 original slots verified. The 274 remaining assembly entries span 226,916 bytes with 136 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
