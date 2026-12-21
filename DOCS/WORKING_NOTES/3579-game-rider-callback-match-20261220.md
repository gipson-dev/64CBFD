# Rider movement and sound callback

## Behavior and ABI

The US ROM contains a single aligned pointer to `func_150D7928` at 0x22AB54 among Game callback addresses. There is no direct JAL. The callback takes the actor in a0 and has no common return value. It follows the selected player while attached, copying nine surface samples and turning by one third of a signed, wrapped yaw delta. The exposed yaw and direction retain the previous heading for this tick. On detachment the callback restores the saved field and either runs the mode-4 interaction or checks both player slots.

For type 0x7F the player timer at +0xAA is set to 70 only in control mode 2. The initial draft wrote it in every mode. Comparing unpatched MIPS against retail caught the error in case 2. Type 0x48 has a separate height path for subtype 0x7A. Other types handle airtime, rotation, rider lift and audio volume capped at 18,000.

## Verification

IDO generated 606 words with a 136-byte frame. The 79 expected-word guards reassign temporary registers, reschedule the actor argument and global address, and place the angle store before a branch with a new nop in its delay slot. The resulting 607 words match retail, followed by three existing zero words. The 2,440-byte slot at ROM 0x104DD8 has SHA-256 `58494ea86f56bcec4999535d555391dcbadfea65b34a464b83688172235d3151`.

Tools commit `4f05e540` derives the ledger from the compact object. Run `python3 -B -m unittest tools.tests.test_game_rider_150d7928` from the built checkout with Unicorn and 32-bit GCC. All 512 cases compare the unpatched IDO body and native C at -O0 and -O2 with retail, including all 15 helper interfaces and three actor records. Suppressing the final callback fails the comparison. Helpers are controlled doubles. Gameplay and audio playback remain untested.

The independent image prediction, isolated Make and production ELF agree at `faff448003a0b81fd56f8ca5345ace73cdd060b786facbf2aa05a7be2e92a2ee`. Six neighbors, 5,922 other functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. Fifteen symbol metadata positions moved. The recount reports 5,467 / 5,511 with zero address drift and 44 Game differences.
