# 3229 - Elevated contact effects

Selector 14 at owner offset 0x73 resolves through `D_80089934[14]` at 0x8008996C. The dispatch at 0x151339B0 in `func_15133894` is present in production. The earlier dispatch at 0x1513300C was checked against retail only because `func_15132DDC` remains unfinished.

The random draw must be strictly below the threshold at owner offset 0x170. Equality takes the fallback path, forwarding all six arguments and returning the result from `func_15133B98`. The effect path uses the owner's X and Z coordinates and the contact height plus 20. The first packet uses bit 0x800 of the owner flags and a single resource and size. The second emits kind 108. This path returns zero.

## Verification

- IDO produced 215 instructions in a 280-byte frame with 22 relocations and no guards. Three zero words complete the 218-word slot. Five link layouts agreed with independently assembled retail code. All nine neighboring functions retained their code and relocations.
- Across 128 cases the MIPS replay exercised both dispatch windows and all 215 instructions in retail, compact, padded and linked code. The four helper bodies were simulated and their slots independently compared to retail. Checks covered the initialized packet fields, local pointers, forwarded arguments and return values.
- Native 32-bit C passed at -O0, -O2 and -O3 and detected six mutations. The sibling port already contains generated implementations. No port changes or gameplay tests were made.
- Private and production Make agreed with the prediction across 1,455 objects. The other 5,947 function bodies and 189,088 protected bytes stayed unchanged. Production ELF SHA-256 is `7f841b92ba9d57d197c209818b798545f487fd60108fc55ef7a4a0f4bd01694c`.

The recount gives 5,193 / 5,527 overall (93.96%) and 4,520 / 4,854 Game (93.12%). Another 58 matches reach 5,251.
