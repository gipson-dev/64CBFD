# Paired attachment settings stores

[createPairedActorAttachments](../../conker/src/game/generated_1E73B0.c#L1533) (func_151BD828) prepares two pairs of child effects for callback 64. The original case 0x3D caller at 0x15031B68 passes the owner, channel 255 and context 1. See [Note 3876](3876-game-paired-attachments-20261223.md) for the allocation and lifetime audit.

Initializing the final limit and byte fields before the shared scale, flags, rate and first three limits recovers the retail stores at +0x3C0 through +0x3D4. The six guards at +0x3A8 through +0x3BC check the reordered stores and retain their original replacements. No call or read intervenes. All 41 raw relocation sites and the 528-byte frame are unchanged. IDO now matches 243 of 345 words with their bindings. Of 102 remaining guards, 101 change instruction words and one changes only a relocation.

## Verification

After a US build in WSL, run `python3 -B scripts/verify-paired-attachment-stores.py`. The [regression check](../../scripts/verify-paired-attachment-stores.py) compiles the current owner using Make's command, compares the compiler differences with guard offsets, and checks the fitted bytes against the ELF and prepared image.

The Note 3876 tests ran against the revised owner. Retail, compact and fitted MIPS each passed 256 cases including direct and original switch entry, allocation failures and child masks. The 32-bit native harness passed 128 cases per profile at -O0 and -O2 and rejected callback and scale mutations. The factories are modeled. Rendered effects remain untested.

Independent fitting preserved the entire 57-function object and ELF. Production Make preserved all 1,475 object hashes, the ELF with 20,292 symbols, map, binary and progress. Existing pointer/integer warnings at calls to func_151BFB2C remain. All 5,919 converted functions match with zero drift. The inventory retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
