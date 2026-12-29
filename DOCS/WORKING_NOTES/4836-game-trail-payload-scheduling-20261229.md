# Game trail payload scheduling

[createTableDrivenTrailEffect](../../conker/src/game_2062D0.c#L737) (func_151DA6F8) now emits 139 of 144 words and all ten relocation sites directly. The selector store precedes the two float stores. Qualifying the packet fields and the by-value fade parameter as volatile keeps those stores ahead of the fade read. The union exposes the same 12 bytes for the successful allocation copy without discarding qualifiers. The local forward declaration follows the definition. The caller ABI and 208-byte frame are unchanged.

Removed 24 scheduling guards at words 82 through 104 and 106. The five guards at +0x208 through +0x218 still handle the allocator result, null check and copy setup. Alternate result bindings and combined assignment tests did not recover the remaining sequence.

## Verification

Run `python3 -B scripts/verify-trail-constructor-scheduling.py` under WSL with tools commit 5e262209. The [verifier](../../scripts/verify-trail-constructor-scheduling.py) checks the raw and fitted objects, linked slot and retail code. The 1,040 guest cases covered all 144 words. Another 128 paired cases exercised the full 70-word callee and 11-word copy routine with a bounded allocator. Packet padding equality and live gameplay remain untested.

The historical fixture and the new constructor each rejected 12 mutations, including a shortened payload copy. The current native tests passed 4,096 cases per profile at -O0, -O2 and -O3.

The independently fitted 62-function object and linked ELF matched the baseline. Production Make preserved the plan, all 1,475 object hashes, ELF, map, extracted binary and progress. The assembly inventory passed. All 5,919 converted functions match with zero drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The Debugger float display regression passed 6,144 cases per stream. Both partial guard removals still failed their respective controls.
