# Handwritten collision ray query

## Classification

The original `asm/D86A0.s` marks `func_150AC9C0` as handwritten. It saves gp, fp, s0 through s7 and all twelve high floating-point registers individually in a 112-byte frame. The triangle helper at 0x150AD364 consumes the live ray and returns hit data in saved registers. There are 28 aligned direct calls to the entrypoint in the US ROM and no direct calls to its eight interior labels. This scan cannot exclude computed transfers.

As recorded in [Note 2970](2970-game-interior-label-inventory-and-retail-layout-reconciliation-20261210.md), the interior labels share the enclosing frame. The Makefile now binds them at their original offsets. All eight retain their addresses with zero size. The extracted assembly replaces nine zero-return bodies. Only the enclosing function had a progress row.

## Verification

The full 2,468-byte slot at ROM [0xD9E70, 0xDA814) matches SHA-256 `205e1d00da2023a7f83dcb467bebf5e70e5743e82af5fead5bd6016379c2a8f3` with 53 relocation sites and zero guards. Tools commit `649e0393` checks the source against the master assembly, independently binds the padded object and compares the linked tracer and triangle helper with the ROM.

Run `python3 -B -m unittest tools.tests.test_game_ray_query_150ac9c0` from the built US checkout with Unicorn installed. The 512 cases use a synthetic static leaf with two horizontal triangles. They check the nearest hit against the analytic intersection, null output pointers, optional vertex copies, distance limits, empty leaves, out-of-bounds and zero rays, saved registers and output canaries. Clearing the success flag fails case 2. The phase helper is stubbed. Dynamic-object hits and gameplay remain untested.

The predicted, isolated Make and production ELF agree at `abf5322490c6b1dfccbf9c502d85aa701d0b0b9803f133751d137af694266861`. The checks preserved 5,914 other sized function entries, 1,454 other objects and all 189,088 protected bytes. Only the ray entry changed language in the progress CSV. No new C matches were awarded. The next mismatch is `func_151E5FF4`.
