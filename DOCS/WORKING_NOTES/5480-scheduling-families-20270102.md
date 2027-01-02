# Game and Init instruction order audit

At e01caf964, 39 functions covering 265 guard rows preserve the multiset
of instruction words paired with their relocation strings while changing
their order. The [inventory](5480-scheduling-families-20270102.csv) excludes
insertions, omissions and unchanged sequences. It treats missing and dash
bindings as empty. For each function, sort rows by offset and match each
target pair to the first unused identical source pair. The recorded indices
are zero-based. Replaying them recovered all 265 target words and bindings.

The grouping key uses relative byte offsets, permutation and the top six
bits of each source word. The 38 groups have only one repeated pattern.
The two text fades func_150D01A0 and func_150D0534 both move three color
arguments around a descriptor load, addition and spill. Testing 36 argument
and descriptor expressions in each left six differences at best. A shared
opcode pattern is a screening hint. It does not prove that reordering is safe.

Other IDO screens compared raw words and bindings with the guarded control.
Trials include diagnostic forms unsuitable for production.

- func_150A7CB0 needs the identity store before the return and a zero store
  in the delay slot. Of 217 volatile store combinations and 135 constant
  lifetime variants, none retained the initial constant setup and matched
  the final stores. The fully volatile form missed 13 words at best across
  22 profiles. The compiler listing mode crashed in ugen, so the stage
  responsible remains undetermined. Comparisons used compiled objects.
- func_151904BC needs the callback high half before the key and pointer.
  The branch profile retained three differences at best over 240 argument
  variants. Another 612 explicit callback variants missed at least five.
  MIPS I disrupted the branch sequence. MIPS III did not improve it.

The scale test passed 10 linked call windows, 512 raw and 512 fitted MIPS
cases and 512 native cases per optimization. Resource cleanup passed 128
cases per MIPS stream and 64 per native profile. No production files or
matching counts changed. Prioritize the remaining distinct patterns over
repeating a generic argument-order search on the text pair.
