# Working Note 3105 · Forty-vector initializer

On 2026-12-15, `func_15008E10` in `conker/src/game_362B0.c` matched all 206 executable words directly from C. Two trailing zero words complete the 208-word slot at 0x15008E10–0x15009150 (exclusive). The function keeps its 24-byte frame. The word-patch ledger is unchanged.

## Behavior and interface

The two callers reset the slot count with `func_15008E00` and register sources 0 and 1 or 2 and 3. Both now declare `void func_15008E10(s32 source)`. The calls at 0x1500E8A0, 0x1500E8A8, 0x15011370 and 0x15011378 and both full caller bodies match the US image. Both caller objects remain byte-identical.

The initializer stores the ID in `D_800DDE54` before calling `allocate_memory(480, 1, 0, 0)`. It rereads the count after allocation and publishes the pointer in `D_800DDE60`. The loop clears 40 triples of floats. The final component receives the signed halfword at offset 0x14 of the 24-byte source record. The code clears byte 0x17 and increments the count. The field names describe these operations. The higher-level purpose of the vectors remains open.

## Verification

- IDO 5.3 with the existing compiler flags, the normal C padder and GNU assembler reproduced the code. The reset neighbor and data pools stayed fixed. Fifteen GNU linker runs exercised the 11 relocations in five placements.
- `tools/tests/test_game_vector_initializer.py` checks all four source IDs, five signed seeds and both unchanged and redirected allocation slots in MIPS and native SDK32 tests. The guest checks store order. The native test checks surrounding vectors and slots. The allocator is intercepted in these tests.
- Both the isolated tools overlay and installed build passed 143 tests. Each rejected all ten deliberate source mutations. Project tool checks passed in both namespaces and 11,374 existing shared files were fingerprinted again.
- The ordinary production build, independent reference link and full ELF prediction agree with no exclusions. Of 636 changed bytes, 599 belong to the target code, 18 to the symbol table and 19 to the string table. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes remained fixed. No conversion rows changed.
- Production ELF SHA-256 is `5cbd096c1706673b2a12f9b9848d825731a57757b38b762bf90a8faca1010c9c`. The local qualification archive SHA-256 is `712b63d4677a6ea910ffb136af86edc18236a0aa1e9666537f4120c439d8ca4a`.

The production recount is **5,067 / 5,527 (91.68%)**, with Game at **4,394 / 4,854 (90.52%)**, zero address drift and 460 differences. Another 184 matches reach 5,251. The host sample still contains empty generated bodies. Active PC build provenance and runtime behavior remain unverified. No host files, Release artifacts or saves changed.

## Open work

`func_15043384` remains private in N467. Its closest in-slot candidate passed 179 guest and native fixtures but differs in 114 words. The renderer still needs a matching frame and register allocation, a consistent cursor declaration and validation of the animated icon alias. It receives no credit.

The next lead is `func_150D85AC` in `generated_105760.c`. Its 192-word slot has 189 differences. Check the exact caller `func_1507D754` and nine outgoing calls before adoption.
