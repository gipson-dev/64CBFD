# Effect entries, projectile motion and attachment transforms - 2026-12-22

## Recovered paths

- func_151D26C0 creates the 24-byte entry found by ID in func_151D2718. It stores the signed ID and sets the initial state. As in retail, the allocator is assumed to succeed.
- func_151C436C performs one single-precision interpolation step per positive tick on all three coordinates. The literal 0.228659f compiles to 0x3E6A2596. The Makefile maps the slice's read-only data to D_800AAA7C. Both the raw constant and the final linked value were checked against retail.
- func_151C69CC selects the local point and matrix offset for either attachment. Its two wrappers now use a three-argument prototype. The callee immediately overwrites a3 and never consumes a fourth input. Both complete 11-word wrappers match the retail image after call relocation.
- func_151A6B68 handles slot 4 of D_8008B090. It locates the source through func_151A6BD8 and submits command 0x60034 with an index into the 26-entry object pool. Missing entries and missing links produce -1.

## Checks

- IDO emitted 22, 29, 23 and 28 words respectively. Resolving 1, 2, 5 and 4 relocations reproduced each function directly. No guards were added.
- MIPS tests covered five signed IDs at the allocation caller site, 43 tick counts in the projectile update and 56 fractional inputs at the creation call site, six transforms through both wrappers and 84 cases through the object dispatcher and linked lookup. Allocation and command submission used controlled callees.
- The native 32-bit harness ran 524,288 calls across -O0 and -O2. All 12 mutation controls failed. The prior scene rotation, sound cleanup, impact forwarding and gated ground effect suites passed.
- The shared Makefile change triggered 428 compiler commands. The rebuild preserved all 1,475 object hashes, the map, guard CSV, all 189,088 protected data bytes and ELF SHA-256 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. Only the four handler rows changed language in the overall and Game CSVs.
- All 5,571 converted functions match the linked image. Independent US ROM reconstruction yielded 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
