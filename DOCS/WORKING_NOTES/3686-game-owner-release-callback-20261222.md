# Owner release callback - 2026-12-22

## Game slice 1F4650

The pointer at ROM 0x2343C8 (VA 0x8008F908) selects func_151CBB6C. There is no direct JAL. Two dispatchers can reach this word. func_151A5130 indexes D_8008F900 with byte 0x14 of its second argument. Index 2 selects this callback. func_151A55D4 indexes D_8008F904 with byte 0x19 of its first argument. Index 1 selects the same callback. These controlled routes demonstrate the N64 register contract. Whether both indices occur in gameplay remains unverified.

Event 0x21 compares the pointer at resource offset 0x20 to the first pointer in the event record. Event zero compares it to the pointer at offset 0x318 in the referenced actor. Only equality triggers func_1516972C. All other event bytes return without following either pointer. Naming the intermediate actor in the second path recovers the retail register allocation.

## Verification

All 29 words and both call relocations matched without guards. The padded object matched the previous object. Each real dispatcher ran 12,288 MIPS cases with controlled release, covering every low byte, four upper-bit patterns, matching and unrelated pointers, aliases and null links. The second dispatcher also skipped its null entry. The callback tests stop at the release call. Two native 32-bit builds passed 131,072 calls and rejected 16 mutations.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. The linked recount reached 5,621/5,621 exact with no drift. The 67,108,864-byte US image matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host port or gameplay test was run.
