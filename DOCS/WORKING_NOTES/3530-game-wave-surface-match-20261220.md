# Wave surface callback

The first pointer in preset 19 of `D_80088C90` at ROM offset 0x22D834 selects `func_1511CB44`. Both 0x15113EE8 and 0x15113FC0 pass the record in a0 through the callback at +0x38. The routine returns void. IDO produces the 168-byte frame and 532 words from `conker/src/game/generated_142560.c`.

## Surface behavior

Categories other than 4 and 19 return immediately. The first update allocates 28 bytes of state and one phase byte per vertex. The phase uses distance from the reference Z returned by `func_1511CB2C`. Both categories displace Y with a cosine. Only the first update initializes X and Z from the mesh origin.

Category 4 modulates speed with a delayed sample. Below Z 12000 it compresses depth toward the boundary and reuses the rescaled sample for shading. Variant 242 shades RGB. Other variants pulse alpha with a half-cycle offset except for variant 241.

Category 19 creates a handle once. Variant 254 saves texture coordinates relative to 8192, rotates the 32 by 32 texture from those originals, then adds 0.453 degrees with wraparound.

## Matching and verification

Four relocation entries bind the compact constants at +0x20 and +0x24 to `D_800A3200` and `D_800A3204`. Eight expected-word guards adjust only the stack slots for step, width and height. The compact jump table in `func_1511E780` therefore begins at +0x28 instead of +0x20. Its retail binding and linked instructions are unchanged.

Tools commit `80dcf12c` adds two probes. Run `python3 -B tools/tests/game_wave_surface_1511cb44_native.py /tmp/wave.bin` from the checkout in Linux and `python3 -B tools/tests/game_wave_surface_1511cb44_guest.py /tmp/wave.bin` with Unicorn available. The 32-bit harness passed at -O0 and -O2. The guest compared 1,248 raw IDO and retail cases across both dispatch sites and rejected a changed allocation size. External allocation, cosine, handle creation and texture calls use test doubles. These tests do not establish in-game visual behavior. For a host port, verify out-of-range float-to-unsigned phase conversion against IDO before relying on native casts.

Independent prediction, isolated Make and production ELF agree at SHA-256 `a921bf19f058c702fb9c958a469cef037c28719fe582d11e9b21bc160171257d`. All 83 neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
