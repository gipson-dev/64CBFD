# 3245 - Attachment emitter

Recovered `func_1518F8E0` in `generated_1BA1D0.c`. The calls at 0x1518F808 and 0x1518F8C8 pass the owner. The emitter consumes one count while the balance exceeds 1. A balance of 1 emits nothing and 2.5 permits two attempts. A missing matrix bank, disabled actor nibble or reached limit still consumes the pending attempts.

The emitter selects a 16-byte point from the group tables initialized by `func_151D2AB0`, draws two size components, transforms the position, then draws opacity and tag. The call at 0x1518FACC resolves the outstanding effect constructor caller from Note 3243. Only a successful allocation draws the timer and registers a 36-byte descriptor through `func_151D2BA4`.

## Verification

- All 201 words match directly with a 232-byte frame and 15 relocations. Five pairs of links agreed. No emitter guards were added. Correcting the return type to void changed the input register in three existing guards for `func_1518F7C4`. Their outputs stayed fixed. Both callers and all 60 owner neighbors match their prior bytes.
- Corrected the descriptor and position pointer types in `game_1FFF60.c`. The padded provider object remained byte-identical.
- The 128 guest cases compared retail, compact, padded and linked code through the caller sites with modeled helpers. They exercised 198 instructions. Three divide-by-zero traps were outside the tested valid ranges. The 32-bit native harness passed at -O0, -O2 and -O3 and detected six mutations.
- Private and production Make agreed with the predicted ELF across 1,455 objects. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `dfb45b089646d1d49459e217bb9ba87d598372ebbe22444ce54afff5c279d7cd`.
- The sibling port already registers the 0x324-byte slot. No port changes, gameplay tests or hardware tests were made.

The recount gives 5,209 / 5,527 overall (94.25%) and 4,536 / 4,854 Game (93.45%). Another 42 matches reach 5,251.
