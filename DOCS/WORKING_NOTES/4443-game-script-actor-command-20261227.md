# Script actor command dispatcher

dispatchScriptActorCommand (func_150771F0) emits all 41 words and 23 relocations directly. Capturing the first two script bytes before choosing command 1 or 2 restores the retail argument loads. All nine register and scheduling guards were removed. The other path selects func_1502EA60 or func_1502EA7C. Their local declarations now agree with their definitions in generated_58F80.c, taking a byte pointer and a signed word. Both store the low byte at actor offset 0xA6.

The US image contains the callback pointer at file offset 0x22B378. No aligned direct JAL was found. The tests enter the callback directly.

## Verification

Run [the verifier](../../scripts/verify-script-actor-command.py) with `python3 -B scripts/verify-script-actor-command.py` under WSL from the repository root.

- Fresh unpadded IDO output and relocations agree with production. The dispatcher and all three helper bodies match the retail image.
- The linked MIPS model passed 4,096 cases with the actual helpers. It checked the selected call and arguments, public memory and preserved registers across four paths, all first operand values, two priorities and two stack alignments.
- SDK32 native builds passed 65,536 cases per profile at -O0, -O2 and -O3. Helper spies checked every mode and selector pair. Reversing the command, swapping the operands or routing both alternate paths to one helper failed as expected.
- The private 211-function object and independently linked ELF were byte-identical. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe and unrelated pointer warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,911 guard rows cover 1,058 Game, 57 Init and one Debugger function.
