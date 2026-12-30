# Game actor turn motion

[updateActorTurnMotion](../../conker/src/game/generated_DE5A0.c#L67)
is the slot 7 handler described in [Note 2662](2662-game-actor-state-motion-callback-byte-match-20261123.md).
The captured angle doubles as the signed 16-bit scaled turn. The correction
reads the previous value directly. IDO folds jumps at the height lookup
and facing update. All 11 relocation sites match in the raw object.
The frame remains 56 bytes. Of 98 words, 84 match directly. The remaining
14 guards cover register allocation and the saved angle's stack slot.
The original ledger included 36 check-only rows, so 48 fewer words now
need modification.

Run `python3 -B -m tools.tests.verify_actor_state_motion` from the repository
root under WSL after building the US image. The [verifier](../../tools/tests/verify_actor_state_motion.py)
checks the current Make output, fitted object, linked ELF and retail image.
The earlier study remains frozen. Its installation flag refers to that
older source snapshot.

- All six symbolic clamp and callback paths agreed. Each version passed
  1,056 guest cases. Word 57 is an unreachable duplicate load between
  two branch targets. The verifier checks both branch encodings.
- The 14-word caller window passed 15 calls, 15 disabled and 15 null
  entries per version. The fitted, linked and retail code agreed on 125
  fault prefixes. This excludes raw private stack and fault equivalence.
- Native SDK32 checks passed 256 cases each at -O0, -O2 and -O3 with
  UBSan and strict aliasing. Ten negative controls were rejected. Public
  alias and nonfinite cases remain guest-only. Gameplay was outside scope.

All four neighbors stayed unchanged. Private padding and linking reproduced
the object and ELF. Focused Make preserved all 1,475 object hashes, ELF,
binary, map and progress CSV. The complete US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. No PC port or Release files changed.
