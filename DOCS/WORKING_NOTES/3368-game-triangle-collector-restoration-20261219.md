# Note 3368 - Triangle collectors

The visibility collector `func_1518652C` calls `func_150A5B90` to scan a visibility bitset. The entity collector `func_151873E4` calls `func_150A5E44` with a halfword list. D_800DF0E4 holds its count. Each entity supplies a triangle range and a base to add to the three vertex offsets.

Both routines reject disjoint bounds, then call `func_150A613C` three times using T4 for the vertex and F16 through F31 for projection and transform state. The shared clip mask and winding test determine whether to write three 20-byte records. After storing a triangle, the branch delay slot advances the cursor only when the next address is strictly below the limit. An exact fill writes the last triangle but returns the preceding cursor. Both callers divide the cursor difference by 20.

## Verification

The two fragments occupy 173 and 190 words at ROM 0xD3040 through 0xD35EB. All 1,452 bytes match. The three interior labels keep their original addresses. The remaining object text and relocations are unchanged. No guards were added.

The guest test ran 256 fixtures per caller using the original call sites, real transform helper and an identity matrix. Cases included empty bitsets, sparse masks across words, entity ranges, bounds rejection, shared clip rejection, reversed winding and output limits. Independent checks covered output bytes, canaries, stack, saved general registers and returned cursor. Replaying the same 512 fixtures through the caller tails verified the returned counts. This does not exercise upstream scene selection or gameplay.

The isolated and production builds reproduced the predicted ELF SHA-256 `70771d7d24db5773294acd7afc0aed15e2884bf4eb0151808469fbc27aeb4feb`. All 5,924 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

These handwritten restorations earn no C credit. Total C matches are 5,324 / 5,515 (96.54%). Game has 4,651 / 4,842 (96.06%).
