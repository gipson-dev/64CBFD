# Init released-node recycler matches directly

[recycleReleasedResourceNodes](../../conker/src/init_8F90.c#L1018)
(`func_1000A348`) now emits all 51 words and both relocation sites
directly from C. This removes the eight guards left by
[Note 4802](4802-init-recycler-registers-20261228.md).

The recycler still loads the free head's successor again after setting
the recycled node's links. Only the successor backlink is conditional.
The common store publishes the recycled node through insertAfter, which
holds the original free head. IDO folds the finishSplice boundary and
places the null-successor store in the branch delay slot. The existing
pointer mask remains confined to the IDO build. This source shape is a
compiler match, without a claim about the original author's spelling.

[The regression check](../../scripts/verify-released-node-recycler.py)
requires an empty guard list for this symbol and compares the raw object
and both relocations with the fitted object. It binds the 204 bytes and
checks them against the original US code. The sole direct call at
0x1000A320 exercised 4,092 MIPS cases. Native SDK32 tests covered 1,364
cases at each of -O0, -O2 and -O3. They rejected changes to the release
condition, the successor backlink and the released value.

Both compile profiles preserved all 14 neighboring routines. The private
object and relink reproduced the production object, ELF and binary.
The targeted Make rebuild retained all 1,475 baseline object hashes,
the ELF, map, extracted code and progress.csv. All 5,919 linked functions
match. The 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. The prior clean-build audit
is recorded separately in [Note 5347](5347-us-clean-build-audit-20270101.md).

Init now has 448 of 492 guard-free functions with 6,346 guards across 44
functions. Overall, 5,153 of 5,919 are guard-free with 67,140 rows across
766 functions. Another 175 direct matches reach 90% at this denominator.
