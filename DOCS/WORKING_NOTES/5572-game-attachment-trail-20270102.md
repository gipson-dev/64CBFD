# Attachment trail register and stack recovery

In func_151C6A28, state holds the actor's matrix base until the side offset
is applied. The later record lookup overwrites it before the effect state
is read. This separates the base from the adjusted matrix pointer. Declaring
the 100-byte trail copy only during submission also restores its original
stack location. See [Note 3352](3352-game-attachment-trail-update-guarded-match-20261219.md).

All eleven register guards and both stack guards are gone. The two remaining
rows exchange the direction Z store and the context load at +0x118 and
+0x120 around the call to func_151D3F14. The raw routine now matches 208
of 210 words, with a 304-byte frame. No new guarded offsets were added.
The new verifier (python3 -B scripts/verify-attachment-trail.py under WSL)
checks the exact swap, 22 bindings including the owner's 1.1f literal,
the linked slot, the complete 136-byte caller and its call at +0x34.

The private Note 3352 replay used the current helper signatures and the
projectile trail header. Retail, raw and fitted guest runs agreed on 2,048
inputs including 851 emissions. The native i386 build matched all records
at -O0, -O2 and -O3. Scale, direction, notification and enable-offset
mutations failed at -O2. Helpers were simulated. No gameplay is claimed.
These private traces are separate from the committed object verifier.

The other seven owner functions, fitted object, private ELF and binary
were unchanged. Production retained 1,502 object hashes, ELF, binary,
map and progress CSV. All 5,919 linked functions and the US ROM matched.
Game uses 59,482 guard rows and the ledger uses 64,742. The callback
remains guarded.

Earlier exploratory trials found no removable rows from expression line
splits in 197 compiled groups or switching debug settings across 271
profiles. The separate func_15189A00 countdown trials retained at least
three differences. No diagnostic compiler option was installed.
