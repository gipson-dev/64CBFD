# Actor contact scan

func_1505D6F0 takes a struct127 pointer and a signed slot number and returns void. The definition and declaration in game_83300.c now agree with game_77AD0.c. The generated_B21B0.c caller passes the actor directly. The Game image has four direct calls and no aligned pointer literal was found in the decompressed image.

| Caller | Call address |
| --- | --- |
| func_1504CB98 | 0x1504F6F4 |
| func_150538CC | 0x15054614 |
| func_15059140 | 0x150591A8 |
| func_15085430 | 0x15085690 |

## Behavior

The routine resets the contact mask and both slot results before testing eligibility. Source flag 0x02000000 restricts the scan to slot zero. Otherwise the scan covers slots 0 through 24. The routine snapshots the source position before resolving any overlaps. It uses signed vertical offsets and scales vertical separation by the average of the two ratios.

A separate proximity check can set the source's chased timer to 20. Strict overlaps invoke func_1505D408. Actor 0x34 also receives a state-dependent secondary volume test through func_1505D5D0 even if the primary volumes do not overlap.

## Verification

- Raw IDO produced 251 words, 17 relocations and a 136-byte frame. The map confirms that D_800CC2D0 + 0x31C equals D_800CC5EC. Two guards preserve that alias and eight exchange the registers for vertical separation and combined radius. The padder rejected both stale instructions and stale relocations. Total guards are 94,458.
- Retail, raw and padded MIPS agreed in 800 cases through all four call delay slots with prepared inputs. Tests compared actor and attached state memory, contact results and the arguments of 1,841 calls to the two collision helpers. The helpers executed in the guest. The chased timer was set in 154 cases.
- Native 32-bit -O0 and -O2 tests used the project actor definitions and collision response routines with a fixed 90-degree orientation and unit scale. Mutations of the restricted scan, chase timer and secondary volume selector were detected. Other orientations and live gameplay were not tested.
- Production rebuilt both source owners. All 1,475 objects, ELF, map, decompressed image and 189,088 protected data bytes remained identical. Only this function changed language. All 5,847 converted functions match. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The 541-slot inventory leaves 204 routines in assembly totaling 166,044 bytes and 68 frames for review.
