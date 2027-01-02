# Inline owner identity

Starting from 3bd4cd536, func_150AEDF8 (handleInlineOwnerIdentity)
compiles directly to the 43 original words. Its 24-byte frame,
release binding and three alignment words remain intact. Only the
branch at +0x50 changed in raw code, from 54990013 to 57240013.

The first identity takes the command local once command selection is
complete. If the first ID fails, the current ID's final use is an XOR
with the second ID. A zero result indicates equality. This keeps the
first ID available for the replacement and preserves first-match
priority, key reads after stores and release behavior. Using XOR
without reusing the command local changed seven instructions.

## Verification

Run python3 -B scripts/verify-inline-owner-identity.py in the configured
WSL environment. The private candidate passed the updated verifier with
7,168 MIPS handler cases across nine alias layouts, 32 release cases
and 10,752 caller cases. Native 32-bit checks ran 786,432 handler and
131,072 dispatcher cases per profile at O0, O2 and O3 with 12 negative
controls. Other callback providers are modeled. No hardware run.

The private padded object and link matched production. Targeted Make
retained all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked functions matched. The complete 67,108,864-byte US ROM
retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
