# Note 3462 - Moving object callback

## Caller and behavior

The retail pointer at ROM 0x22D7E0 is the first field of entry 12 in the 12-byte records at 0x80088C90. The loaders at 0x15003C9C and 0x1509EBCC install it at record+0x38. The dispatcher func_15113E54 invokes that field as void(u8 *) at 0x15113EE8 and 0x15113FC0. The subtype factory remains an indirect call as described in [Note 1734](1734-owner-subtype-factory-callback-match-20261026.md).

The callback updates orientation, then checks the game mode. It compares a player against the squared trigger radius and a point 729 units below the object. The normal path selects mode 2 even when activation already occurred. It counts down from 50 ticks, lowers the object up to 300 units and publishes the pre-step coordinates. Packed flags also control the alternate binding and the return to the original height.

## Verification

The 128-byte frame and 417-word slot match. IDO emits 332 retail words directly. The 85 guarded changes adjust floating register allocation, independent scheduling and one commutative addition during the return. A dependency comparison covered all changed words in 12 instruction sequences, checking calculations, stores, comparisons and integer register outputs. The address guards preserve relocations for D_800A31E4 and D_800A31E8. No branch targets change.

The unguarded candidate passed 16,384 Unicorn comparisons with controlled helpers, including the mode transition discovered at the branch delay slot. A 32-bit native model checked 4,096 cases each at -O0 and -O2. The linked regression in tools cd05aff2 covers range equality, prior activation, position reporting and countdown expiry. All 76 selected tests passed. Gameplay was not exercised.

Predicted, isolated Make and production ELF SHA-256 agree at `50e69bca687a104be9babbba0552688e7670228ec31a761d6236f461ca568034`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. No symbol-table reorder was needed.
