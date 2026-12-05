# Game randomized actor-particle emitter: guarded byte match

`func_151B7144` in `conker/src/game/generated_1E37D0.c` replaces a zero-return placeholder with the recovered particle emitter. Its raw C body already has the retail **121-word length and 152-byte frame**. Forty-five checked normalizations produce the complete retail slot, with no inserted or omitted instructions.

The accepted total is **4,866 / 5,525 (88.07%)**; Game is **4,193 / 4,852 (86.42%)**. Init remains 492/492 and Debugger 181/181, with zero address drift and 659 different functions. Another **107 accepted matches** reach 4,973 and the 90% threshold. This note credits one function. The earlier renderer adoption is documented in Note 2891.

## Recovered source and packet

The routine occupies VA `151B7144..151B7328`, ROM `1E45F4..1E47D8`. Its interface is `void func_151B7144(ParticleActor151B7144 *actor, u8 priority, s32 context)`. The 32-byte actor view places its three position floats at offset `0x14`; the complete particle definition is 112 bytes at frame offset `0x28`.

Four integer RNG calls supply two parity flags, alpha `% 56U + 200`, and lifetime `% 10U + 30`. The float RNG supplies the ordered expression `sample * 50.0f + 89.0f`, shared by both extents. The source preserves the unsigned modulus of negative RNG return words, low-byte priority forwarding, live scale and actor reads after the second RNG call, and the six-word `func_15130280` submission. The function ignores that factory's returned pointer.

The definition records the observed color, code, palette, vector and flag fields. Four bytes at `0x5C..0x5F` and ten at `0x66..0x6F` are untouched stack bytes. They remain uninitialized in the recovered source, as in retail. Guest execution and original factory/copy tests observe all 112 bytes; native tests compare the 98 initialized bytes and exercise the full byte-copy extent without asserting values for the other 14.

## Checked normalization

The raw C emits 76 words directly at their retail positions. Forty-five guards normalize temporary registers, the private first-parity flag slot (`0x24 -> 0x20`) and an associative four-word OR expression. Both flag slots are outside the exposed packet, saved registers and helper argument area. A bijection swaps the two private cells and their initial bytes; the proof does not equate the raw physical stack addresses.

The OR forms compute the same `first | second | 1 | 0x1CE00` value. No memory access, branch, helper call or FP operation occurs inside that rewrite. Floating multiply/add order is identical. All eight relocation bindings are transported unchanged; no fixed numeric aliases are introduced.

Eight whole-function structural segments reach every word and preserve all 112 packet bytes, incoming homes, saved registers, callback words, public effects and arbitrary ordered FP outcomes/status. Eight effective controls reject altered flag slots/constants, packet bytes, divisors, position, extent constant and context.

All 16 other owner bodies, bindings and C definitions remain fixed, and both complete padding paths equal the independent original-assembly substitution. Raw data pools stay fixed. The sole raw register-info change is CPR1 mask `0xD17F5 -> 0xD37F5` (compiler mask bit 13); other fields remain fixed. Padded metadata equals the independent reference.

## Fresh qualification

- Original, raw and normalized streams pass **608 cases / 1,824 executions**, reaching all 121 words. Cases include all 256 priority bytes, parity and modulus boundaries, all rounding modes, public actor/scale mutations, packet mutations, incoming-home redirects and exceptional FP bit patterns. Mapped raw frames and complete normalized physical states/accesses agree.
- Separate target, provider and three-word caller translation units pass SDK32 **O0/O2/O3/LTO**, **2,048 cases per profile / 8,192 executions**, with strict aliasing, trapping UBSan and type checks. Direct and volatile routes cover priority/context words, provider actor/scale updates, integer boundaries and native FP status/rounding. Eight controls finish with the expected rejection code. Native providers access object representations through character pointers; the earlier test-fixture path/access issues remain preserved as superseded receipts.
- The complete original **16-word `func_1506AA08` parent** passes **112 cases / 336 executions** around the complete child call. Its frozen bytes match retail. It passes priority 255/context 1, ignores the child result and reloads the original actor for the following callback. That callback remains typed opaque.
- The original **61-word factory** and **11-word memcpy** pass **128 fresh cases**, including 64 successful 112-byte copies and allocation failure. The actual kind-1/null-extra route reaches 41 factory words; the other 20 are identified as outside that route. All 11 copy words execute. The bounded allocator contract is `(82, context, 168, 1, priority, 1)`; canaries, copied unknown bytes and byte `0x9C` clearing are checked. Two supported complete-helper controls reject changed copy width/destination.
- Literal original/normalized boundaries pass **165 first-access cut pairs and 165 sparse pairs across 55 instruction sites**, plus nine alignment/private/bad-actor injections, six of which fault. Raw portable-C fault or private-alias equivalence is not claimed.
- **16 actual GNU links** exercise all four movable symbols through four carry seams.
- Both independent tools namespaces pass the six-group packet before installation, after installation and after commit. `make tools-check` passes. Prior neighbor qualification is retained by exact source/body/binding/pool/graph fingerprints; old whole-owner suites are not claimed freshly rerun.

The concrete FP backend uses masked SSE; the structural proof separately parameterizes FP outcomes/status. R4300 hardware NaN payloads, exceptions, graphics and gameplay are not accepted by these checks. Integer/float RNG internals remain typed opaque. Original factory/copy execution is fresh; allocator internals remain contracted.

## Production and repository evidence

Both actual three-stage complete-owner recipes pass. Independent baseline linking reproduces the frozen ELF, and candidate C equals original-ASM substitution. Production compiles this owner once and audits all 712 production objects.

The strict whole-image prediction changes **378 bytes: 368 code and 10 metadata**, with no growth or exclusions. The target's `12 -> 484` byte extent is the only extent change. One closed symbol/string swap comes only from independent reference linking. All **5,948 other named functions**, plus **189,088 protected bytes across 720 owners**, remain fixed.

Accepted ELF SHA-256: `eb6d27618a6157ed31fa3759dab2eba1d3e39e9f372a28f425e0a007c9621667`.

Tools commit before the consumer. The root README changes only the two aggregate status rows. Graphify retains prior IDs and all 16 unchanged C annotations using scoped AST reconciliation. The real dirty tools sibling, previous evidence banks and frozen host Release stay preserved; no push or host build/launch occurs.

The separate `func_1510D404` cache-maintenance investigation remains uncredited. Its fresh baseline-only screen confirms 125 words/frame 64 against retail 129/frame 96; N192/Note 2224's existing hard-boundary work remains parked, with no repeated candidate batch or frame workaround. The N243 held packet preserves that decision.
