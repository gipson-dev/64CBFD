# Game bounded queue

[appendBoundedQueueRecord](../../conker/src/game/generated_1B7EC0.c#L101) (func_1518ABD0) now emits all 82 words and eight relocation sites directly. The new record holds the previous tail link. Copying the queue timer before incrementing the unsigned count lets IDO schedule the loads and stores in retail order. The signed capacity comparison and eviction path retain the original wrap behavior. All 17 register guards were removed.

## Verification

After building the US target, run `python3 -B scripts/verify-bounded-queue.py` in WSL. The [verifier](../../scripts/verify-bounded-queue.py) compares raw and fitted code and bindings, resolves the linked body against the prepared image and checks calls at ROM offsets 0xE83F0 and 0xF8B48.

The [original queue suite](2354-game-bounded-queue-append-match-20261113.md) passed all eight tests in a private replay using the current source, previous owner, empty target guard list, updated raw hash and equivalent native mutation patterns.

- The independent model covered 1,536 cases. A synthetic callback table exercised all 256 selector values across 768 cases.
- All four streams agreed on 32 connected caller cases, 384 mutations and 137 access cuts. The 360 allocator alias cases showed zero differences, including 36 modeled stops. Twelve links covered three symbol layouts.
- At each of -O0, -O2 and -O3, 1,024 native cases passed with UBSan and ten negative controls. Providers were modeled. No live gameplay test was performed.

Independent fitting reproduced the entire four-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
