# Attachment ring direct match

Following [5552](5552-game-attachment-ring-20270102.md), the remaining
three guards in `emitAttachmentRing` (`func_150C1260`) are gone.
Converting the tested pointer through the 32-bit address type at the
attachment call lets IDO keep it in v1 and move it to a0 in the branch
delay slot. The 64-bit path passes the pointer directly to avoid narrowing.

The compact text changed only at words 24, 26 and 27. All 254 words
now match directly with 26 relocations preserved. The final eight bytes
are slot alignment. The regression test recompiles the owner using its
Make profile, checks the literal pool and resolves its section reference
before comparing the relocation lists.

The private and production links preserved the ELF and binary. All 1,502
tracked object hashes were unchanged. Both script callers were replayed
over 320 cases covering 252 words and ring sizes 5 through 12. The native
32-bit fixture passed at -O0, -O2 and -O3 and rejected six mutations.
These tests do not cover live gameplay or 64-bit runtime behavior.

Game now has 4,596 direct matches. Overall 5,231 of 5,919 are direct,
688 functions retain guards and 64,801 guard rows remain.
