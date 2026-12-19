# Note 3346 - Animated quad renderer

The retail callback tables at `0x8008B7BC` and `0x8008C24C` both reference `func_151720C4`. No direct Game JAL was found. The routine skips lifetimes below two, resolves direct or indexed frames, updates cached rendering state and emits two triangles. Lifetime controls alpha up to a maximum of 255.

## Stack behavior

Even when the low mode nibble matches, the helper at `0x15142FBC` still runs. On those hits the guest inherits cycle and render words from entry SP minus 76 and 80 respectively. The IDO build depends on its precise volatile stack layout, including reads without a local assignment on hits. This is compiler-specific. The native path uses the existing overlayRenderStackWord interface and passes the high byte of the sync word. Native tests supplied that interface. PC port integration and live rendering remain untested.

## Match

The function uses a 208-byte frame and fills its 334-word slot. IDO emits 207 matching words directly. The 127 guards normalize register assignments and two independent swaps at word pairs 101/102 and 133/134. No words were inserted or omitted. Eight guarded sites retain relocation bindings. All 34 sites passed seven link placements. Incorrect word and relocation expectations failed at +0x90. The Makefile binds compact rodata to `jtbl_800A7000_game`. All 81 table entries agree with retail.

## Verification

The unguarded candidate agreed with retail across 2,048 MIPS fixtures with controlled helpers and another 2,048 with the retail render-state helper. Texture loading was simulated in both runs. Each included 1,374 active draws across all six combine modes and 674 early returns. Native 32-bit O0 and O2 replayed the controlled cases. All four negative controls were detected.

The private build, production Make and independent prediction agree on ELF SHA-256 `6420eafbb9081bb336f5562c194a8186ccd1db4919321df5e26ea9f0e1ad34d3`. The prediction covers the slot, symbol size and two adjacent symbol and string table swaps (D_16003A2C with D_800A8108 and jtbl_800A7000_game with func_1516706C). All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,308 / 5,526 (96.06%). Game 4,635 / 4,853 (95.51%).
