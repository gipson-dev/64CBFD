# Game model geometry direct match

The geometry parser func_150028BC now emits all 417 words with 15
relocations and a 328-byte frame. The first display-list scan uses a
for loop. When opening a vertex run, the count store uses the current
index and advances it once. The explicit transfer to the command
increment and the IDO-only label let the compiler reload the display
list in the branch delay slot. These changes remove the six guards
from [Note 3968](3968-game-model-geometry-20261224.md).

The regression now requires raw bound bytes to match retail and linked
bytes and rejects any ledger row for this function. It ran 1,560 cases
per stream starting at the two caller sites. The 32-bit native harness
ran 256 cases per profile at -O0, -O2 and -O3. All three native
mutations changed the result. Allocation and free were modeled.
No gameplay test was run.

The private object, ELF and code image matched production. Targeted
Make preserved all 1,475 object hashes, ELF, map, binary and progress
CSV. All 5,919 linked functions match. The 67,108,864-byte US ROM
retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Game has 4,537 guard-free functions and 60,539 guard rows.
The US ledger has 66,800 rows. Guard-free C reaches 5,166 / 5,919
(87.28%). Private evidence is in conker/build/asm-5382-private.
