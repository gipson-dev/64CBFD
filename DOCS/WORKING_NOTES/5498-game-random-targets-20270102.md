# Random animation targets match directly

[updateRandomAnimationTargets](../../conker/src/game/generated_1BA1D0.c#L1378)
(func_1518F1A0) matches all 121 words and 20 relocations without guards.
The 32-byte frame is unchanged. Forming typed state and track pointers
at entry removes a redundant pointer assignment and the goto before
smoothing. IDO now loads the split target before the current value, in
retail order at words 42 and 43. The function keeps its own timer,
rate and smoothing data.

## Finding a reference

The [reference search](../../scripts/find-guard-references.py) found a
121-word span in func_1514A19C with matching registers, branches and
arithmetic after masking jump destinations, LUI constants and memory
displacements. The two records differ, including the rate track offset.
The shared instruction pattern suggested the earlier pointer setup.
No reference bytes or offsets were substituted.

Run `python3 -B scripts/find-guard-references.py` with a completed US
build. Each C slot is checked against the US code and linked symbols.
The [post-change report](5498-guard-references-20270102.csv) excludes
264 functions with length edits. Of 451 remaining guarded functions,
172 have a guard-free example spanning five or more consecutive words
and at least one guard. Each row maximizes covered guards then length.
Indices are zero-based words. The two spans covering all guard positions
are seven words for func_15160B74 and five for func_1519D454. They
are leads only. The search does not establish equivalent behavior.

## Verification

- Six tests in scripts/test_guard_references.py passed. Reintroducing
  positions 42 and 43 in memory reproduced the full reference span.
- [Live verification](../../scripts/verify-random-targets-direct.py)
  checks the raw and fitted streams against the ELF and US reference.
  All 121 words ran across 1,096 guest cases. Access fault comparisons
  covered 144 prefixes. The original dispatcher's 432 cases invoked
  this callback 108 times. SDK32 passed 4,096 cases at each of -O0,
  -O2 and -O3 and rejected eight mutations. Random providers were modeled.
- All 59 neighbors retained their words and bindings in three profiles.
  The selected and branch profiles changed only the two loads. The
  alternate -nordstore profile changed additional words in this function
  but supplies only func_151918BC. The full fitted object was identical.
- Private linking preserved the ELF, binary and normalized map. Make
  preserved the 1,454 mapped object hashes and 48 extra incremental
  paths, ELF, map, code and progress CSV. All 5,919 linked functions
  matched. The complete US ROM retained SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.

A separate screen of signed extraction, local lifetimes and loop placement
in func_15116058 did not improve its seven remaining differences.
