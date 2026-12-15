# 3091. Script mode dispatch

December 15, 2026 · `func_1509BBA0` · `conker/src/game_C8950.c`

The former zero-return placeholder differed in 165 words. All **168 words** now match directly from C without changes to the guard ledger or compiler flags. The 672-byte slot spans `[0x1509BBA0, 0x1509BE40)` and starts at ROM offset `0xC9050`.

## Interface and traversal

The two calls in retail `func_15007B3C` at `0x15008064` and `0x1500806C` set the argument to 4 and 1 in their delay slots. The matching caller `func_15019130` passes 2 at `0x1501914C`. All three routes overwrite the call result before consuming it. These observations support `void func_1509BBA0(s32 mode)`. The declaration in `game_45B80.c` now agrees. All 16 functions in that unit and its entire padded object remain identical. The two retail calls from the unfinished caller receive no matching credit.

The dispatcher reads the head before `func_15096D08`. When the byte gate is clear and the current level differs from 50, it calls `func_1509BE40(0, 0x2000, 0x93)`. A false result in mode 2 returns immediately, bypassing both setup and cleanup.

After `func_1509C228`, the first iteration uses the current count and saved head. The loop follows each node's next pointer at offset `0x18` and reloads the count after handlers can change the list. [Note 2758](2758-game-script-node-dispatcher-guarded-byte-match-20261129.md) describes the neighboring routine, which snapshots the count and saves the link before dispatch.

| Condition | Effect |
| --- | --- |
| Every visited node | Publish the low ten bits of its kind in `D_800D2E48`. Skip a node with bit `0x8000` set. |
| Mode 4, bitmap bit set | Call the handler with 4 under context `0x06000002`, set state 3 and mark the node with `0x8000`. A clear bit skips this path. |
| Other modes, bitmap bit set | Set state 3. |
| Other modes, clear bit and `0x4000` | Call the handler with 1 under context `0x06000003`. Clear `0x4000` on the updated kind and check `0x8000` again. |
| Remaining node with `0x2000` and a stale stamp | Set state 2. |
| Remaining eligible node | Dispatch mode 2, or mode 1 when `0x0400` is clear, under context `0x06000004`. Mode 2 sets state 1. |

Every handler clears the temporary context on return. The normal exit clears a pending request before calling `func_1509B4A0` with a signed halfword and zero, then clears `D_800D3858`.

## Matching and verification

A 16-bit key and signed 32-bit bitmap index gave IDO the retail 56-byte frame and register lifetimes. Putting the shifted index first in each bitmap address expression fixed the last two commutative additions. The result survived assembly processing and layout padding. All 16 neighboring functions and the literal pools stayed fixed. Existing header and pointer diagnostics were unchanged after normalizing the private source path.

- Five layouts and 15 GNU links checked all 37 relocation sites. The raw and padded layouts use their respective local function addresses. All five called functions have exact linked slots, including the assembly-backed `func_150ADAF0`.
- The MIPS fixture exercised all 168 instruction positions. The native 32-bit C fixture agreed across 3,072 cases covering empty lists, setup gates, four mode values, flags, bitmap and stamp tests, callback mutations and pending cleanup. Helpers are modeled. Guest execution and native checks do not establish hardware or gameplay acceptance.
- Both isolated and installed runs passed 91 tests and detected 16 deliberate mutations. Shared tool checks fingerprinted 11,360 unchanged helpers and fixtures. This routine used the local compiler, disassembly and tests. No Claude review was needed.
- Production Make rebuilt two units and scheduled zero compiler calls on the follow-up dry run. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes across 720 owners stayed fixed.
- The full ELF matched the independent prediction without exclusions. Of 559 changed bytes, 518 belong to the function and 41 to metadata. The metadata changes cover 19 symbol-table bytes and 22 string-table bytes. Only the target size changed. `func_1501C860` and `D_800AA4B8` exchanged symbol order without moving either address. Seven negative controls tested the prediction.
- The eight sampled host-port functions remain empty in the checked generated source. The port, Release build and saves were left untouched.

Baseline commits `b255dba7` (consumer) and `d01adf1f` (tools).

Production ELF SHA-256 `667b244e72df28b78d81826c6c6b5189079b8e66ccc9b6a731f8cc116b87a0f9`

Private archive SHA-256 `61af26b377d4f06e83dad568aeb896e03cb39ac166b7349b35e92d8a4a290531`

## Recount and next step

Total **5,053 / 5,527 (91.42%)**, Game **4,380 / 4,854 (90.23%)**, Init **492 / 492**, Debugger **181 / 181**. Zero address drift. Of 474 remaining differences, 198 more matches reach 95%.

Next, check the resource layout and recover `func_15004FE0` in `game_32490.c`. Its single caller `func_1500E470` and all three providers match. The target still differs in 147 of 164 words.
