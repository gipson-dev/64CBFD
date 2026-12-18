# 3230 - Scene strip setup

The call at 0x1500E55C in `func_1500E470` uses byte 0xA from the current scene and table `D_80082D90`. Slot 11 at 0x80082DBC selects `func_1500FA64`.

Each descriptor includes two endpoints, a strip ID, an absolute Y distance and a zero flag. Retail copies the fourth endpoint pair but overwrites it with the fifth before calling `func_151ACBD4`. The four submitted IDs are 1, 2, 3 and 5. Five calls to `func_1500F9D0` follow. The final eight stores widen unsigned bytes to floats. The first three bytes are at the address of `D_800DCD20` itself despite the pointer declaration in the shared header.

## Verification

- IDO produced 242 instructions in a 72-byte frame with 43 relocations and no guards. A zero alignment word completes the 243-word slot. Five link layouts agreed with independently assembled retail code. The adjacent spawn helper retained identical compact and padded code and relocations.
- The caller, two helpers, dispatch pointer and 120 endpoint bytes match retail. Across 128 cases the MIPS replay checked the selector lookup, initialized descriptor fields, spawn arguments and ordered writes with simulated helpers. The replay covered 217 instructions across retail, compact, padded and linked code. The remaining 25 instructions are unsigned conversion corrections skipped by nonnegative byte loads.
- Native 32-bit C passed at -O0, -O2 and -O3 and caught six mutations. The harness modeled the first color as three bytes. The sibling port already has a generated implementation. No port changes or gameplay tests were made.
- Private and production Make agreed with the prediction across 1,455 objects. The other 5,947 function bodies and 189,088 protected bytes stayed unchanged. Production ELF SHA-256 is `077788cc3e64e448c7a9666b4d41f84c7e99be8a6c3c2884c95d3ee0d1fc27e7`.

The recount gives 5,194 / 5,527 overall (93.98%) and 4,521 / 4,854 Game (93.14%). Another 57 matches reach 5,251.
