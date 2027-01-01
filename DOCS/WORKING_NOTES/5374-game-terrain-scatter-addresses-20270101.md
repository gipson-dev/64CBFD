# Game terrain scatter address scheduling

In func_150E42F8, putting the no-height sentinel assignment and loop
header on the same line lets IDO schedule the address loads at offsets
0x68, 0x6C and 0x70 directly. The assignment still runs once before
the loop. All 15 relocations match. Four register differences remain
in the 135-word function at 0xFC, 0x110, 0x1A0 and 0x1A8.

The private replay used the terrain scatter fixtures with current symbols
and the retail, raw and fitted streams. All 216 cases passed on each
stream with 123 reachable words exercised and 54 access-cut pairs
checked on retail and fitted code. SDK32 ran 207 cases each at -O0,
-O2 and -O3. The private negative-control generator was adjusted to
remove the sentinel assignment without consuming the loop header.
All six native mutations were detected. Providers were modeled and
gameplay was not tested.

The full owner object, private ELF and code image matched production.
Targeted Make preserved all 1,475 object hashes, ELF, map, code image
and progress CSV. All 5,919 linked functions match. The 67,108,864-byte
US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Game has 60,556 guard rows. The ledger has 66,817 rows.
Guard-free C remains 5,164 / 5,919 (87.24%).
Private evidence is in conker/build/asm-5379-private.
