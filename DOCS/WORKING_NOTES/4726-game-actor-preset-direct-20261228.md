# Game actor preset direct match - 2026-12-28

[createActorPresetEffect](../../conker/src/game/generated_1C2C60.c#L592) (func_15196438) now matches all 196 words and 12 relocations directly. The eight register and scheduling corrections from [Note 2655](2655-game-actor-preset-constructor-guarded-byte-match-20261123.md) are gone.

The existing C transforms two attachment points and passes the channel as a promoted byte. IDO -Wo,-noprecolor reproduces the retail payload and selector registers and the outgoing argument schedule. Make selects this compilation only for the constructor. The default owner still supplies the checked constant pool and func_15195868 keeps its separate scan profile.

Run python3 -B scripts/verify-game-actor-preset.py from the repository root. It checks the default text and function hashes, compiles the selected profile independently, rejects any remaining guards and compares the linked bytes with US ROM 0x1C38E8 through 0x1C3BF8 exclusive. All 554 guest cases and eight alias cases agreed on full execution state. The suite also passed 140 caller cases, 1,387 access prefixes, 554 native cases per profile at -O0, -O2 and -O3, and ten negative controls. The adjacent effect ring suite also passed 604 guest cases, four alias cases, 76 caller cases and 312 fault prefixes. The name audit verified 802 symbols.

Against dc7ab4e4c, only this owner's Make commands changed. Independent and production links preserved all 1,475 fitted objects, ELF with 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift and 132 assembly entries remain. The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
