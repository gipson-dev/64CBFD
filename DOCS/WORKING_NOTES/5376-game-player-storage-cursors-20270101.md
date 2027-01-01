# Game player storage cursor initialization

In setupPlayerStorage (func_15005290), grouping both cursor initializers
with the loop header lets IDO finish the three pointer loads and signed
resource key first. Words 77 through 82 now match directly. All 32
relocation sites agree. The regression requires 136 direct words of 141.
Four guards select the buffer table saved register and one exchanges
the operands of an integer address addition.

The private N294 replay used the fresh compiler object, fitted object
and frozen reference. All 224 setup cases and 74 caller cases passed
on each stream. All 141 setup words and 11 allocator wrapper words
were visited. The private native stub was adapted to the current void
initializer declaration as in [Note 5195](5195-game-player-storage-setup-20261231.md).
SDK32 passed 1,024 cases each at -O0, -O2 and -O3. Ten native mutations
and two caller mutations were detected. Resource loading and initialization
were modeled. Gameplay was not tested.

The separate multiple-label screen covered 102 small guarded functions.
93 reproduced the baseline count and none improved. The other nine
were inconclusive. The player storage gain came from line grouping.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked functions match. The 67,108,864-byte US ROM retains
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Game has 60,545 guard rows. The US ledger has 66,806 rows.
Guard-free C remains 5,165 / 5,919 (87.26%).
Private evidence is in conker/build/asm-5381-private.
