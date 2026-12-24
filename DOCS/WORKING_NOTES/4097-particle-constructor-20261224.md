# Particle constructor store order - 2026-12-24

In [generated_E1280.c](../../conker/src/game/generated_E1280.c), func_150B3F5C initializes payload.zero0 immediately after copying the source bytes. The write targets the local payload and is independent of the request count, flags and lifetime. IDO now issues the float store at offset 0x44 and byte store at 0x48 in retail order.

The old guard block covered all 99 words. Two rows exchanged the stores and 97 checked unchanged words or bindings. The complete block is gone. The raw compiler object now provides all 396 bytes and seven relocation sites directly. The padded owner, including the other nine functions, stayed byte-identical.

Run `python3 -B scripts/verify-particle-constructor.py` from the project root with the built US checkout and the original private particle payload baseline for the historical oracle. The new verifier supplies the linked symbols to the guest and passes the installed C body to the SDK32 harness. Tools commit c72bf2f2 allows alternate bodies in a separate output directory. The original manifest and historical experiment remain intact.

All 156 guest cases passed and covered all 99 instructions. Native checks passed 144 cases per profile at -O0, -O2 and -O3 with undefined-behavior checks. All 16 source mutations failed as expected. Helper calls are controlled. These checks do not establish visible runtime effects or audible playback.

All 1,475 object hashes, the linked ELF, map, progress files, extracted image and 189,088 protected bytes were unchanged. All 5,916 C slots matched. Both direct streams and the final 67,108,864-byte US ROM passed. SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The ledger has 96,834 rows across 1,630 functions. Guard-free C reached 4,286 of 5,916 (72.45%). Game remains at 5,243 of 5,330.
