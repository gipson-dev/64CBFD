# 3141. Frame layer 22 checks two actor records and updates four offsets

16 December 2026 · Game · `generated_11FF10.c` · `func_150F2A60`

The zero-return stub is now a `void (s32 view)` callback. The full 139-word slot matches retail. IDO emits 137 words directly. Two checked entries exchange independent instructions at offsets `0x3C` and `0x44`. All 12 functions in this file now match their original 6,928 bytes.

## How the callback runs

`func_151749F8` selects a callback using the scene byte at offset 11. Table entry `D_8008CD04[22]` at `0x8008CD5C` contains `0x150F2A60`. The indirect call at `0x15174A50` passes the view in A0 and ignores V0. This resolves the argument ambiguity in [the earlier recovery](1502-actor-record-gate-recovery-and-private-mismatch-20261017.md).

The callback returns early if the first actor has no state or its state byte at `+0x120` is set. The local alternate source reads a word there. Retail uses an unsigned byte load, so tests set the neighboring bytes independently.

1. Look up record 250, then 249 if needed. The signed record distance uses a 160-byte stride. Stop after the first mask with bit 0 set.
2. On a hit, clean up the indexed actor if the selector is nonzero, clear the first actor's byte at `+0x1CA`, then issue the reset, sound, refresh and mode calls in order.
3. Regardless of a hit, look for actor type 14. Its field at `+0x2E4` supplies the offset, with zero for a missing actor. Reload the handle table for each of the four writes. Negation uses unsigned arithmetic so the minimum signed value wraps correctly.

## Compiler and link evidence

[Note 1505](1505-actor-record-gate-register-reuse-and-reload-control-20261017.md) recorded the opening pointer reuse and the unresolved register lifetimes. The actor field at `D_800CC2D0 + 0x31C` and the global `D_800CC5EC` name the same pointer. Using both forms restores the two retail reads without a volatile qualifier. A typed record difference and a 32-bit comparison restore the five saved registers and 64-byte frame.

The remaining swap moves the low half of the mask-table address across the counter reset. The byte load at `+0x40` stays fixed. The checked entries move the relocation with the address instruction. Neither instruction consumes the other's result. There are no added or omitted instructions. All 35 relocation sites passed ten GNU links at five placements with the actor aliases kept together.

Private Make, the independent assembly substitution, the complete prediction and production Make agree across the ELF. Of 444 changed bytes, 442 are in this function and 2 encode the updated symbol size. No symbols changed order. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes stayed fixed. The Makefile is unchanged. The guard CSV retained its timestamp so the edited source triggered one fresh compile. The subsequent dry run scheduled none.

## Behavior checks

- The raw and adjusted versions each passed 305 guest cases through the original dispatcher. Tests include both stack alignments, the original lookup and offset writer, null handles, signed deltas and table changes between calls. Four instructions on impossible division exception paths were unvisited because the divisor is 160.
- An additional 840 comparisons matched private state, including the saved stack, registers and 1,400 state-pointer reads. The 21 deliberate instruction changes caused 20 call mismatches and one invalid memory access.
- Native 32-bit C passed 256 cases each at `-O0` and `-O2` with undefined-behavior checks. The private and installed suites each passed 305 tests. The shared tools checks covered 11,407 unchanged files.
- The scoped Graphify update retains 111,145 previous node IDs and checks the indirect call plus 11 outgoing sites. Two callees, `func_15060F28` and `func_15136C3C`, still differ. Only this callback earns credit.
- The sampled host-port output still has a stub. Its use in the active build is unconfirmed. No host build, gameplay or hardware test was performed.

## Production recount

Total **5,105 / 5,527 (92.36%)**. Game **4,432 / 4,854 (91.31%)**. Init **492 / 492** and Debugger **181 / 181**. Zero address drift. All 422 remaining differences are in Game. Reaching 5,251 requires 146 more matches.

- Production ELF SHA-256 `9a894bd92acf97d014fb8d91d880e9cef21bcb694a0b351836229c90e96d8bfb`
- Private evidence ZIP SHA-256 `090ca2da8af94458bdad129315a4bb1110fb28db4867453809eb2c11815eb354`

Next inspect `func_150F4570` in `generated_121A20.c`, starting with its ten arguments and caller contracts.
