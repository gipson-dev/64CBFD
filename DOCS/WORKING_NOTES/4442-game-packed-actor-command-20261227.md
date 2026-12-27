# Packed actor command

submitPackedActorCommand (func_150721A4) now emits all 17 words and five relocations directly. The low byte of D_800D1580 is the first operand and the middle byte is the second. Extracting both into signed word locals before passing bits 16 through 23 as the command restores the IDO register lifetimes. The high byte is ignored and the slot stays zero. All nine guard rows were removed.

The US image contains the callback address at file offset 0x22B07C. No aligned direct JAL was found. The verifier enters this wrapper directly and follows its call to [func_1506160C](2635-game-actor-byte-command-direct-byte-match-20261122.md).

## Verification

Run [the verifier](../../scripts/verify-packed-actor-command.py) with `python3 -B scripts/verify-packed-actor-command.py` under WSL from the repository root.

- Fresh unpadded IDO output and relocations agree with production. Both the wrapper and the 108-word actor update agree with the retail image.
- The linked MIPS model passed 2,048 cases covering all command values, two priorities, two gate states and two stack alignments. It checked all five arguments, public memory against the actor reference and preserved registers.
- SDK32 native builds passed 65,536 cases per profile at -O0, -O2 and -O3. A helper spy checked the command and operands across every high byte. Changing the command shift, operand order or slot failed as expected.
- The private 328-function object and independently linked ELF were byte-identical. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe and unrelated pointer warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,920 guard rows cover 1,059 Game, 57 Init and one Debugger function.
