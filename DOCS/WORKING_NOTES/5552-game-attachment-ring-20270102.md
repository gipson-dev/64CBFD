# Attachment ring coordinate registers

The two script callers select joint 13 or 17 on a live actor. In
`func_150C1260` (`emitAttachmentRing`), the attachment helper writes a
three-float array. Named axes over the same storage let IDO allocate
the retail floating-point registers for the X and Z offsets.

Only words 167, 169, 175 and 176 changed in the compact text. All 26
relocations were preserved. Words 24, 26 and 27 still need guards for
the model pointer and null exit. This remains a guarded function.

The private link and production build preserved the fitted object,
ELF and binary. All 1,502 tracked object hashes were unchanged.
The guest replay exercised 252 of 254 words over 320 fixtures, covering
both callers and ring sizes 5 through 12. Native replay passed the same
fixtures at -O0, -O2 and -O3 and rejected six mutations. The tests model
helper calls and do not establish live gameplay behavior.

All 5,919 converted functions still match after linking. Guard rows
fell from 64,808 to 64,804. The direct count remains 5,230.
