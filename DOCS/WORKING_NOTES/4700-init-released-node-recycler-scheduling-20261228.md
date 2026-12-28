# Init released node recycler - 2026-12-28

[recycleReleasedResourceNodes](../../conker/src/init_8F90.c#L1018) (func_1000A348) emits 34 of 51 instructions directly. This removes the guards at +0x84 and +0x88 from [Note 589](589-init-released-node-recycler-match-20260930.md). The 216-byte slot includes three padding words. The remaining 17 guards cover the manager base register and the free-list links and branch delays.

When both state bytes are zero the routine returns the retained value, unlinks the resource from the active list and inserts it after the free head. Reading the old successor before assigning the backlink recovers the original load and store order. The redundant copy of the head pointer is gone. The caller in func_1000A03C checks D_8003E384 and clears it after the call.

## Verification

- Run `PYTHONPATH=. python3 -B scripts/verify-released-node-recycler.py` in WSL with the production build and US image. Fresh IDO output plus the 17 guards matches the fitted object with both address bindings. The linked slot, including padding, and the caller window match the US image. The sole aligned direct call is at ROM 0xA320.
- Each raw and fitted MIPS body passed 4,092 caller cases. The test starts at 0x1000A30C, checks three flag values, both directions of each list, output values, untouched bytes and stack restoration. It covers all four combinations of the two state flags for zero through four active nodes with zero through three reusable nodes. This assumes valid disjoint lists and writable release pointers.
- SDK32 with UBSan passed 1,364 cases at each of -O0, -O2 and -O3. All three profiles rejected a broken state gate, missing backlink and wrong release value. The alias probe verified 776 distinct native names.
- Both raw compiler profiles retained the other 14 functions and their relocations against b809a12b0. Unrelated IDO pointer warnings, native return warnings and duplicate Make recipes remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
