# Owner event dispatcher

dispatchOwnerEvent (func_150F15F8) now matches 29 of 35 words directly, up from 26 in [Note 576](576-game-owner-event-dispatcher-match-20260930.md). Loading the owner's word into a local before reloading the pointer for the identity byte recovers the instructions at offsets 0x28, 0x34 and 0x40. Six register guards remain. Both call relocations match. A private exact variant read a volatile pointer through an unqualified lvalue and was rejected.

The US image contains the callback address at file offset 0x22F480. No aligned direct JAL was found. Event 0x43 removes the object if the word or identity byte matches. Other events forward the owner, event, addresses of the two fields and object. The tests enter the callback directly and model the two callees.

## Verification

Run [the verifier](../../scripts/verify-owner-event.py) with `python3 -B scripts/verify-owner-event.py` under WSL from the repository root.

- Retail and unpatched IDO with the two call relocations bound each passed 1,024 MIPS cases covering all event codes and four match combinations. Checks include the stack argument, stack restoration, inaccessible owners on forwarded events and an unmapped identity byte on a word match.
- An initial Unicorn read hook caused duplicate execution of the stack adjustment on a taken branch-likely. The final harness uses unmapped pages without the read hook. It checks short-circuit behavior without counting reads.
- SDK32 native builds passed 1,024 cases each at -O0, -O2 and -O3. The tests detected three changes to the event code, comparison logic and forwarded address.
- The private 44-function object and independently linked ELF were byte-identical. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,929 guard rows cover 1,060 Game, 57 Init and one Debugger function.
