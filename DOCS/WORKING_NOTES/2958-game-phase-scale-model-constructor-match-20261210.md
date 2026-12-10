# Phase and scale model constructor C match - 2026-12-10

`func_151B6010` in [`generated_1E34C0.c`](../../conker/src/game/generated_1E34C0.c)
now matches all **145 body/slot words**, frame **176**, with no alignment tail.
Complete C replaces its three-word zero-return placeholder. The recovered
constructor returns the **created pointer**, preserves all **14 O32 argument
lanes**, and builds a124-byte descriptor plus an eight-byte phase/scale payload.
Address-based names remain intact. Fields with an unproven purpose retain
their offset-based names.

Fresh production is **4,927 /5,527 (89.14%)**, Game **4,254 /4,854 (87.64%)**,
Init **492 /492**, Debugger **181 /181**, zero drift and **600** still different.
The current90% threshold is **4,975**, leaving **48 accepted matches**. The final
**27 absolute-C symbols /progress-span inventory audit**, quaternion hold and
inherited-SP-4 deferral remain open. Only this constructor receives new credit.

## Descriptor, argument lanes and update association

The constructor receives position, optional velocity, base scale, rotation,
optional angular velocity, field4C, signed16-bit duration, byte field60, an
unused32-bit argument8, field04, shift, a boolean byte, slot and context.
The unused word is retained because the later arguments occupy their original
O32 stack lanes. In particular duration is loaded at incoming+26, byte fields
at+31/+43/+47/+51, field04 at+36 and context at+52. The base-scale float is
passed in A2 after the two pointer arguments.

The descriptor's field00 is **`D_800AA450 * baseScale`**; the frozen global bits
are **4101999A**, approximately8.1000003815. It copies the vectors as three
raw float words, supplies unit scale, and zeroes absent velocity vectors.
Flags begin at0x3900. Duration-1 selects300; other durations add the step and
select0x3980. Present velocity/angular vectors add bits0x20/0x40, and a nonzero
boolean adds bit1. Step is `256 >> shift`; descriptor fields72 and74 receive
step and `255 / step`. Other fixed fields and opaque argument values retain
their measured widths and offsets.

The public defined C test domain uses **shift0..8**. Additional hardware-masked
shifts and incoming/interior pointer aliases are explicitly guest-only. Of the
145 original words, **141 execute** in these tests. The zero-divisor break and
three words of the unreachable signed-overflow check are preserved in the
complete emitted stream; their exceptional execution is not claimed.

`func_15132A4C(&descriptor,3,255,8,slot,context)` forwards through its actual
15-word wrapper to the bounded seven-argument `func_1513264C`, inserting a
NULL extended-state pointer. The existing core source consumes124 descriptor
bytes at actor+16 and allocates a0x170-byte base plus payload. A successful
constructor copies the eight-byte payload to actor+0x170, then returns the
actor base even though memcpy returns the interior destination.

The payload initializes phase0 and base scale. Descriptor byte61 becomes
actor byte71 and selects update index6. The original **25-entry D_800898B0**
table places **`func_151B6254` at index6**, VA800898C8 /ROM22E388. The unchanged
119-word lifecycle dispatcher uses `D_800898B0[actor[0x71]](actor)`. The existing
51-word update reads phase/base scale at+0x170/+0x174 and writes the two
sine-modulated scales. This establishes the product's update association,
without claiming execution of the complete lifecycle parent.

The complete-ROM census finds **no literal direct JAL caller and no aligned
pointer literal** for the constructor. Computed callers are not excluded.
The recovered minimum contract is qualified from its actual callee lanes,
return instructions and typed SDK32 calls; no original constructor-parent
execution is claimed. The resource core remains **non-matching** and bounded,
unchanged and uncredited. Its256 original words, the51-word neighbor and119-word
dispatcher are captured separately.

The generated table source was absent from the older build-input freeze. A
separate immutable source snapshot is validated against the original ROM and
frozen linked ELF; the baseline is not rewritten. Public replays carry that
snapshot as a pinned original. Its SHA256 is
`42925f1b2e64e1ad241cff05afa857ab4dc3b9e812a2764ef360885fdc2c2612`.

## Natural source shape and complete owner

The selected C emits **145 words /frame176**, with **121 directly equal bound
words**. Declaring the real returned-object local before the descriptor and
payload restores all retail homes: payload at entry-136, descriptor at
entry-128 and the returned-object spill at entry-4. The first complete screen
had the same length/frame but the three real locals occupied different homes;
it was not adopted. Ordering the independent phase and scale store pairs then
recovers their original order.

**24 expected-word/binding rows** normalize the remaining integer constant
schedule and scratch allocation. Every relocation is unchanged. There are
**zero inserted or omitted words**, no frame repair and no FP operation or
ordered FP-memory change. No dummy local, physical-register binding, new
compiler profile or assembly body replaces the semantic C.

Both complete padders equal an independent original-assembly substitution.
The single neighbor, all **five prior owner guards** and pools remain fixed.
The existing recipe is **three stages /one IDO compile**, O2/g3 MIPS2/o32.

The raw audit covers all text extents, zero gaps (8 before,0 after), every
relocation's unique function owner, complete symbols and string bytes, pools,
register records and their duplicated .options payload. GPR masks equal decoded
operands. The observed compiler FP-mask bookkeeping also reserves the odd
companion of a scalar ALU destination; new F6 arithmetic adds the conservative
F7 allocation bit. **F7 is not claimed to be an executed operand.** Other
register/GP fields remain fixed; .mdebug changes are explicit recovery metadata.

## Focused evidence

- **Guest:** **1,372 cases /4,116 executions** compare original, raw and final
  streams. Complete registers, memory, calls and access traces agree. Tests
  visit141 root words, all15 wrapper words and all11 actual memcpy words.
  Fourteen argument lanes, pointer return, both duration modes, optional vectors,
  flags, widths, output success/failure, provider changes and guest aliases are
  checked against independent descriptor/payload fields.
- **Native:** **1,312 cases per O0/O2/O3**, **3,936 executions**, with the exact
  constructor and actual C forwarding wrapper in separate SDK32 units.
  Strict aliasing, LTO and trapping UBSan pass. Scalar float arguments are
  finite and shift stays0..8; vector object representations are copied without
  arithmetic. Guest-only stack/interior aliases and12 unassigned descriptor
  bytes are not treated as portable native values.
- **Controls:**16 ordinary C changes compile and fail explicit observable
  checks: duration sentinel/default/direction/mode, vector flag bits, boolean
  bit, coefficient, field04 lane, step, ratio, resource, slot, payload scale,
  angular-vector source and returned interior pointer. No signal-only or
  compiler-shape rejection counts as a functional negative.
- **ABI:**11 SDK layout pins and eight effective type/layout/arity rejects
  under IDO and native32. The descriptor has **112 assigned /12 retained bytes**;
  the payload assigns all8 bytes. Native checks observe only the assigned
  fields; complete guest state comparisons include retained copies literally.
- **Objects:**144 guard controls through both padders, **20 independent GNU
  links**, four layouts, three symbols and signed HI/LO carry seams. **247
  access-cut pairs**, maximum98 accesses, compare complete original/final
  fault-prefix states and instruction/delay-slot identity. Portable C fault
  order and hardware/gameplay acceptance are not claimed.

## Whole image and repeatable tools

Actual isolated Make, the independent1,454-input original-substitution link
and a literal whole-ELF predictor agree. The **446 changed bytes** are **424
code bytes +22 completely accounted metadata bytes**, including three symbol
permutations. There are **zero exclusions or ELF growth**. All1,454 other
objects,5,947 other named functions, conversion rows, addresses and the protected
**189,088 bytes /720 owners** remain unchanged. Production reproduces:

`fd02761dedf39b8750589b59d6f0c40e6195242c3690be587c3d3d4c1d8dfa0e`

The public task has **13 canonical-LF files /eight tests**. Fresh embedded and
owned second-tools namespace runs before and after installation recompile the
complete owner and repeat raw-section, table/ABI, guest, native, semantic-negative,
guard, rebase and access-cut checks. The image predictor is recomputed; actual
Make and the independent link are explicit pinned receipt reuse. Shared32-check
smokes pass in both namespaces; **10,151** unchanged helper/fixture fingerprints
are fresh. Prior broader unchanged suites are explicitly reused.

```sh
CBFD_CONSUMER_ROOT="$PWD" \
CBFD_PHASE_MODEL_CONSTRUCTOR_151B6010_OUT="$PWD/conker/build/game-next-function-151b6010-n316-private/new-replay" \
python3 -B -m unittest tools.tests.test_game_phase_model_constructor_151b6010_match -v
```

Private qualification is read back in `private-qualification-v23.zip`,312 members,
SHA256 `47955b8db18272739ea8fe8db5eeac2dfdd7f2d986ab651eaf6119e07cf0b78c`.
Later banks retain production, namespace, graph and commit evidence. The real
tools sibling's HEAD, dirty status and358 protected hashes are preserved.
No host build, launch or Release change occurs. Tools are committed before
the consumer pin, without pushing. Root README receives aggregate rows only;
Graphify reconciliation retains prior IDs and is explicitly scoped.

Continue with the untouched **`func_15036CE8`** in `generated_64120`, leaving it
uncredited until its own full qualification and production gates pass. Keep
the90% goal and final symbol/span inventory audit open.
