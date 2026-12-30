# Direct script command dispatch

[dispatchScriptCommand](../../conker/src/game/generated_CB3D0.c#L58)
(`func_1509DFC4`) now matches all 262 instructions and 54 relocation sites
directly. [Note 3384](3384-game-script-command-dispatch-guarded-match-20261219.md)
records the original recovery and the void-helper convention for commands
10 and 11. Those commands still leave v0 untouched on IDO and return zero
in native C.

Commands 25 and 26 each declare their own constant for the 16.16 conversion.
With one function-wide variable IDO scheduled the loads first and emitted
260 words. The narrower scopes restore both scale loads and their delay
instructions, which also restores the branch distances. The existing
`jtbl_8009F304` binding handles the command table without word patches.

Make checks all 27 command targets and 22 neighboring query targets,
including their relocations. In a private negative test, changing each
command target by four bytes in turn failed all 27 checks as expected.

Run `python3 -B scripts/verify-script-command.py` after building the US version.
It checks the type 14 callback at 0x8008850C and the linked table and body.
The 404 guest cases reached every instruction. The same 404 cases passed
native 32-bit builds at -O0, -O2 and -O3. The harness rejected a wrong
conversion scale and a swapped helper. Helper calls were simulated.

The three neighboring functions retained their raw compiler output. The
production rebuild preserved all 1,475 object hashes, ELF, map, binary
and progress CSV. All 5,919 converted functions matched without drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
