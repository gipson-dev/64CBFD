# 3277 - Joint sphere query

## Behavior

`func_15081574` calls `func_15080D20` at ROM offset 0xAEAD8. The query scales the forward offset and radius, rotates the offset by pitch and yaw, then rejects targets outside their descriptor bounds. It transforms each ten-byte sphere record through its joint matrix. The first contact returns the joint index plus one. A nonzero target byte at 0x125 suppresses the effect while preserving that return value.

## Compiler differences

The IDO object has the retail 208-byte frame and 219 words. Of these, 114 match directly. The 105 guards cover register allocation, instruction order and a spill of the center Y coordinate at sp+0x64. Retail retains Y, reloads Z from sp+0xA8 and has a scheduling nop. Six guard rows involve relocations. All 18 relocation sites matched at five link layouts. Three neighboring functions stayed unchanged.

## Verification

The ROM, unpatched object, padded object and linked image agreed on 128 cases. The tests model both trigonometric functions, the joint transform and the effect call. They cover 212 instructions. The seven unreachable fallback instructions require a negative result from an unsigned halfword load. The fixture checks that count data cannot overwrite either rotation constant. Native 32-bit GCC passed at -O0, -O2 and -O3 and detected six mutations.

Private and production Make matched the independent ELF prediction. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `450448665177d9c51f51be2689244dfc530fe043d4e9fe623e374395c26495e0`.
