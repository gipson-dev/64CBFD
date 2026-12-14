# Crossing effect constructor match - 2026-12-14

`func_150E5FD0` is restored from its zero-return placeholder to an effect constructor with optional collision-crossing state. Its complete **152-word / 608-byte** slot matches retail with the original **240-byte frame**. IDO emits **144 words directly**; eight expected-word guards transport one closed allocation cycle across four scratch registers. There are no inserted or omitted words, frame changes, stack-home rewrites, profile overrides or new assembly substitutions.

| Measurement | Accepted result |
| --- | --- |
| Total exact C | 4,989 / 5,527 (90.27%) |
| Game exact C | 4,316 / 4,854 (88.92%) |
| Init / Debugger | 492 / 492; 181 / 181 |
| Address drift / still different | 0 / 538 |
| Active 95% threshold | 5,251; 262 more functions |

The source is `conker/src/game/generated_113480.c`, owner `generated_113480`, VA `0x150E5FD0..0x150E6230`, ROM `0x113480..0x1136E0`. The original target SHA-256 is `3e684b0a6b4cc858f52d4eb8e5002e35b0c926490a16274944c71cd6266bb422`. Its original assembly remains the reference in `conker/asm/113480.s`.

## Recovered behavior and interfaces

The eleven-argument interface takes position and direction vectors, speed, width, height, channel, context, trace flag, subtype, signed lifetime and signed callback byte. The existing `struct17` vector type and helper declarations are reused. The collision helper retains its established legacy `s32` representation for one pointer argument. The factory returns a pointer; the full root return preserves that pointer across the payload copy.

The local request is the existing factory's **0x58-byte descriptor**, established from `func_1513D2F0`'s original descriptor copy. It snapshots both input vectors before any collision service. The **0x30-byte effect state** starts with a clear flag and the signed callback. A requested successful collision calls the zone predicate; eligible zones enable the crossing flag and set a sign from the dot product of `(normal - snapshotted position)` and the normal. Two RNG low bits select the factory variant. A successful factory result receives the complete state at output offset `0x110`; a failed factory returns NULL without the copy.

The request initializes 67 of 88 bytes. A path without collision initializes only two of the 48 state bytes. The C preserves these retained bytes. The native harness observes their actual representations at the receiving provider and checks complete transport into the output; it does not assign invented expected values or exclude output bytes. The bounded collision fixture writes its normal and auxiliary outputs even for its unsuccessful return, exercising forwarding of those provider effects.

## Source shape and exact normalization

An inline factory argument containing the two RNG choices recovers retail's first-RNG spill at SP+`0x4C`. Declaring the created pointer before the packets recovers the request, state, delta, zone and return-pointer homes. Updating the crossing flag before computing the delta restores the load/store schedule. All instructions after the opening block then match directly.

The only normalization maps raw registers **8 -> 24 -> 25 -> 9 -> 8** over words **5..23**. All related values are defined within that region and dead before the first call. The proof preserves opcodes, immediates, branches, delay effects, FPRs, accesses, ABI roles and every physical stack home. Raw interrupted or final caller-clobbered register identity is not claimed. All eight source-word guards reject unexpected encodings or bindings.

Both the generated-assembly padder and layout padder produce the same qualified function bodies and bindings. The full generated owner equals an independent substitution of the complete original root. All four neighboring functions and the owner's 29 prior guards remain fixed; every old CSV byte remains an exact prefix.

## Qualification evidence

- Guest: **1,375 cases / 4,125 executions**, comparing original, raw C and padded C. All 151 reachable root words execute; the remaining duplicate FP move is literal and unreachable. Original zone (16 words), dot product (13), RNG (18), factory wrapper (28) and memcpy (11) execute in connected cases. Collision and the underlying factory remain bounded providers.
- Fault prefixes: **374 cuts / 1,122 runs**. Original and padded complete literal states match. Raw C preserves memory, ordered accesses, calls, FP operations and the modeled FCSR state. Four arithmetic rounding modes are exercised; comparison-exception FCSR behavior and hardware exceptions are not modeled.
- Caller: the sole aligned retail JAL is ROM `0x11421C`, VA `0x150E6D6C`, in `func_150E6B84`. Its complete 172-word original is pinned. The actual **42-word argument window** connects to all three roots for **256 cases / 768 runs**, visiting 40 words and statically retaining two unreachable divisor traps. All eleven arguments and the callback store in the JAL delay slot are checked. The production caller remains an unchanged placeholder; execution outside this window is not claimed.
- Native: **356 vectors / 2,136 entries**, four SDK32 translation units, direct and table calls under O0, O2-LTO and O3-LTO, strict aliasing, UBSan and fatal LTO type checks. Three complete 512-byte banks and all defined provider/packet fields match. All retained packet bytes are observed and their complete transport checked. **24 deliberate C controls** fail on valid paths.
- ABI/relocation: **15 independent GNU links across five layouts**, two quiet SDK definition/caller builds and **82 hard type/size/offset rejections**. Eight guest semantic controls reject concrete defects.
- Replay: both tools namespaces pass **nine tests, seven fresh qualification roles and two real IDO compilations each**. Post-install input/image checks are fresh; unchanged cold semantic evidence and broad shared suites are explicitly reused.
- Build/image: the private actual Make and ordinary production Make each use one IDO invocation and the existing three-stage O2/g3/MIPS2/o32 route. All **1,455 objects** are audited; **1,454 other objects and 5,947 other named functions** remain fixed. All **189,088 protected bytes across 720 owners** match. The independent original-substitution image equals the actual Make image byte for byte: **451 changed bytes (449 code, two symbol-size metadata)**, zero growth, zero symbol permutations and zero exclusions. The settled Make plan requires zero compilers.

Accepted ELF SHA-256: `bb7eeaae70c1c560e71bc126d5a961d89aad0758467303448b7f5811814f0e71`.

## Preservation and continuation

Evidence is banked under ignored `conker/build/game-next-function-150e5fd0-n389-private/`: the pre-install bank SHA-256 is `3b5f66a19296001c2792ce865f63b64a63c95e3bfa790ebe832013ccc05a88e4`; the final checkpoint records tools-first local commits, complete readback, current inputs and the retained graph snapshot. The scoped Graphify update retains all **106,978 old node IDs** and the 33 N327 annotations while refreshing five C definitions and eleven task AST files. The previous fail-closed full-update receipt is reused honestly; this is not a full-corpus extraction. The root README changes only its two aggregate exact-count rows.

The intervening N388 screen of `func_150A7DF0` remains private and uncredited. Its provisional C emits 146 words with an 80-byte frame against 150 original body words and a 32-byte base frame with 48-byte transient peak. That stack/saved-register mismatch remains unresolved; no broad rewrite or alternative compiler profile was adopted. Its independently read-back bank is retained at `game-next-function-150a7df0-n388-private/private-bank-v6.zip`, SHA-256 `674bc4cad082eec4790665c015cdc199264db497c1039460793798a5df3930ec`.

All seven formal holds, the N384 private screen, the C declaration deferrals, the 27-entry ASM audit, the OLD383 junction/backing and all 358 dirty states in the real sibling tools checkout remain protected. The host applicability audit is read-only: the sampled host scene still has an empty target stub and active build provenance is unestablished. Host Release, saves and runtime acceptance are unchanged.

- [x] Qualify, bank, adopt, recount and commit the crossing effect constructor.
- [ ] Continue ordinary Game matching toward total 95%, preserving the private holds and remaining ASM inventory audit.
