# Game actor alpha

[writeActorProjectedAlpha](../../conker/src/game/generated_58F80.c#L873)
(`func_1502D630`) writes the fourth shading parameter. The
[previous match](1220-game-actor-alpha-shading-byte-match-20261010.md)
required four inserted words and 121 guards (17 modifying and 104 check-only).
IDO now emits all 125 words and 19 relocations directly.

Of 128 combinations of seven zero and one literals, two matched. The smaller
change uses integer zero in the negative-depth comparison and both zero-alpha
assignments. C converts each zero to float. Keeping the earlier reciprocal
test as `0.0f` lets IDO reproduce the retail register schedule.

Run `python3 -B scripts/verify-actor-alpha.py` with the US build available.
It checks the unpadded object and replays 703 guest cases, 1,728 bounded
floating-point edge cases, 24 aliases, 358 fault prefixes and 168 dispatcher
cases with the linked RGB and matrix routines. The 32-bit native harness
checks 203,972 inputs. The bounded model does not establish hardware behavior
for nonfinite inputs.

The focused Make rebuild preserved all 1,475 production object hashes, the
ELF, binary, map and progress CSV. The recount found 5,919 linked matches
with zero drift. The 67,108,864-byte US ROM passed independent verification
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
