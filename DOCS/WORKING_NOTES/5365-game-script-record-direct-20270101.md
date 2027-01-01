# Direct script record update

[updateScriptRecord](../../conker/src/game/script_record_update.c#L19)
(func_1509E900) now emits all 285 words and nine bindings directly, with
the compiler-local jump table bound to jtbl_8009F3F0_game. An IDO-only
label before command 3 writes the fixed-point X coordinate gives the
scheduler a block boundary. IDO places the scale load in the sentinel
branch delay slot and shares the next argument fetch. The label emits
no jump. The 64-byte frame, command semantics and native C path are unchanged.

This removes the last three guards at +0x150, +0x160 and +0x164 from
[Note 4420](4420-game-script-record-switches-20261226.md). Both type-3
script record switches now match without guards.

## Search and tests

At 86ca4caf9 the statement-boundary screen tested 3,041 positions in
126 functions with matching control scores. Five batches failed to
compile, four controls had different scores, and one definition was
ambiguous. Of the scored trials, only this handler improved. The
standalone label and a folded jump both matched. An empty statement,
an empty block and a repeated scale assignment retained the differences.

The [switch verifier](../../scripts/verify-game-script-record-switches.py)
and tools c5d3a241 require zero update guards. Two private negative checks
each added a ledger row to one handler and were rejected. The fresh IDO
checks covered both functions, all 36 jump-table entries and their linked
destinations. All six linked, guest and native tests passed, including
552 update and 352 query interpreter cases and native builds at -O0,
-O2 and -O3. Helpers are modeled. Gameplay was not exercised.

The 17-function object, private ELF and code image matched their baselines.
Targeted production Make retained all 1,475 object hashes, ELF, map, code
binary and progress CSV. The recount found 5,919 linked matches. The
67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
Private evidence is in conker/build/asm-5370-private.

Guard-free C reaches 5,162 / 5,919 (87.21%). Game has 4,533 guard-free
functions and 60,575 guard rows. The US ledger has 66,921 rows, including
64,180 modifying rows and 2,741 check-only rows.
