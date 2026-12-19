# Note 3340 - Shared resource acquisition

The constructor allocates an extended actor, acquires or reuses a resource node and copies the descriptor and optional state. New nodes link to the previous list head only after loading succeeds. Reuse permits a match at link 99 and fails at link 100. Preserve the separate cleanup paths for allocation failure, load failure and search exhaustion.

## Match

The prior C body occupied 255 words with an 80-byte frame. Restoring the success branch, linking through the saved next pointer and expressing the retention exceptions explicitly recovered the control flow. Reading the three descriptor components directly and reordering locals restored the 72-byte frame. IDO now emits 256 words with 202 direct matches. The 54 guarded entries cover the list lookup delay slot, operand and register order, state copy scheduling and associated branches. Eight entries move relocations. No instructions are inserted or omitted.

All 37 relocation sites passed seven legal link placements. Moving the Init calls below 0x10000000 crosses the MIPS JAL region and the linker rejected that test placement. Stale instruction and relocation controls failed at +0x2C8.

## Verification

The unpatched guest candidate agreed with retail on 4,096 cases using simulated helpers. The harness compared return values, helper arguments and ordering, actor and list memory, and reference counts. Native 32-bit O0 and O2 reproduced 14 observations per case. Controls changed the list limit, actor limit, retention bit and cleared flag. Live gameplay remains untested.

Of 26 retail direct calls across 21 routines, 22 sites in 17 exact routines remain present. The missing calls belong to `func_150BD070`, `func_150DECC0`, `func_150F892C` and `func_15138424`. Those four remain open.

The independent ELF prediction changed only the slot and its symbol size from 1,020 to 1,024 bytes. Both Make builds produced SHA-256 `0768e9fafd4addd270a0c3659e40f144a27dc525b2714c16a9ccb6d75db5113e`. All 1,454 other objects, 5,947 unrelated functions and 189,088 protected data bytes stayed fixed. The repeat dry run planned no compiles.

Total 5,302 / 5,526 (95.95%). Game 4,629 / 4,853 (95.38%). No address drift.
