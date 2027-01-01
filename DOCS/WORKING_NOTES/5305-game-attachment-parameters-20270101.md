# Game attachment parameter scheduling

[createPairedActorAttachments](../../conker/src/game/generated_1E73B0.c#L1524)
and [createLinkedAttachmentPairs](../../conker/src/game/generated_126F60.c#L140)
share the primary attachment setup. An IDO-only label after color byte
zero keeps it with the header stores. Assigning parameters in index
order then recovers the remainder of the parameter stores, including
the direct instructions from Notes 4901 and 4902.

Each routine recovers 15 direct words and adds seven guards for a net
reduction of eight. Slot 64 now emits 255 of 345 words directly and
slot 77 emits 287 of 386. The D_800A5480 relocation pair moves in
both raw streams. The primary objects retain 41 and 45 relocations,
respectively. Their 54 and 16 neighboring functions are unchanged.

[The regression](../../scripts/verify-paired-attachment-stores.py)
checks the recovered positions, guard words, relocation metadata and
linked retail slots. Private replay tested retail, raw and fitted
streams with 256 cases each for slot 64 and 65 direct plus 17 caller
cases each for slot 77. Native tests used modeled factories.
No live gameplay test ran.

Production checks in conker/build/asm-5311-private compare 1,475
objects, ELF, binary, map and progress against 70bb73fba.
The US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
