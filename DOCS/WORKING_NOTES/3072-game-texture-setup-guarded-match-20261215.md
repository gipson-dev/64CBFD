# 3072. Texture resource setup and cleanup list

2026-12-15 · N433 · [generated_139FC0.c](../../conker/src/game/generated_139FC0.c) · `func_1510CE60`

The production ELF matches the full 163-word slot at `0x1510CE60` through `0x1510D0EB` (US image offset `0x13A310`). This is a guarded C match. The previous build had 152 body words, 11 zero words and 159 slot differences.

## Command and list behavior

The first signed opcode check can skip the scan. Each command occupies eight bytes. Opcode `0xFD` selects a resource and `0xDF` ends the list. The unresolved-only and segment tests run before resolution. A zero segment calls `func_1510D0EC` with the resource ID, extent pointer, priority and retain flag. Adjustment bit 0 takes precedence over bit 1. A failed resolution sets a sticky failure flag and the ID still participates in cleanup.

The optional output requests a bitmap of distinct IDs. The allocated halfword list starts with the count and stores the IDs in ascending order. A failed list allocation publishes a null pointer without changing the resolver result. The scan assumes valid bitmap indices.

Retail carries the last resolver result and extent through the scan. A leading tagged command can read incoming stack bytes at frame offset `0x414`. A failed first lookup with adjustment can use the incoming extent at `0x424`. Only the bounded guest runs seed those bytes. The C language gives no portable first-use value for either local. No zero initialization was added.

## Compiler and guards

The existing IDO 5.3 O2/g3 MIPS II o32 recipe emits 162 words with a `0x430` frame and one saved general register. The raw slot has 90 differences after zero padding. The [ledger](../../conker/retail_word_patches.us.csv) adds 75 checked rows. Of 162 emitted words, 88 are retained, 74 change and one retained instruction anchors an inserted count spill. No instruction is removed. Both JAL relocations survive. The allocator call moves from byte offset `0x1F0` to `0x1F4`.

Most changes concern register assignment and independent scheduling. IDO reconstructs the count from the list length after allocation. Retail spills and reloads the count and compares the number written plus one with the length. The two tests agree throughout the bitmap's range. The expected-word checks reject a one-bit change to each row under both padders, 150 rejections in total. Fifteen GNU linker runs cover five placements of the assembled retail function and both padded objects.

## Verification and limits

- [Texture setup tests](../../tools/tests/test_game_texture_resource_setup.py) compare the compact and retail streams across 112 cases. The runs visit all 162 and 163 words respectively and compare ordered public reads, writes, helper calls and results. Two effective mutations check adjustment behavior. The first mask control used an input where the relevant bit was already set. Changing the seed made the mutation observable.
- The private overlay and installed tree each passed 46 tests covering texture setup, the resolver, attachment, palette and viewport. Native tests include all 7,762 valid IDs, duplicate IDs, allocation failures and aliased output. Both tool checks passed with 11,343 helper and fixture fingerprints verified. Other unchanged suites were not rerun.
- Of ten retail call sites, eight have exact caller slots. `func_150031EC` and `func_150039E0` remain different. Two calls in `generated_6A3D0.c` still declare a void return and use integer words for the two pointer parameters. They ignore the result and pass a null fifth argument. The existing o32 argument words agree, but those declarations remain a C type cleanup item. No caller changes or additional credit.
- The private Make output, independent substitution link, complete ELF prediction and ordinary production Make agree. The 551 changed bytes comprise 550 bytes in this slot and 1 symbol-size byte. All 5,947 other named functions, 1,454 other objects, 13 owner neighbors, 189,088 protected bytes, prior guards and conversion rows stayed fixed. Seven altered images failed prediction. No exclusions.
- The sampled host output still has empty definitions for setup and resolution. Its active build provenance remains unverified. No host build, Release, save or gameplay changes.

Production ELF SHA-256 `ba2a0c3976d1876b97b4b37a0154d8fb9414d1469521dbff3e849d84ade731d9`. Private qualification archive SHA-256 `63c3c70d064d604a98ac1a248cc4da59adf9474814b99840de21269139733e0b` under `conker/build/game-next-function-1510ce60-n433-private`.

## Recount and next target

Total 5,034 / 5,527 (91.08%). Game 4,361 / 4,854 (89.84%). Init 492 / 492 and Debugger 181 / 181. Zero address drift. Another 217 matches reach 5,251.

Investigate `func_1510F8D8` in `generated_13BB20.c`. The 215-word slot has 185 differences. Both providers match. Seven of eleven retail call sites have exact callers. Compare the coordinate widths and optional surface output across the particle and ground-contact callers before changing the placeholder.
