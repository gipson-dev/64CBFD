# 3142. Linked emission service

On 2026-12-16, `func_150F4570` in `generated_121A20.c` replaced a zero-return stub. Its 216 words at ROM `0x121A20..0x121D80` now match. Total is **5,106 / 5,527 (92.38%)** and Game is **4,433 / 4,854 (91.33%)**. Address drift is zero. Another 145 matches reach 5,251.

## Call contract and behavior

The retail callers in `func_150FAAEC` and `func_150F4DEC` pass ten arguments at `0x150FAC80` and `0x150F512C`. Both discard the result. The recovered service returns void. Updating the declaration in `generated_126F60.c` left that complete object byte-identical. The second caller remains a placeholder.

The service subtracts the attachment points and returns early if normalization fails. Nine floating draws and one integer draw set up the phase, signed angular rate, radius, direction, rotation and acceleration. On a successful allocation, it copies 40 bytes of motion state to offset `0x170`. The three bytes after the flags travel with the copy. Seven unwritten descriptor bytes retain their incoming values. The allocation service `func_1513264C` remains different and was simulated in the focused tests.

## Verification

- IDO emitted 216 words with a 256-byte frame and 31 relocations. It matched 214 words directly. Two checked rules exchange an independent cosine store and angle reload around `sinf` at offsets `0x15C` and `0x164`. The four obsolete incoming argument omissions are gone. No words were inserted or omitted. All five neighbors and their relocations stayed fixed.
- Five placements matched the original assembly after independent linking. The private and production builds recompiled both sources. All 1,454 other objects remained identical. The predicted and built images agreed with zero exclusions. Of 837 changed bytes, 680 were in this function and 157 in ELF metadata. All 189,088 protected data bytes matched. The guard file retained its timestamp to limit Make to the two audited sources.
- Both raw and scheduled instructions passed 32 direct cases and the linked caller case. The tests cover flag combinations, negative rates, zero-length inputs, allocation failure, copy boundaries and retained bytes. Six instruction mutations and eight image mutations were detected. Native 32-bit C passed at `-O0` and `-O2`. The isolated and installed suites each passed 308 tests. Both tools checks passed with 11,408 existing files rechecked.
- The sampled PC-port scene output contains an empty function. Its active build provenance is unconfirmed. No host build, saves, Release files or gameplay behavior were changed or tested.

Production ELF SHA-256 is `32d92237a7b960530e2c2d9bae34dbe93a0d9f43274b876cfe187e5f16beb9b7`. The private evidence archive SHA-256 is `8a86b3bc106a92cc656875e9d7e4c0c4713269a2c65a201344c063fe8da9ccb2`.

## Follow-up

Inspect the adjacent 177-word `func_150F4A38` and check state offsets against the other motion callbacks. This checkpoint gives no credit for it.
