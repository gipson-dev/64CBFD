# Init recycler registers

[recycleReleasedResourceNodes](../../conker/src/init_8F90.c#L1018) (func_1000A348) now emits 43 of 51 words directly. The 216-byte slot also contains three padding words. See [Note 4700](4700-init-released-node-recycler-scheduling-20261228.md) for the list operations and caller.

The insertion pointer refers to the free head. The IDO path applies a 32-bit all-ones mask to preserve the pointer value while influencing register allocation. IDO folds away the mask. Native builds copy the pointer directly to avoid narrowing. This is a matching technique, with no claim that the original source used a mask.

The manager address stays in a3 and the successor uses a2. Nine manager-address guards were removed. Four of the eight remaining guards check the updated successor register before applying unchanged replacements. The free-head copy, successor branch and delay slots still differ. Both relocation sites are unchanged.

## Verification

Run `python3 -B scripts/verify-released-node-recycler.py` in the configured WSL build environment. The [regression check](../../scripts/verify-released-node-recycler.py) requires the eight remaining offsets and compares the fitted object, linked bytes and US image. Both compiler and retail MIPS passed 4,092 caller cases each. Native SDK32 passed 1,364 cases per profile at -O0, -O2 and -O3 and rejected a broken state gate, a missing backlink and the wrong released value.

Both compiler profiles preserved all 14 neighboring functions and their relocations. Independent fitting and linking reproduced the original object and ELF. Production Make preserved 1,475 object hashes, the ELF with 20,292 symbols, map, binary and progress. The unrelated pointer/integer warning at the return of func_10009CBC remains. All 5,919 converted functions matched with zero drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
