# Record quad-effect initializer guarded byte match - 2026-11-29

Production is **4,749 / 5,528 (85.91%) total**, **4,076 / 4,855 (83.95%) Game**,
Init 492/492, Debugger 181/181, zero address drift and 779 different. This adds
one byte-exact C function; conversion rows and denominators are unchanged.
**227 more** reach 90% at 4,976/5,528. The overall goal remains active.
Tools commit `4af4f6c9bbfd8a1c2bf6901f24956d8c1c6db159` precedes consumer adoption. No push is performed.

`func_1501474C` in `conker/src/game_40490.c` replaces its zero-return stub with
the complete quad/height effect initializer: **261 words / 1,044 bytes**, no
alignment, VA 0x1501474C..0x15014B60, ROM 0x41BFC..0x42010. All 261 words originate
in semantic C with unchanged O2/g3 and the original 176-byte frame. **240 words
match directly; 21 expected-word guards normalize one closed 22-word scheduling
and register-allocation block.** No relocation guards, insertions or omissions.
The supported ABI is `s32(DispatchRecord40490 *)`, with 52-byte record stride.

The first two signed 16-bit coordinates at +0/+4 are captured before `sinf`, while
processed mask 4 is set in byte +0x16. The angle at +0x10 and coefficient at
`D_80096694` are reloaded after `sinf` for `cosf`. Signed16 dimensions at +6/+10
are read after `cosf`; repeated loads and integer negation are preserved.
Both backed coefficient words are approximately 0.0174532924. The independent
model rounds every product/add to binary32 and retains the original association.
There is no mode/context gate in this callback.

The 64-byte initialized payload contains:

| Offset | Value |
| --- | --- |
| 00 /08 | Rotated XZ corners 1 / 2 |
| 10 /18 | Corner 0 minus 1 / corner 3 minus 2 |
| 20 | Float of the signed integer sum record + 2 and + 8 |
| 24 | Reloaded signed 16-bit record + 2 converted to float |
| 28 /2C | Word + 0x1C low two bytes, scaled by 1/256 then 0.5 |
| 30 | Positive zero |
| 34 /38 | Word + 0x1C high two bytes, scaled by 1/256 then 250 |
| 3C..3F | Word + 0x18 bytes low to high, each read separately |

It submits `(300,-1,0x2C,-1,0,0,64,255,0)` to `func_15149130`, then copies
64 bytes to a nonnull result+0x28. It returns 1 even when allocation fails.
The existing seventh factory argument is explicitly pointer-typed as a size
word; it is not dereferenced. Corner pairs use bit-preserving struct copies.

The sole literal callback is `D_80082E30[21]`, VA 0x80082E84, ROM 0x227944.
No aligned direct JAL targets the function. Original45-word `func_15013000`
supplies A0 in its JALR delay at 0x1501307C and ignores return registers.
Its existing typed C interface and compiled body remain unchanged.

The initial complete candidate had 264 words / frame 176. Changing the outer
operand order of the X expressions, while retaining their association,
removed three NOPs and recovered 261 words. Ordering the vector-center locals
and factory-result local recovered the complete retail stack layout. The
remaining guards only reschedule size/alpha constants and rename dead caller
temporaries in offsets 0x384..0x3D8. Four packed-word loads and byte stores keep
their order; the floating multiply/store and argument-home stores also keep
their order. No operation is added or removed. Derivation runs before any
retail lookup and is tested with retail reads prohibited. Thirty-two direct
block-state cases compare all memory, FP state, live arguments and callee-saved
GPRs, allowing only dead caller temporaries to differ. All older CSV bytes remain.

All 31 raw/padded neighboring functions, owner pools, and two original ASM
neighbors remain unchanged. The owner still has 32 compiled functions and 30
active C definitions. Both full-owner padders equal independently assembled
original code; the actual five-stage Make recipe agrees. **84 stale-word and
relocation controls** reject bad guards. Sixteen actual GNU links cover entry
rebases and signed-LO seams. Absolute symbol tags are not treated as missing
backing: both globals are checked against allocated Game data and pristine ROM.

Fresh qualification in each tools root:

- Four preinstall tests with closed selected-root import/data proofs.
- 567 cases /1,701 raw, original and guarded guest executions. All 249 reachable
  words execute; 12 masked unsigned-correction words are proven unreachable.
  Cases include every flag byte, signed 16-bit endpoints, packed-byte boundaries,
  IEEE values, staged mutations, aliases, allocation failure and 25 fault cases.
  Original/guarded complete machine and ordered traces agree, including 267
  access-cut pairs. Nine instruction controls detect intended errors.
- 64 connected cases /192 executions, plus six empty/null-callback runs, execute
  original dispatcher 45/45, factory 49/47 and memcpy 11/11 instructions. Explicit
  trig, allocator and zero hooks remain contracts. Retail trig accuracy and
  complete provider/gameplay paths are not claimed.
- 413 SDK32 cases per wrapper/profile /2,478 executions at O0/O2/O3, separate
  caller/target/provider TUs, strict aliasing, LTO checks, trapping UBSan and
  binary32 SSE. Direct and existing C-dispatcher wrappers compare all 64 payload
  bytes, 128 record bytes, 128 output bytes and two globals. Six source controls
  fail with 42. Native NaN-payload identity is not claimed.
- Three installed tests per root add1,134 executions from the actual production
  ELF/object, repeat the exact live-source native suite and explicitly reuse
 318 immutable qualification snapshots rather than relabeling them fresh.

An initial O3 fixture failure was diagnosed at the mutated angle reload. The
test provider wrote the float through an incompatible integer pointer; changing
that write to its correct `f32` type resolved it. Production C was unchanged.
The stale-coefficient negative control still fails, confirming the reload check.

Independent original-ASM and C complete images agree. The strict no-exclusion
prediction explains **903 changed bytes: 821 code and 82 metadata**. Only target
size 12 -> 1044 and three named serialization cycles change:
`(D_80096690,D_80096260,D_80089158,D_800A81D0)`,
`(D_80096694,D_80096264,D_8008FF80,D_80086B80,D_800A81D4)`, and
`(func_1506D898,func_151D8EBC)`. All other named definitions, addresses, extents,
bodies and string multiplicities remain intact. All 189,088 protected Game-data
bytes / 720 owners are exact. ELF SHA256:
`9a115e4e22842b40a204fca30e9cda3a5398ed7d1fb672bb85b8c10ce736c588`.

Claude budget 1, attempted 1/completed 1 through verified claude.ai/firstParty Pro.
Effective tools=[] and MCP servers=[], no tool use, safe mode and no persistence.
Packet SHA256 `3856d7ffdda6fdd6b49b0c95903c53e909e94d9b2075343beb1ed4d442665e70`.
The review independently suggested the successful reordered X expression;
compilation confirms that result. Its broader IDO reassociation explanation
remains a hypothesis. Codex authored and validated every source/tool change.
The advisory packet/response are ignored diagnostics in the private build bank.

The dirty real sibling Tools checkout is preserved; a separate frozen overlay
provides the second-root replay. The host-port applicability check is read-only;
Release stays frozen. Graphify uses an AST-scoped refresh with all prior IDs
retained and explicit current-definition metadata. Hook producers are observed
until terminal before final publication. See the ignored N118 private bank's
final-checkpoint.json and RESUME_HERE.md for exact commit/graph/next-target pins.
Keep func_1514EECC parked; qualify the next original game_40490 routine separately.
