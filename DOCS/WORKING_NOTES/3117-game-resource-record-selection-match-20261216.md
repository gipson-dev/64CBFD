# Game resource record selection · 2026-12-16

`func_15017930` in [game_44C40.c](../../conker/src/game_44C40.c) now matches all 124 words directly from C. It replaces a three-word zero-return placeholder. The previous slot differed in 122 words. The conversion count stays fixed.

## What the routine does

The retail caller `func_15007B3C` passes the signed value of `D_800BE9F0` at `0x15007D80` and discards the return value. The caller remains a placeholder. The recovered function takes one signed index and returns void.

1. Ask `func_1502B7F0` for the resource at path `(12, index, 5)`. The first argument points to the slot holding the record base. The shared header still declares `D_800D3098` as an array, so the owner declares the pointer locally.
2. Divide the returned byte length by 52 using unsigned arithmetic. Pass the base and record count to `func_15017B20` at `0x1501797C`. Its retail prologue consumes both arguments. Its current C body is still a stub.
3. Count records whose upper six flag bits encode type 1 and whose subtype is 2, 0 or 6. Clear the word at offset `0x20` for types 2 and 7.
4. If the count is nonzero, allocate a pointer array. On success, store the selected record pointers in input order. On failure, retain the count and leave the list null. Clear the 384-byte and 32-byte buffers in that order.

A cursor scoped to the successful allocation branch reproduces both pointer moves and the loop register allocation. The address calculation assumes the target's 32-bit ABI. The roles of the cleared fields and buffers remain unnamed.

## Evidence

- Compared the US ROM range `0x44DE0..0x44FD0` (end exclusive) against the C object and independently assembled reference. The 40-byte frame, 25 relocation sites and all five neighboring functions verified. Ten GNU links agreed at five placements, including the signed low-half boundary. No word patches, new compiler flags or Makefile changes.
- The retail interpreter covered all 124 instructions in 84 cases. Native 32-bit C at `-O0` and `-O2` agreed on calls, counts, list contents and field clears. Cases include empty and partial records, rejected subtypes, allocation failure and count changes by callees. External calls were simulated. The private harness rejected 18 source mutations.
- Isolated and installed suites each passed 198 tests. The shared tool checks passed in both namespaces. Verified 11,387 existing helper and fixture fingerprints. The separate dirty tools checkout was left intact.
- Make rebuilt one owner. The other 1,454 objects stayed identical. The independent reference link and predicted ELF agree with the production ELF, including all metadata. Of 376 changed bytes, 366 are in the slot and 10 are metadata. Six symbol-table bytes and four string-table bytes account for the function size and the reordered entries for `D_800D30F0` and `D_8008B0F0`. Their addresses are unchanged. Seven deliberate image changes failed verification. All 189,088 protected data bytes across 720 owners match.

Production ELF SHA-256 is `8f49ff21efa627759a17bfe139397b708dac0fc1fbf01e1467d6502e08d078e4`. The private pre-install archive SHA-256 is `86699ff5fc45f7db8dba9d7451a5765a8028d0c7f0f8e056c88867a6151270ad`.

## Status and next step

Total **5,081 / 5,527 (91.93%)** and Game **4,408 / 4,854 (90.81%)**. Init and Debugger remain at 492 and 181 exact converted functions. Zero address drift, 446 still different. Reaching 5,251 requires **170 more** matches.

Next, recover the 289-word `func_15017B20` in the same file. Its one direct retail caller now matches. Audit the ten outgoing calls, including four 64-bit shifts. The sampled host-port output still has empty bodies for all five inspected symbols. Active host build provenance is unverified. No host, Release, save, gameplay or hardware changes were tested.
