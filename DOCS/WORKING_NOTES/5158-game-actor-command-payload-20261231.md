# Game actor command payload

[applyActorPayloadCommand](../../conker/src/game/generated_FF0E0.c#L81)
(`func_150D1F6C`) handles position copies, owner flag updates, vector
resets and release requests. Callback slot 41 points to the function.

The [previous version](1892-actor-command-payload-match-20261031.md)
needed eight guards, including two inserted return-address loads.
Separate exits after copying the payload and clearing the owner flag
place those loads in the branch delay slots. IDO now emits all 58 words
and three relocations directly. The 24-byte frame is unchanged.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-actor-command-payload.py`
in WSL. The verifier assembles the original function from the retained
disassembly, compares raw and fitted code and relocations, then checks
the linked result against the complete 232-byte US slot at 0xFF41C.

- 2,576 cases ran against each of the three images. The tests reached
  57 callback words and all 28 words of the release helper. The duplicate
  return-address load at +0x84 is unreachable.
- The original and fitted images agreed at 42 interrupted accesses.
  Further tests covered nine rebased cases and 96 dispatcher cases.
- Each native SDK32 profile (O0, O2 and O3 with UBSan) passed 131,168
  cases. All ten negative controls were detected. Partial overlap of
  structure copies was tested only on the guest.

The full object matched in the private and production builds. All 1,475
object hashes, ELF, map, binary and progress CSV were preserved. All 5,919
linked C functions match without drift. The US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
