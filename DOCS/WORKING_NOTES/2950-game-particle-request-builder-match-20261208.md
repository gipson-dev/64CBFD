# Particle request builder C match - 2026-12-08

`func_1518CA80` is recovered in `conker/src/game/generated_1B9F30.c` as
`u8 *func_1518CA80(EffectDescriptor1518CA80 *input, u8 useFloatPosition)`.
Its full **138-word / 552-byte** slot at VA `1518CA80..1518CCA8`, ROM
`1B9F30..1BA158`, is byte-exact. Semantic C naturally emits **138 words**,
the original **104-byte frame** and **93 direct words**. **45** checked
guard rows close temporary GP allocation and one commutative packed-word
add. There are no insertions, omissions, instruction permutations, stack
object moves, invented operations or compiler-profile changes.

The actual production recount is **4,919 / 5,527 (89.00%)**, Game
**4,246 / 4,854 (87.47%)**, Init **492 / 492**, Debugger **181 / 181**.
There is **zero address drift**, with **608** still different. The current
90% threshold is **4,975**, requiring **56 more** accepted matches.
Conversion rows and the denominator stay fixed. The goal and final
**27 absolute-C symbols / progress-span inventory audit** remain open.

## Behavior, objects and return interface

The builder snapshots the descriptor's alpha byte and scales both RGB
rows by `(component * alpha) >> 8`. It transfers the retained parameters,
captures `D_8008CA4C`, initializes the fixed scale/zero fields, kind 9 and
state 1, and selects the coordinate representation using the mode's low
byte. Mode 1 truncates the three float coordinates and derives the three
fraction bytes from single-precision multiplication by 256. Other modes
copy the fixed halfwords and fraction bytes. The fractional order in the
packet is X/Z/Y. High and low signed halfwords form the packed word with
explicit unsigned shift/add wrapping, including a signed low-half carry.

It submits the packet to `func_15167D84` with alternate 0, extra bytes 0,
marker -1, mode 255 and owner 1, then forwards the **full nullable particle
pointer**. The complete original 34-word wrapper allocates kind 5 with an
80-byte request, copies **0x38 bytes** to the particle at offset 0x10 and
writes the marker at 0x48. Failure returns null without copying or writing
the marker. The result comes from the saved allocation, independent of the
copy service's return register.

The builder declares the wrapper's first parameter as void *, matching
its existing C definition exactly. The declaration correction leaves all
non-debug sections, text, named relocations, pools and the complete padded
owner unchanged. The final exact declaration passes the 1,035 native runs,
both eight-role namespaces before and after the correction, and a fresh
three-owner production Make; the full ELF remains byte-identical.

The shared `conker/include/effect_descriptor_1518ca80.h` defines the actual
**52-byte descriptor** and pointer-return interface. The root's local
packet is an actual **56-byte object**, so the wrapper's full copy stays
within it. Packet bytes **0x33, 0x36 and 0x37** are natural C padding.
Guest checks couple them to the original stack; native checks mask only
those three bytes after the copy. No portable padding values are assigned.

The two existing C callers, `func_150C1E34` and `func_15149EC4`, now use the
same compatible descriptor and return declaration. Their entire caller
owners—**40 functions**, including the existing assembly-backed routine—
remain byte-identical, with all raw text, named relocations and pools
fixed. They receive no additional matching credit. A dependency-only Make
rule rebuilds the three users when the new header changes; each existing
compiler recipe is unchanged.

## Complete caller and instruction evidence

The full ROM census finds four direct callers and no aligned root-pointer
literal or unclassified JAL hit. Their original body/slot sizes are
**72/75**, **67/67**, **291/291** and **246/248** words for `func_150C1E34`,
`func_15149EC4`, `func_1518AD20` and `func_1518B6B0`. Every root entry
supplies the exact 52-byte stack descriptor and mode 1. The recovered
pointer result also preserves the value forwarded by `func_1518B6B0` and
an upward caller return path. The unfinished callers' C bodies remain
unchanged and uncredited.

All **138** raw instructions are retained at their original positions.
The only GP changes rotate ten volatile temporaries across three fraction
lifetimes, reuse a final load register after its previous value is dead,
and exchange the two operands of one wrapping integer add. FP operations,
stack offsets, branches, calls and relocation bindings stay fixed. A
symbolic execution with uninterpreted input and saved-register values
checks every memory read/write, product, FP value, all six outgoing
arguments and the legal call continuation across seven symbol layouts.
The complete generated, generic and independent original-substitution
owner containers are byte-identical. The root owner retains its one
neighbor, all pools and the **10-row prior guard prefix**; it now has
**55** rows.

| Gate | Result |
| --- | --- |
| Complete relation | **138 words**, seven symbol layouts, **42 uninterpreted-value cases**, **138 effective word controls**. Every word is covered by the two coordinate paths. |
| Guest/reference | **532 cases / 1,596 executions**, every root word. All 256 alpha values, mode-byte aliases, both coordinate forms, signed packed carries, mutable input/texture, incoming homes, null allocation, saved GP/FP and full result checked. Unused input holes are unmapped in dedicated guest cases. |
| Access cuts | **195** original/normalized complete-state pairs. Four effective controls reject a wrong selector, color shift, Y/Z fraction store and packed add. |
| SDK32 native | **345 cases per O0/O2/O3 / 1,035 executions**. Separate compatible typed caller/root, LTO, strict aliasing and trapping UBSan. Actual 52/56-byte layouts, every defined packet byte, public RAM and observations agree. Eight compiled controls include loss of the full returned pointer. |
| Complete callers | **96 cases / 288 executions**, **91 root entries**, all four original bodies and complete continuations. Effective descriptor-offset, coordinate-mode and truncated-forwarded-pointer controls. Every reachable caller word visited. |
| Connected wrapper | **96 cases / 288 executions**, complete original 34-word wrapper. Actual allocator arguments, full pointer, copy extent, marker and failure path checked. Allocation and `bcopy` are explicit bounded services. |
| Guards/rebases | **45 rows / 226 effective controls**, **16 GNU links**, four layouts, two relocated symbols and independent signed HI/LO carries. Zero insertions or omissions; stale words, bindings, removed/replaced and duplicate guards fail closed. |
| Full affected owners | Root neighbor plus 40 existing caller-owner functions, all raw/padded pools and prior guards fixed. Both caller owner containers are byte-identical to the frozen baseline. |
| Whole image | Actual three-owner Make, independent original substitution and full prediction agree with **zero exclusions** and no growth. **1,454 linked inputs / 1,455 recorded objects**, including unlinked `21D1B0`; 1,454 other objects and **5,947 other named functions** fixed. **391 code bytes + two symbol-size bytes** change, with zero symbol permutations. All **189,088 protected data bytes / 720 owners** and conversion rows remain fixed. |

The third caller's indices **270 and 276** are duplicate unreachable
fallthrough instructions; execution is not claimed. Wrapper index **9**,
the alternate kind-0x42 load, is excluded by this root's constant-zero
alternate argument. Complete original bodies and literal proofs retain
all those words. Other caller RNG, float, trigonometric, RGB and spawning
services are explicit bounded contracts. No transitive gameplay or
hardware acceptance is claimed.

Native float-to-integer inputs stay within the defined `s32` conversion
domain, including after scaling by 256. Invalid conversion, unmapped input,
stack-input and incoming-home cases are guest-only. Native unsigned packed
arithmetic preserves wrapping. Padding, numeric observation of private
addresses and precise raw fault state retain their stated limits. Original
and normalized streams are literally identical and compare complete state.

## Production, namespaces and custody

Actual Make rebuilds exactly the header's three users with **three IDO
invocations** and existing **3/5/3-stage** recipes. Production repeats the
complete input/object audit and recounts the actual ELF. SHA-256:
`7a1ba362b0cd10d421e289279a25f0fbe2dcf3a5a7e8372cdbda067114e3e0e6`.

All eight focused roles pass freshly before and after installation in
embedded tools and the owned sibling overlay. An earlier embedded suite
also passed; task text was then normalized to Git's LF representation
without changing its Python AST, and both final namespaces were rerun
against the final file hashes. Both shared smoke checks pass; **10,049**
unchanged helpers/fixtures are freshly fingerprinted. Prior unchanged broad
suites are explicitly reused. No Claude calls were needed for this task.

The real dirty tools sibling is preserved. Scoped Graphify reconciliation
retains all **98,568 prior IDs**, the neighboring qualifications and the
existing `GLOBAL_ASM` reference. It is not full-corpus reextraction. Tools
are committed before consumer source/header/dependency/docs/pin changes;
no push. Qualification and cleanup receipts are independently banked.
Frozen baselines, originals, selected candidates, logs and recovery banks
remain available. The expected host-port path has no source checkout;
Release is untouched.

`func_15049CB8` remains parked and uncredited in Note 2946. Continue with a
freshly qualified ordinary Game lead, then complete the final symbol/span
inventory audit. See the current checkpoint for its measured next lead.

Fresh replay with a new owned output child:

```sh
CBFD_PARTICLE_REQUEST_1518CA80_OUT="$PWD/conker/build/game-next-function-1518ca80-n307-private/fresh-replay" \
python3 -B -m unittest tools.tests.test_game_particle_request_1518ca80_match -v
```
