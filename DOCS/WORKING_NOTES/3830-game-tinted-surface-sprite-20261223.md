# Tinted surface sprite emission - 2026-12-23

Recovered func_150E7FEC in generated_113D60.c. The signed halfword lifetime uses -1 for a 300-tick default. Other values gain 20 ticks. The enable byte sets flag 0x400, mode 3 and mask 255. The alternate texture byte selects between 0x480001 and 0x480002. Hosts copy three coordinates from the caller's position and explicitly sequence the three random draws for rotation and variant.

Nine US calls from eight functions use the recovered ABI. Seven translation units now share its declaration. No aligned function pointer was found in the US image.

| Caller | JAL |
| --- | --- |
| func_150D85AC | 0x150D86D4 |
| func_150E0870 | 0x150E0A18 |
| func_150FD514 | 0x150FD8B4 |
| func_15103E40 | 0x15103F94 |
| func_151BBFBC | 0x151BC05C |
| func_151C0360 | 0x151C0400 |
| func_151C899C | 0x151C8D8C and 0x151C8E0C |
| func_151C9740 | 0x151C98B4 |

- IDO matched all 111 words and four call relocations directly, with a 136-byte frame. All eight padded objects matched the baseline. The guard count remains 93,710.
- Guest execution through the nine call instructions and delay slots passed 2,880 cases per image for retail, raw and padded code with stubbed random draws and factory. Native 32-bit C passed at -O0 and -O2 with four effective mutation controls each.
- Seven caller tests passed. Both frozen and live ground explosion callers passed 377 cases and nine controls each at -O0, -O2 and -O3. Tools commit f58f76cb updates the three live test stubs.
- Production Make rebuilt eight units. All 1,475 objects, ELF, map, binaries and 189,088 protected bytes stayed identical. All 5,779 C functions match without address drift. Independent US ROM verification passed all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- All 541 original slots verified. The 272 assembly entries span 225,936 bytes with 134 Game frames left for review. No gameplay or PC port test was run.
