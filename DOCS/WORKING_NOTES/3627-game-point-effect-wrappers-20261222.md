# Three point effect wrappers and US cartridge verification - 2026-12-22

From the [assembly inventory](3626-assembly-inventory-20261222.md), three consecutive functions in `conker/src/game/generated_1ED0F0.c` now compile directly from C with the existing IDO 5.3 -O2 -g3 -mips2 profile. They cover 244 bytes from ROM 0x1EDA54 up to 0x1EDB48. No guards, build flags or layout adjustments were added.

| Function | Words | Direct JAL sites | Behavior |
| --- | ---: | ---: | --- |
| func_151C05A4 | 19 | 8 | Pass 800.0f, 2000.0f, 0.0005f, 5, slot and context to func_151D5334. |
| func_151C05F0 | 21 | 8 | Pass the same floats and the 15/20 pair to func_151D5404. |
| func_151C0644 | 21 | 4 | Use one unsigned draw from func_150ADA20 modulo 62, add 120 and pass the signed halfword ID to func_150E83AC. |

All three forward the position pointer, low byte of the second argument and full 32-bit context. The pair occurs in generated_1045D0 and generated_1E73B0, with other calls in retained assembly. Retail stack loads and delay slots confirm the argument widths.

## Checks

- The isolated and production padded objects match the original object including all relocations and 9,232 text bytes. Object SHA-256 is `f318c5d473378dd765ed02f26daea24dbc6e214fb4c23e8e3c847bbadf36544c`.
- Executed the identical retail instructions in big-endian MIPS32 with stubbed call targets. 6,144 guest cases covered all 256 slots with poisoned upper bits and eight draws including 61, 62 and 0xffffffff. Checked call arguments, order, return and stack restoration. Freestanding 32-bit native O0 and O2 tests passed 12,288 wrapper calls. Changing the modulus, first preset or second preset order failed under both profiles. These checks cover forwarding, not downstream gameplay.
- Twenty shared matcher, layout and padding tests passed. Production Make left the entire ELF, map, reference, guard ledger and Makefile byte-identical. All 189,088 protected bytes passed. Only the three assembly-to-C language fields changed in Game and combined progress. Make reported both targets up to date afterward.
- The US recount is 5,513 / 5,513 linked matches including 4,840 Game, 492 Init and 181 Debugger. Zero drift and zero differences. Remaining assembly totals 538 entries, including 490 Game, 47 Init and one Debugger. Review adjacent func_151C04F8 next, preserving both random draws and their order.

## Reproduce the US image comparison

With the private US references, extracted assets and build dependencies in place, run from the repository root in Linux or WSL.

```sh
make -C conker -j4 build/conker.us.elf progress.csv
python3 -B scripts/verify-us-rom.py
```

The [verification script](../../scripts/verify-us-rom.py) snapshots the linked ELF, uses the section exports and compression recipes from the inner Makefile and rebuilds the root cartridge in a temporary directory. It feeds the freshly compressed Game into the linker alongside the other rebuilt sections and extracted non-code assets. It leaves the existing build binaries and assets untouched. The normal raw objcopy output still includes the extra alignment and overflow described in Note 3626. The cartridge recipes consume the retail sections only.

| Input or output | Bytes | Digest |
| --- | ---: | --- |
| Linked ELF | 3,254,416 | SHA-256 e494d039adb5c340fe2fcc30d4fc4c9b897f39b59328602ab897bc8b105c4b63 |
| Extracted image | 2,467,288 | SHA-1 842e3d348e3c8ae0039e2ab367ad492f9b5266d8 |
| US cartridge | 67,108,864 | SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a |

Both outputs also passed full byte comparisons with their private references. An independent concatenation of the 63 linker inputs matched the full cartridge. A private one-byte mutation at the first wrapper failed the extracted check. A run overlapping the production link rejected a changing ELF. The final post-link run passed. This result uses retained assembly, existing guards and original non-code assets.
