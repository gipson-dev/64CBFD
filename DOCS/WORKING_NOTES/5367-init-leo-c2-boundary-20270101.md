# Init 64DD interrupt C2 error path

The expanded statement-boundary screen covered 114 candidates. Of the 95
that reproduced their control count, eight improved in isolation. The
strongest gain was in `__osLeoInterrupt`. The other 19 controls or builds
were inconclusive. No other candidates were installed.

An IDO-only label before the C2 failure status store lets the -O1 compiler
emit the branch layout and final delay slot. This removes 79 of 117 guards.
36 remaining guards preserve hardware register relocations for PI status,
Leo status and buffer manager control. Two select the first block pointer
stack slot at offsets 0x5E0 and 0x5F8. Direct volatile symbol references and
moving the block pointer declaration both worsened the match.

The symbol now spans all 441 words, including the trailing NOP previously
supplied by padding. The only byte changed in the owner object and linked
ELF was the low byte of the symbol size (1760 to 1764). The raw text and
ordered relocations match. Production reproduced the private object and
ELF, retained 1,474 other object hashes, map, progress and code image,
and matched retail at 0x26B10 through 0x271F3. GCC preprocessing with
includes removed produced identical source bodies. No 64DD hardware test
was run.

All 5,919 linked functions match. The US ROM is 67,108,864 bytes with
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Init has 6,267 guards.
The US ledger has 66,838 rows, 64,097 modifying and 2,741 check-only.
Guard-free C remains 5,162 / 5,919 (87.21%).
Private evidence is in conker/build/asm-5372-private.
