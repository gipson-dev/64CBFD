# Record preset switches match without guards - 2026-12-24

In [generated_1BA1D0.c](../../conker/src/game/generated_1BA1D0.c), the variant classifier and pointer selector now appear together before the effect descriptor. Their bodies are unchanged. The classifier definition now precedes its caller, so the forward declaration is redundant and was removed.

IDO places both pairs of tables at the offsets expected from `jtbl_800A7B7C`. Each pair contains 122 high-type entries and 23 low-type entries. The classifier uses +0 and +0x1E8. The pointer selector uses +0x244 and +0x42C. This removes four offset guards. The existing descriptor guard at `func_1518D1C0+0x10C` now checks for +0x488 in the raw object. Its replacement word and retail table binding are unchanged.

## Verification

- [verify-preset-switches.py](../../scripts/verify-preset-switches.py) checks the compact and padded functions, relocation ordering and signed carry, all 290 table destinations, and retail instructions. Private and installed guest runs covered all 158 classifier words and 120 selector words in 10,368 and 4,704 cases respectively.
- Private SDK32 harnesses used the current candidate and baseline ELF in place of frozen historical inputs. Both bodies matched the historical test bodies. At -O0, -O2 and -O3 the classifier passed 1,703,936 cases per profile across all type and variant bytes. The selector passed 2,048 cases per profile, including exact pointer identity for all 19 presets. All 12 negative controls were detected. No gameplay or hardware testing was performed.
- The only compact instruction changes were the five expected table offsets. Production Make recompiled one unit. Its padded object and the complete ELF were byte-identical to the baseline and private prediction. All 1,475 object hashes, map, binaries, progress files and 189,088 protected Game data bytes were unchanged. The follow-up dry run was current.
- The original 541-slot inventory retains 136 assembly functions. All 5,915 linked C functions matched. The complete 67,108,864-byte US ROM matched directly and by SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,001 guards across 1,655 functions.
