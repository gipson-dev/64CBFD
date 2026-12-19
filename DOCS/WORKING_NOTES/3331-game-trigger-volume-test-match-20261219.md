# 3331 - Trigger volume test

In generated_CDE80.c, func_150A1DA0 replaces a six-word zero-return stub. Zero means the point is inside a cylinder, sphere or oriented box, or crosses a plane from negative to nonnegative depth inside its bounds. The optional margin comes from actor offset 0xE4. Flag bit 0 at record offset 0x16 enables a height check against actor offset 0x180. The GNU build checks for a null record before reading the disabled flag. Retail reads the flag first, so comparisons assume readable record storage.

## Matching evidence

The 401-word routine at 0x150A1DA0 uses a 96-byte frame. Both distance calls are at words 140 and 159. The first destination at 0x150AD960 is a handwritten helper in DAE10.s and was checked separately because the C inventory includes its bytes in the preceding slot. Twelve retail calls target the new routine. The call at 0x150A1700 is still missing in func_150A11C4.

Only 68 of 401 linked words agree directly. The 333 expected-word guards cover register choices, stack locations, scheduling and branch layout. The four relocations agree without patches. A symbolic comparison followed both sides of all conditional branches, including likely delay slots, and matched predicates, call arguments and results on 117 paths. This models fixed input memory and ordinary execution without exceptions. The only unvisited words were the redundant load at retail index 15 and its candidate counterpart at 14.

The unpatched MIPS candidate agreed with retail for 32,768 fixtures using both original distance helpers. Native 32-bit builds at -O0 and -O2 each passed 8,192 cases using C distance models. Five instruction mutations and two stale guard inputs were rejected. These checks do not establish gameplay acceptance.

Ten GNU links across five layouts matched the supplied assembly. The retail slot SHA-256 is `ea8c2920f0692c38b556e0904942baabf923745c0067e5fb300e386a4595122e`. The other 27 routines in the object, 5,947 other named routines in the image, 1,454 other objects and 189,088 protected bytes remained unchanged. Isolated and production Make builds matched the predicted ELF `3a700136da06be45b4b70ece7e31ef21184c11a5636fa6e36c8a43b5ffc97fa9`.

## Regression limits

Nineteen padder tests passed. Three historical suites failed in setup. Shape volume rejected compiler diagnostics from structs.h, actor volume selector lacked input-snapshot.json, and the distance trigger test reported a tool hash mismatch for check_actor_ring_proximity_151987cc_pool.py. Their fixtures and checks were left intact.
