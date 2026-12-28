# Game session reset - 2026-12-28

[resetGameSessionState](../../conker/src/game_3BA70.c#L25) (func_1500E5C0) now clears the 20 counters and two 12-byte arrays with separate loop indices. Under the normal IDO profile both loops unroll with the retail store order. Reusing the same counter suppressed unrolling of the first loop. The explicit four-pointer clear now follows the observed ascending store order. The separate no-unroll compilation is gone.

The raw 83-word routine retains its 0x18-byte frame. Guards fell from 31 to 23. The change removes 14 old sites and adds six around pointer table address setup at words 47 through 52. Seven sites cover loop end bindings and setup and ten cover register choices after bzero. This is still a guarded match.

[Verification](../../scripts/verify-session-reset.py) checks the raw and fitted words and relocation records at all 23 sites. The linked words match the US image at 0x3BA70. The raw routine matched retail external memory accesses and helper calls in 24 guest cases, 882 access prefixes and the startup caller window at 0x1500E534. Native 32-bit tests passed 24 cases each at -O0, -O2 and -O3 plus UBSan at -O2. A shortened counter clear failed at every optimization level.

Compared with 65f120bb3 all 1,475 production objects stayed byte-identical. Independent and production links preserved the entire ELF including 20,292 symbols, map, binary and progress CSV. The assembly audit retained 132 entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
