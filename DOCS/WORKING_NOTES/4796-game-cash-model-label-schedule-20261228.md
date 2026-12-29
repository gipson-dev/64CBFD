# Game cash model and label schedule

[createCashModelAndLabel](../../conker/src/game/generated_203E20.c#L181) (func_151D6BFC) constructs an 88-byte model descriptor and a four-byte text word followed by a 16-byte payload. The direct call at 0x150997E8 passes channel 255 and owner 1. The model call can change both the identity and the label word, so the second reads remain after that call.

Separating the status amount and the low 32 bits of the product restores the 168-byte frame, up from 160. Initializing the model fields in record order recovers the retail stores. The unsigned product and signed division now compile directly. All 84 former guard sites were reviewed against fresh IDO output. Nine rows remain.

- Two pairs of independent instructions exchange order at +0x15C and +0x168, including the text word address binding.
- Four branches skip over the extra retail instruction. Their displacements increase by one word.
- The row at +0x1FC retains the quotient store and inserts a NOP after it. The raw body has 152 words and the fitted slot has 153.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-cash-model-label.py` from the repository root in the WSL build environment. The [verifier](../../scripts/verify-cash-model-label.py) independently reconstructs the schedule, checks all nine relocation sites and every guard, and compares the linked slot and caller window with retail. With the [Note 2955](2955-game-cash-label-constructor-match-20261209.md) provider fixtures available, add `--providers` to exercise the guest and native harnesses.

All 132 guest cases matched retail without translating stack pointers. They covered all 153 instructions. Native C passed the same 132 cases per profile at -O0, -O2 and -O3 with the frozen provider sources. The adjacent dual-effect test passed and 855 native names are distinct. Live gameplay was not tested.

The private fitted object and independent ELF were byte-identical to baseline. Production preserved all 1,475 object hashes, 20,292 symbols, the ELF, map, binary and progress CSV. All 5,919 linked functions match without drift. The assembly audit retained 132 entries. The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.
