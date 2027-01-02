# Rank IDO candidates by guard savings and word edits

At 5bb41da74, replayed the 24 functions with candidates from Note 5427
and func_150CE150, which changed in Note 5428. Pass those symbols to
`python3 -B scripts/screen-ido-passes.py -j 7 --rank-length-edits`.
The [focused report](5429-ido-edit-distance-20270101.csv) covers 1,800
trials. All 52 previous candidate outputs retained their reported fields.
The payload control improved from 10:+2 to 5:+2 without a new lead.

Positive distance_saved means fewer insertions, deletions or substitutions
against the projected target, counting relocations. Prioritize positive
savings on both axes. Neither metric proves semantic equivalence.

- func_150B8F44 saves 91 positional guards with -Wab,-noxbb, but edit
  distance worsens from 192 to 195. The new schedule inserts a v0 to v1
  copy near word 186, changes the following address base and adjusts five
  branch distances. Keep the current profile.
- Only func_151AE0E4 improved both measures. The stock C with -Wab,-noxbb
  improves distance from 50 to 48. A separate private source screen
  found 33 differences with 96 words and a 56-byte frame. Declare
  `s32 skip;` immediately after position[3], assign
  `skip = (s32)(140.0f / record->spacing);` before the index calculation
  and use `record->count - skip - 1`. Reproduced in the original owner
  outside the batch. Next verify the record access order, floating-point
  conversion, branch delay slots and register roles before adoption.
- func_150380C0 still needs the actor pointer spill and reload at words
  178 and 189. Reusing dy for the sentinel and inlining the candidate
  number restored both stack offsets but displaced eight floating register
  operands. Explicit actor pointers and narrower locals did not resolve it.

Six script tests passed. No production or matching changes. Private
artifacts are in conker/build/asm-5441-private.
