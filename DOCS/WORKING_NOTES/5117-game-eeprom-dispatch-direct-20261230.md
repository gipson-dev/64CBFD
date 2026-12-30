# Direct EEPROM request dispatch

[dispatchEepromRequest](../../conker/src/game/generated_48FD0.c#L265)
(`func_1501C57C`) now emits all 106 instructions and 42 relocation sites
under the existing IDO -O2 -g3 profile. [Note 2737](2737-game-eeprom-request-dispatcher-guarded-byte-match-20261127.md)
describes the request and buffer ownership rules.

The fallback for unsupported EEPROM types uses two conditional calls for
requests 1 and 4. Keeping a separate exit after clearing the request lets
IDO schedule the return-address restore in the branch delay slot. This
eliminates 12 instruction guards. Both seven-entry switches share a pool
starting at `jtbl_80096964`. The second switch uses the compiler's 28-byte
addend, eliminating four relocation guards. Make verifies all 14 targets
against the US table at binary offset 0x23B424.

Run `python3 -B scripts/verify-eeprom-request.py` after the US build.
The check compares unpadded and fitted code and bindings, the linked slot,
the caller window and the retained tables. It exercises 10,752 guest cases
and 557,056 native cases per profile at -O0, -O2 and -O3. Controls change
the fallback handler and the buffer release offset. These tests use simulated
providers and do not write to a save device.

The other seven functions retained their raw compiler output. The only
production object change among 1,475 objects was generated_48FD0.c.o.
Its fitted code differs at one load addend and the corresponding relocation
pair. The ELF, map, binary and progress CSV stayed identical. All 5,919
converted functions matched with zero drift. The full 67,108,864-byte US
ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
