# Actor-linked effect allocation - 2026-12-22

The Game image has 16 direct calls to func_15102B38 across 16 callers, including assembly routines func_15070300 and func_151C0698. Caller declarations vary in pointer and integer spelling. They remain unchanged. The definition uses the retail argument loads and the existing struct127, struct17 and vertex layouts. Scale is copied as a two-float record.

A null actor skips both effects. On a valid actor the routine requests 48 extra bytes for a link containing the actor identity and joint matrix offset. Only successful allocation copies the link at +0x110. The point particle call to func_15103254 still occurs on allocation failure.

Ordering the descriptor fields before the actor, identity and matrix offset produced all 134 words and eight relocation bindings directly with no guards. Retail, raw and padded versions passed 192 guest cases each with controlled random, allocation and submission calls. Native 32-bit builds at -O0 and -O2 passed 65,536 cases each and rejected changes to the matrix stride, particle alpha and request code.

The frozen 541-slot inventory has 289 assembly entries covering 241,556 bytes with 154 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,762 converted functions matched with zero address drift. Of these, 4,028 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
