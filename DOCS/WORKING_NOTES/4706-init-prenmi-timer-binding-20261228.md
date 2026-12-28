# Init pre-NMI timer binding - 2026-12-28

[runPreNmiShutdownThread](../../conker/src/init_50A0.c#L56) (func_100052A0) keeps the function-local static timestamp from [Note 644](644-init-prenmi-shutdown-thread-match-20261001.md). External storage shortened IDO output to 171 words and added a saved register. Explicit zero initialization of D_8003B260 instead moves that object to the compact data section, leaving the timer at BSS offset zero. The retail link still supplies both addresses. The message type and PI manager thread argument now follow the SDK interface.

[Tools d6015d49](https://github.com/gipson-dev/64CBFD-Tools/commit/d6015d49c27b127991dc43856d91732609e09a30) exposes the existing BSS section binding for ordinary C objects. Only init_50A0 selects D_8003BC20. The 19 timer relocations keep their compiler addends, including +4 for the low word. The raw and fitted instruction bytes agree across 178 words. Two trailing alignment words complete the 180-word slot. All 26 focused padder tests passed.

[Verification](../../scripts/verify-prenmi-timer.py) checks the owner, thread registration, both wait thresholds, all motor masks, message gates and timer rollover. There are 256 guest cases and 256 native cases per optimization level with modeled OS helpers. The guest stops at the permanent park loop. The native harness exits at cache writeback and detects a shortened wait and a missed fourth motor. These checks do not exercise real N64 hardware.

Compared with 444989913 only init_50A0.c.o changed among 1,475 production objects. Both links preserved the ELF including 20,292 symbols. The map, binary and progress CSV stayed identical. The assembly inventory retains 132 entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
