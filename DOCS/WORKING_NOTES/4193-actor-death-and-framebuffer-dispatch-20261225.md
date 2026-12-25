# Actor death transition and framebuffer task dispatch

The unguarded count advanced to 4,533 of 5,919 (76.58%). The remaining 94,234 guard rows cover 1,386 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15053430 | 113 | 13 | 9 | dispatchActorDeathTransition |
| func_10004DB0 | 84 | 34 | 9 | dispatchFramebufferTask |

Game now has 3,935 of 5,246 C functions without guards (75.01%). The actor dispatcher preserves the original definition flags across a response callback and defers the transition for counters 1 through 239. Its three retail calls occur at ROM offsets 0x522DC, 0x80B20 and 0xC4F0C. The health check in func_150535F4 forwards its result. Init calls the framebuffer dispatcher from func_100049E0 at ROM offset 0x4BDC. The dispatcher checks both VI buffers before sampling the countdown flag. A busy buffer or pending countdown leaves the task in phase 2.

scripts/verify-actor-death-and-framebuffer-dispatch.py checks the 56-byte and 24-byte frames and compares 5,120 actor cases and 1,080 scheduler cases on each image. scripts/verify-native-actor-death-and-framebuffer-dispatch.py compares the two named SDK32 C bodies with the retail traces at -O0, -O2 and -O3. The tests model callbacks, message delivery and VI state. They do not establish gameplay or hardware timing.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
