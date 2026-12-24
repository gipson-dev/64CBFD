# Direct Game matches for motion, angle lookup and argument forwarding

The unguarded count advanced to 4,336 of 5,919 (73.26%). The remaining 96,499 guard rows cover 1,583 C functions. At this denominator 104 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Change |
| --- | ---: | ---: | ---: | --- |
| func_1518F058 | 44 | 2 | 20 | Use one local motion pointer to update the two endpoints |
| func_151423D8 | 27 | 4 | 7 | Keep the masked angle quadrant in an unsigned byte |
| func_151581D8 | 19 | 1 | 10 | Widen the alternate flag before forwarding the arguments |

Tools commit 67eea344 pins the new compact text and wrapper hashes. Applying just the ten removed wrapper rows to the previous compact text reproduced the new text exactly. All function boundaries and relocation records stayed fixed. The renderer check verified the same 22 literal references and rejected separate mutations to the wrapper, renderer and literal bytes.

Run `python3 -B scripts/verify-game-motion-angle-forward.py` to verify the compiler payloads, relocations and 263 guest calls per image. Cases cover all 256 input angles, three time steps and four forwarding combinations. External helpers are modeled. The private 32-bit fixture passed at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
