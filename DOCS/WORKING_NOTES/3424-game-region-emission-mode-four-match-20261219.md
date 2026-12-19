# Note 3424 - Region emission mode four

## Behavior and reachability

func_15013C38 calls D_80082F28[mode] with a record pointer and scaled floating-point density. Slot 4 at ROM 0x2279F8 holds func_1500D8C8. The callback returns void.

The routine samples the middle half of each vertical interval. Each emission consumes eleven clock and random pairs. The tenth product selects one of fourteen model IDs from D_80096104 using the full unsigned 32-bit product modulo 14. The final pair controls scale. Model 57 receives a further factor of 0.35. Native builds explicitly read the clock first.

## Byte comparison

The compact function emits 367 words with a 312-byte frame. Eleven expected-word guards follow the scheduling pattern of mode 3, including a clock relocation and one inserted delay-slot nop. The final 368 words match ROM 0x3AD78 through 0x3B337. All eight constants follow the existing seven literals in the owner. Neighbor text and relocations are unchanged.

Tools commit `431e89f4` exercises 256 mode 4 cases with deterministic helper calls and all 14 models. MIPS and native GCC at -O0 and -O2 passed. All 38 linked regression tests passed, including the original mode 3 coverage. Live graphics and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `03e00f84dc30b4096d5ada3802dd1f2b69d6ea9b80b4d5dba94f16b2e6dd9d81`. No symbol reorder was needed. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,376 / 5,513 (97.51%). Game 4,703 / 4,840 (97.17%). All 137 remaining differences are in Game with zero address drift.
