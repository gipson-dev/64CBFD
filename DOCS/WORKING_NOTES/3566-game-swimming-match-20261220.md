# Swimming update

The retail actor dispatcher `func_1504CB98` calls `func_1504B0FC` at 0x1504E180 and 0x1504EF50. Each passes the actor in a0 and a floating-point scale through a1. The update returns movement speed in f0.

## Recovery

The disabled draft treated the pitch adjustment at actor offset 0xBC as an unsigned integer. It is now a float named `swimPitchDelta`. The update uses the newly increased buoyancy immediately, tests the signed control byte at state offset 0x22 and divides the full signed turn adjustment before narrowing it. The air timer covers warning sounds, resurfacing, repeated damage and drowning.

IDO emits 515 of 591 words at their final positions with a 120-byte frame. The independent schedule reassigns integer and floating-point registers, moves the actor argument setup past the missing-water check, adjusts the exit branch and reorders independent operations. The 76 checked adjustments reproduce all 2,364 bytes.

## Pitch on entry

Both callers test for a nonzero water state. The retail routine initializes the target pitch only in state 1. With other states the previous contents at frame offset 112 can affect movement. The GCC and Clang path initializes that slot from current pitch so native behavior is deterministic. This is a host policy, with no claim that retail always supplies that stack value.

## Verification

Run `python3 -B -m unittest tools.tests.test_game_swimming_1504b0fc` with the US image, production ELF, IDO, Unicorn and 32-bit GCC. In 1,024 controlled cases the raw and retail MIPS traces agreed under two initial stack values. Changing the initial pitch affected 150 cases confined to states 0 and 100. With the current pitch as seed, native -O0 and -O2 matched the 76,808-byte guest trace. Mutating the damage interval, pitch scale or buoyancy increment broke the comparison. The tests use stand-ins for external helpers. Live gameplay and indirect reachability remain untested. The separate PC port still has an empty generated wrapper.

The independent prediction, isolated Make and production ELF agree at SHA-256 `c1d0ea6ed50bac848e3c4e153018a90b4d7577dc1e3a9faf33153e781998c2ba`. The 57 neighboring functions, all 5,922 other linked bodies and 189,088 protected bytes were unchanged. The shared header triggered 30 compiler invocations for 27 objects. Of the 1,455 linked objects, 1,453 stayed identical. Apart from the swimming owner, only the debugger object's .mdebug section changed. Its text, relocations and symbol table stayed identical. The production map changed only in the discarded .mdebug size, which grew by eight bytes. The metadata now records swimPitchDelta in place of padBC.
