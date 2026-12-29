# Game actor resource transition

[applyActorResource](../../conker/src/game/generated_AEB40.c#L878) (func_150837D4) now matches all 70 words and nine relocations directly from C. The routine reads a signed height from the resource definition before setup. It reloads the definition after setup because a callback can change the table entry. Using the byte stored in actor[6] for the count lookup and allocation preserves truncation of the helper result. The 48-byte frame and three-argument interface are unchanged.

## Verification

After a US build, run `python3 -B scripts/verify-actor-resource.py` in WSL. The [verifier](../../scripts/verify-actor-resource.py) checks the Make compiler output, absence of guards, fitted code and bindings, linked and retail bytes, and four direct calls with delay slots.

Replayed the [Note 1231](1231-game-complete-actor-resource-transition-byte-match-20261010.md) behavior models with the current compiler output, fitted object and original assembly. The 4,848 guest cases exercised all 70 words. Separate checks covered 22 alias cases, 428 fault prefixes, 48 rebased cases and 48 connections through the original animation selector. Other callbacks were modeled. Native 32-bit tests at -O0 and -O2 each passed 105,472 cases and rejected three mutations. The private replay updated the signed-height mutation to use the new table expression. Hardware gameplay was not tested.

Independent fitting reproduced the entire 31-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
