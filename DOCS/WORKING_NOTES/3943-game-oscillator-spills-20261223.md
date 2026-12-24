# Integer oscillator stack spills - 2026-12-23

The embedded oscillator callbacks func_150C5E0C, func_150C673C and func_151AB090 now declare the saved notification byte before the payload pointer. IDO spills and reloads that byte at the retail SP+0x27. Each 60-word body now matches 57 words directly. The three remaining guards per copy move the pointer store and reloads from SP+0x18 to SP+0x1C within the same 40-byte frame. All four relocation bindings per function match.

Inlining the integer random draw also matched the pointer slot in the first owner. That expression permits evaluation of the range before the draw, violating the live-provider test documented in Notes 1981 and 1982. Keep the separate statement so the updated range and minimum are observed. The notification is still sampled before the clear.

The guest oracle checked raw and padded instructions for each owner against the reference over 1,738 defined cases per form. The three C bodies are identical after substituting the function name. The existing two-name native harness exercised the shared body on 818 cases per target at -O0, -O2 and -O3 with UBSan. All nine negative controls failed as expected at each optimization level.

The production build preserved all 1,475 objects, the ELF, map, binaries, progress CSVs and 189,088 protected Game bytes. Guard rows fell from 96,016 to 96,007. The 5,887 converted functions still match. The inventory retains 164 assembly slots. The independent US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay test was run.
