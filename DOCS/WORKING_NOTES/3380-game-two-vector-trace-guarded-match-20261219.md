# Note 3380 - Two-vector effect trace

A retail pointer at ROM 0x22FBC8 (0x8008B108) selects `func_15160E30`. No direct JAL was found. The callback consumes the inline payload created by `func_15160CDC` at offset 0x18. It rejects inactive owners and mismatched identity bytes. With a usable matrix and the first flag set, it transforms two points, normalizes their difference and traces from the first point. A missing transform, disabled trace, zero direction or miss falls back to the owner coordinates.

On a hit, the effect takes the hit coordinates and clamps the scaled trace value to 0 through 255 before truncation. The second flag enables a write of 1 to target offset 0x2E4 for hit codes of at least two and target type 0x9E.

The 12-byte placeholder now fills its 1,032-byte slot starting at ROM 0x18E2E0. IDO emits 257 words with a 256-byte frame. The 52 ledger rows check scheduling, register placement and branch displacements. They include one NOP insertion after the converted intensity store. The normalized object preserves all neighboring instructions and relocations.

Tools commit `c2136592` checks the retail pointer and installed slot and reverses the guards. The 288 guest comparisons include field checks, helper arguments, return values and memory snapshots. They reached 238 of 258 retail words. Two redundant loads and the unsigned conversion exception path were not reached. The private 32-bit harness passed the same 288 cases at -O0 and -O2. Transform, normalization and collision calls were modeled. No live gameplay claim is made.

The independent image prediction, isolated Make and production build agreed at SHA-256 `6cbf7eb16f9167cb9a248cbeab4af9741d226df6b383906e5caf9ac0900b13c1`. Only the target code and symbol size changed. The checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.
