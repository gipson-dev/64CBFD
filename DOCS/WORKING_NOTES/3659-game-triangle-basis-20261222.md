# Triangle basis construction - 2026-12-22

## Triangle inputs and output order

func_15144E80 converts nine signed halfwords into three floating-point vertices. It rejects any repeated vertex before writing outputs. Distinct collinear points still succeed, even when their cross product is zero. This matters for callers that subsequently normalize the basis.

Both edges start at the second vertex. The helper crosses the first edge with the other edge to obtain the normal, then crosses the first edge with that normal to form the first output. The second output receives the original first edge. A null normal pointer selects a local temporary. The helper does no normalization.

The extracted image contains 14 direct calls across nine C functions and five assembly functions. These include the newly recovered surface emitter and func_15101F50, which passes a null normal. Existing callers use either three-float pointers or struct17 pointers. The definition uses struct17 to match the cross-product helper.

## Verification against b2729e02

All 141 words (564 bytes) match with two direct call relocations and no guards. The padded game_16EE20 object matches its predecessor. The MIPS harness compared output bytes, signed zero and surrounding sentinels in 2,048 cases with a supplied or omitted normal. Inputs included each repeated pair, distinct collinear points and random signed coordinates. A 32-bit native sweep covered all 65,536 signed halfword values along one axis in both output modes at two optimization levels. All 262,144 calls passed and eight deliberate mutations failed. The linked emitter and list-removal regression suites also passed.

Actual Make left all 1,475 object hashes, map, guard CSV and ELF unchanged. The ELF SHA-256 is 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. All 189,088 protected bytes match. Only the triangle routine's language classification changed in the aggregate and Game CSVs. The linked recount gives 5,577/5,577 exact with no drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
