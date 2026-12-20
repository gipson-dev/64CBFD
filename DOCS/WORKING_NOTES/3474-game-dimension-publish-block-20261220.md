# Actor dimension output block - 2026-12-20

Tools `11131e98` extends the [shorter scalar height trial](3473-game-dimension-early-output-lifetimes-20261220.md) for `func_1507C3E0`. Keeping height live through the attachment adjustment and using named output pointers recovers a 317-word body with a 160-byte frame. The volatile array and pointer choices remain experimental.

All five early exits and the unscaled path branch to retail word 289. Comparing branch position, primary opcode and destination together gives 35 of 49 retail branches, previously 27. The candidate has 48 branches. The complete translation unit now gives 108 directly matching words after binding, up from 89. All 122 switch entries remain byte-exact.

Both tests from [Note 3472](3472-game-actor-dimension-retail-tables-20261220.md) passed. The guest test fills the frame with 0xCD before each run, checks the zero store at sp+0x64 and compares the raw base radius and height at sp+0x98 and sp+0x9C alongside the three output halfwords. All 8,192 cases passed. The 32-bit O0 and O2 native runs reproduced all 49,152 expected bytes each. All four mutation controls failed as intended.

The extra output instructions use local pointer storage. Retail saves ra and f20 and reloads the original output pointers. Investigate those differences and the state-dependent group at words 101 through 188. The study still differs in 209 body words and has no production credit.
