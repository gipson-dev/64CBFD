# Game timer reset schedule

[func_150A00F0](../../conker/src/game/generated_CD5A0.c#L37) clears the
active bit and both counters for ten timers. The native name is
`resetTimerRecords`. The record padding and the low seven flag bits survive.

## Address loads and ordering

The loop and its raw IDO output are unchanged. The previous schedule in
[Note 1683](1683-ten-record-state-reset-match-20261023.md) dropped three
redundant high-address loads before aligning the remaining instructions.
Choosing the loads at raw offsets +0x18, +0x3C and +0x44 instead keeps
the first mask and byte store at +0x10 and +0x14, and the second mask at
+0x34, in their compiler order. All three omitted instructions are
`lui at` with the D_800D3010 HI16 relocation.

The raw function still has 46 words. The 43-word linked slot now uses
14 substitutions and three omissions. Each of the 29 remaining words
and its relocation list pass through unchanged. The four neighboring
functions and the complete padded object are byte-identical to the previous
build. The timer reset still counts as guarded.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-timer-reset.py` from the repository
root in WSL. The verifier checks the raw digest, all direct words and bindings,
all 17 stale-word controls, and the linked slot against the US image.
Raw and fitted MIPS each passed 1,024 resets, covering all instructions.
The 28-word caller passed 64 cases. The SDK32 harness uses the current
record definition and checks 4,096 resets, 256 caller cases and ten
negative controls at each of -O0, -O2 and -O3. Raw memory outcomes do
not establish instruction-by-instruction fault equivalence.

The production Make build preserved all 1,475 object hashes, the ELF,
binary, map and progress file. The recount found 5,919 exact matches,
zero drift and zero differences. The 67,108,864-byte US ROM matched
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
