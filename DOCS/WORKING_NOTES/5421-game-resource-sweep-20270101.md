# Resource cache sweep register allocation

The first candidate from [Note 5420](5420-length-edit-profiles-20270101.md)
is now in production. Only func_15114A1C uses the additional IDO option
`-Wo,-no_r23` in generated_13D350. The C body from
[Note 2658](2658-game-resource-cache-sweep-guarded-byte-match-20261123.md)
is unchanged. Among 288 source forms under 20 profiles, none beat 34
positional differences.

The compiler now produces all 94 words with the retail 64-byte frame.
Both saved-register insertions are gone. The ledger drops from 92 to 34
rows (25 fewer modifying rows and 33 fewer checks). Register assignments
and the two release argument moves still need guards. The routine moves
to the fixed-size screen using compile index 1. No new guard-free credit.

## Evidence

- Run `python3 -B scripts/verify-resource-sweep.py` under WSL to reproduce
  the selected raw build and verify all register substitutions, both call
  delay slots, the fitted object body, 18 bindings and the linked US slot.
- A private adaptation of the original symbolic test used loop index 24
  and the frame pointer in place of register 23 for the last saved role.
  Both entries and 16 inductive paths passed. Each of four guest streams
  passed 576 cases and 48 caller windows. Words 51 and 68 were outside
  dynamic coverage. The three normalized streams agreed on 292 fault
  prefixes. No raw fault equivalence is claimed.
- The historical whole-source hash no longer matches the shared file.
  The exact fixture body was checked against current source before running
  SDK32 UBSan at -O0, -O2 and -O3 with 576 cases each and seven negative controls.
- The private fitted object, ELF and binary matched. The private map
  differed only in object and output paths. Targeted Make preserved all
  1,475 object hashes, ELF, map, binary and progress CSV. The linked
  recount was 5,919/5,919. The complete 67,108,864-byte US ROM retained
  SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5433-private.
