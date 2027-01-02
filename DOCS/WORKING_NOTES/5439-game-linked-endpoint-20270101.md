# Linked endpoint comparison

Starting from 58f86b129, handleLinkedEndpointEvent (func_151B70B4)
now emits the retail second endpoint comparison at +0x74. Only word
29 of 36 changed in raw code. The XOR is zero exactly when the two
IDs match. The old ID is dead at that point. First-match priority and
the order of endpoint stores and key reads remain intact even when
the packet overlaps the link.

Two guards remain. Retail loads the original endpoint into a3 and
copies it into v1 at +0x20. IDO still chooses the reverse at +0x18
and +0x20. Changing signedness, declaration order, copy placement and
optimizer options left at least two differences.

## Verification

Run python3 -B scripts/verify-linked-endpoint-event.py. The verifier
checks the dispatch entry and the 144-byte slot against the retail ROM.
Retail MIPS, raw MIPS and each of the three native profiles passed
12,288 cases across six layouts. Four negative controls failed as
expected, including replacement of XOR by OR. Hardware was not tested.

The private object, ELF and binary matched production. Targeted Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

A separate comparison screen for func_1507E7E4 left five differences.
No changes were made to that routine.
