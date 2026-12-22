# Surface crossing trace - 2026-12-22

[func_151C1D5C](../../conker/src/game/generated_1ED0F0.c) matches all 151 linked words at ROM 0x1EF20C. IDO emits 147 matching words before scheduling guards.

## Trace behavior

func_151C196C calls this helper at 0x151C1A44 and 0x151C1C34. The trace receives 14 arguments and passes the signed byte in argument 8 to func_15081690 as a full word. When a surface exists and its flag byte masked with 0x60 equals 0x40, the next trace starts 0.1 units beyond the hit along the trace direction.

The crossing output retains the last accepted point and cumulative distance before that step. The height result includes the triangle, metadata, flags 7, state 3 and surface pointer. The final trace copies the current value at the start pointer and reports total distance including each step. Without a crossing, only the crossing distance is cleared among those auxiliary outputs.

## Trace selection

func_151C196C at ROM 0x1EEE1C matches all 252 words directly from C. Its caller at 0x151C0A1C checks for normalization failure. The first pass uses the optional alternate origin and direction when both exist. If needed, the second pass starts at the requested origin and can aim at the first hit. A miss projects the direction by 5,000 units and clears collision fields. The coordinate comparisons, local distance limit and optional direction selection recover the original register allocation.

Both calls pass the addresses of the trace's own start and direction fields. A separate MIPS run tested those aliases, including the case where the collision routine rewrites them between calls.

## Compiler and guard follow-up

The existing per-object RETAIL_RODATA_SYMBOL setting maps the sole 0.1f literal to D_800AA9C4. The private compact object contained the retail single-precision value and zero padding. Both high and low relocations resolve to the original symbol.

The compiler and retail schedules differ in two places. At +0x100 and +0x104 the independent surface pointer copy and mask comparison constant exchange order. Retail clears the repeat flag in the branch delay slot at +0x110. IDO clears it at +0x1F0 on the rejected path. On acceptance, the assignment of 1 supersedes the earlier clear. All four expected-word checks rejected deliberately mismatched inputs. Keep these four guards on the removal list. Loop variants and different integer widths did not reproduce the original schedule.

## Validation

The MIPS harness ran 2,048 cases each including the alias run on retail and on the unguarded candidate with retail relocations. It exercised every flag byte, null and non-null terminal surfaces, and one or three accepted crossings. It checked forwarded arguments, subsequent origins, total distance, retained coordinates and untouched result padding. Native 32-bit SSE tests ran 2,048 calls at -O0 and -O2 and rejected ten mutations. The freestanding entrypoint realigns the stack and uses single-precision arithmetic to avoid x87 extended intermediates. The controlled collision callback tests the helper independently of gameplay.

The caller passed 128 connected MIPS cases and 256 native calls, including normalization failure, changes on each axis and all combinations of optional pointers. Ten further mutations were rejected. All 19 shared padding tests passed.

The rebuild preserved all 1,475 inventoried objects under src and asm. The production build preserved the full object, ELF, map and 189,088 protected bytes. Only func_151C1D5C and func_151C196C changed language in the combined and Game reports. Both Make targets were current on the next dry run.

- Final object SHA-256 `8ab42498c2f33559ac26a1881bb0c954d492ecec821327c9c52e7063f1ed806d`
- Final ELF SHA-256 `35e1e594002c62fc85efbec06c60e779cf85f41a0d42d72d5c655b28586ed4ab`
- The [US verifier](../../scripts/verify-us-rom.py) confirmed the extracted image and every byte of the 67,108,864-byte cartridge, SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,528 converted functions match with no address drift. Two assembly entries remain in this file. Inspect func_151C1180 next, then func_151C0698. The extracted image contains the func_151C1180 pointer at offset 0x22E398, slot 10 of D_800898B0. In [generated_15F680.c](../../conker/src/game/generated_15F680.c), func_151321D0 indexes that table by actor byte 0x71 and treats a zero return as expiration. Start with the s32 (u8 *) callback signature.
