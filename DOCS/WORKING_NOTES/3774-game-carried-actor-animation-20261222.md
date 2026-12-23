# Carried actor animation - 2026-12-22

func_15064A14 selects a clip using the one-based owner slot in actor->unk65. The sole Game call at 0x1504C19C in func_1504C0E8 requires a nonzero slot and a non-stunned actor. The helper assumes a valid owner and does not check the upper bound.

| Owner id | Selection |
| --- | --- |
| 0x0C | 91 for owner clip 12, 92 for 13, otherwise 90 |
| 0x53 | 162 for owner clip 11, 163 for 13, otherwise 140 |
| 0x21 | 361 |
| 0x8A | 420 for owner state 4, otherwise 417. The alternate pair is 848 and 847. |
| Other | 15 |

Owner state is the byte at 0x232. The alternate pair requires a non-null actor extension with a nonzero byte at 0x1B2. That offset is beyond the named fields in struct126, so tests used extended backing storage. The retail code rereads the owner and current destination after func_1505E650 and calls func_150649A0 to copy and clamp the animation frame.

The signed clip local and explicit boolean conversion reproduce all 96 instructions, the 40-byte frame and six relocation bindings directly from IDO 5.3. The owner retains its separate command compiler profile. No guard rows changed.

The 4,320 MIPS cases started at the actual JAL with controlled inputs. They intercepted func_1505E650 to check all seven arguments and optionally change the two indices. The real frame helper ran against normal, equal, over-limit and missing sequence records. SDK32 passed 65,536 cases per profile at -O0 and -O2 with undefined behavior traps. Both profiles caught mutations to the owner clip, alternate clip and blend argument. These checks do not cover the whole caller or visual animation playback.

The frozen 541-slot inventory has 329 assembly entries covering 259,848 bytes with 194 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,722 converted functions matched with zero address drift. Of these, 4,005 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
