# 3272 - Impact effects

## Behavior

`func_15194E54` calls `func_150B06B0` at 0x15194E90 for actor types 0x3E and 0xA6. The routine saves the position before querying direction and surface height. Type 0xA6 emits a hit 50 units above the saved point and launches a burst from the original position. The other path uses a narrower pitch range and reuses its surface and trail settings for selectors 0 and 1.

The trail call follows the existing generated_EB340.c convention. IDO passes the surface pointer in a2 and the channel byte in a3. The native 32-bit test uses the provider's word arguments and checks the surface address and channel.

## Verification

The existing IDO profile emits 236 words with a 320-byte frame. At ROM [0xDDB60, 0xDDF10), 202 words match directly. Moving five independent instructions changes 34 positions. All 34 guards are checked against that permutation, including 14 rows involving relocations. All 47 relocation sites agreed across five link layouts. All five neighboring functions retained their original output.

The 128 guest cases exercised all 236 words in retail, raw, padded and linked code. Native 32-bit GCC passed 128 cases each at -O0, -O2 and -O3. All six negative controls failed as expected. The tests check helper calls and initialized fields. No gameplay or visual verification was performed. The sibling recomp_scene declares this function separately and received no changes.

Private and production Make builds agreed with the independent ELF prediction, including 19 reordered symbol entries. The remaining 5,947 named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `fde148c38933659cc2da0962ef5a3638bcc14db7f1e28dbd610d9bd1179ae5c7`.
