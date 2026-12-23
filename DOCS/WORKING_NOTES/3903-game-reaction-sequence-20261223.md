# Actor reaction sequence

`func_1505E874(u8 slot, struct127 *actor)` advances an actor through a reaction or chooses a terminal response. The slot argument is saved on entry. The actor pointer supplies the state.

| Caller | Retail JAL | Delay slot |
| --- | --- | --- |
| func_150585F0 | 0x150587B8 | Load current slot |
| func_1505959C | 0x1505972C | Copy actor to a1 |
| func_1505B5F8 | 0x1505B698 | Copy actor to a1 |
| func_1505B9C4 | 0x1505C034 | Copy actor to a1 |
| func_1505D2B8 | 0x1505D334 | Load current slot |
| func_1506EA98 | 0x1506EB8C | Store f10 at actor + 0x1CC |

No aligned function pointer was found in the decompressed image. The fourth caller remains assembly.

## Record and control flow

Each 24-byte reaction record has a key at zero, sound at four and status at eight. Three four-byte steps begin at offset ten, followed by a zero animation halfword. The low flag bit controls playback and the remaining bits supply duration. Zero playback rate defaults to one. A zero animation ends the reaction.

When health is zero, the last step can select a response based on actor ID, water, surface and level, then the reaction key. Key 16 sets a state byte and submits two sound commands. Offset 0x197 is within struct126. The byte at 0x1AC requires extended backing storage. The tests supplied 512 bytes and left the shared type unchanged.

## Matching evidence

- IDO produced 304 words with a 112-byte frame and 18 relocations. Each of the 59 generated switch destinations matched its retail address after rebasing. Two guards bind the existing table at 0x80099540. Its 236 bytes shift the expected input of the existing func_150623F4 literal guard from 0x0C to 0xF8.
- The other 36 guards cover 15 stack offsets, 18 register choices, two independent rumble argument instructions and one commutative addition. The project now has 94,496 guards. Stale instruction and relocation trials both failed closed.
- Retail, raw IDO and padded MIPS agreed on 1,200 prepared cases entered at the six call sites. The first 256 exercised all byte keys. The traces included 281 terminal responses, 232 animation submissions and 51 rumble requests. Native 32-bit GCC at -O0 and -O2 agreed with retail. Both builds detected changes to a response code, duration threshold, zero-rate fallback and sound selection. Helper calls were intercepted. Gameplay remains untested.
- The production build changed only this slot's language. All 1,475 objects, ELF, map, decompressed image and 189,088 protected data bytes stayed identical. All 5,849 converted functions match. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The original inventory of 541 leaves 202 assembly routines totaling 163,856 bytes with 66 frames for review.
