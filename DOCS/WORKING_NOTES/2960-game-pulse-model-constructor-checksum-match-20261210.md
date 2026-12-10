# Pulse model constructor and checksum C match - 2026-12-10

`func_151B5BF0` in [`generated_1E30A0.c`](../../conker/src/game/generated_1E30A0.c)
now matches all **169 retail body/slot words**, frame **200**, with no alignment
tail. Complete semantic C replaces its three-word zero-return placeholder.
The compiler emits **167 words / frame200**; **102 expected-word/binding rows**
normalize integer scheduling/allocation and retain the original two-word
unreachable return tail. There are no omitted words, new profiles, padding
locals, physical-register hints, frame changes or FP operation/order repairs.
**67 same-index bound words are direct**; raw C word identity is not claimed.

Fresh production is **4,929 /5,527 (89.18%)**, Game **4,256 /4,854 (87.68%)**,
Init **492 /492**, Debugger **181 /181**, zero drift and **598** still different.
The current90% threshold is **4,975**, leaving **46 accepted matches**. The
final **27 absolute-C symbols /progress-span inventory audit**, quaternion hold
and inherited-SP-4 deferral remain open. Only this constructor receives new credit.

## Recovered behavior and actual interfaces

The pointer-return constructor preserves14 minimum O32 argument lanes: required
position and rotation vectors, optional velocity and angular-velocity vectors,
base scale, field4C, signed16 duration, byte field60, unused32-bit argument8,
field04, byte shift, flag, slot and32-bit context. The unused lane preserves the
offsets of later arguments; no original direct caller was found. The complete
ROM census finds neither literal JAL callers nor aligned pointer literals;
computed callers and a broader original caller contract remain unestablished.

The real descriptor has124 bytes,112 assigned and12 retained; the phase/base
scale payload has8 fully assigned bytes. Their homes are entry-128 and entry-136,
with the returned-pointer spill at entry-4 and saved RA at entry-172. The
coefficient `D_800AA430` is a live float with initial bits **41C5999A**. The
descriptor starts with flags **B908**, or **B988** when duration is not-1.
Duration-1 becomes300; otherwise the signed halfword receives duration+step.
Step is256>>shift, and the final ratio is255/step. Optional vectors set bits20
and40; the flag sets bit1. The descriptor resource is **2**, independently of
the factory's separate argument **3**. The dispatch byte is **5**, and field66
is **2**. The final source retains the original unknown field names.

The original checksum scans86 words over **[15002FB4,1500310C)**. For each word
it adds modulo32 bits and shifts the running sum left once. Any result other
than **80D2D760** sets `D_8008FDA8` to byteFF; success leaves the byte unchanged.
The captured retail and current production input words are identical, SHA256
`2f9ea88fb14379ce3f10ff070199633db476a6d1e3a1a3667fe247bea38e2ec2`, and both
produce80D2D760. `func_15002FB4` uses its existing **void(s32)** declaration.
Its86-word body is read as checksum input, not executed by the constructor
tests; its six transitive calls receive no new execution or matching claim.

The actual15-word `func_15132A4C` wrapper inserts NULL state before entering
the256-word resource core `func_1513264C`, which remains unmatched, bounded,
unexecuted and uncredited. Successful creation executes the original11-word
memcpy to copy the payload to child+170, then returns the created base pointer.
The static25-entry `D_800898B0` table selects the unchanged78-word update
`func_151B5E94` at index5. Descriptor61 becomes actor71 through the resource
core's existing124-byte copy, then the captured lifecycle dispatcher uses that
byte for lookup. The update and119-word lifecycle body are captured and
inspected; their execution is not claimed by these constructor tests.

## Source, object and state qualification

The two-word tail is retail **JR RA; NOP** after the reachable epilogue. No
branch targets it. Two individually checked epilogue anchors preserve the live
JR/NOP and append the unreachable return sequence. They add no live behavior.
Both complete-owner padders equal an independent original-assembly substitution.
Both raw/final neighbors, all7 previous guards and final pools remain unchanged.
Every raw text byte, zero gap, relocation, named and unnamed symbol, string,
section header and register-mask field is accounted for. `.reginfo` and
`.options` change only as justified by actual GPR operands; FP masks are fixed.
There are no added pools or table allocations.

- **Guest:**1,396 cases /4,188 executions compare original, raw and normalized
  complete exit states and ordered access/call traces. Tests exercise163/169
  retail words, all15 wrapper words and all11 memcpy words. The four exceptional
  divide-check words and two unreachable tail words remain preserved, without
  an execution claim. Checksum success and two failure fixtures, all14 lanes,
  optional-vector aliases, provider clobbers, retained bytes, payload and return
  are independently observed. Shift32/33/40 and stack/interior aliases are
  guest-only probes; the public C divisor domain is shift0..8.
- **Native:**1,336 cases/profile at O0/O2/O3,4,008 executions, separate SDK32
  units, strict aliasing, LTO and trapping UBSan. The checksum endpoints are
  GNU-linked to an actual86-word u32 array and its one-past endpoint. This
  qualifies that native32 address view, not universal C executable-memory
  portability. Only assigned descriptor bytes are portable expected values.
- **Controls:**21 ordinary C semantic mutations compile and fail explicit
  observable checks, including checksum combine, shift, bound, comparison and
  failure flag. No signal-only or compiler-shape rejection is credited.
- **ABI:**11 SDK size/offset pins and8 effective type/layout/arity rejects
  across IDO and native32. The final checksum function declaration agrees with
  its existing source; the ABI-only declaration correction preserves every raw
  function word/binding and both complete padded owners.
- **Objects:**612 guard controls,20 actual GNU links,4 independent layouts,
 6 bound symbols and signed HI/LO carry seams.506 access-cut pairs, maximum184
  accesses, compare complete original/normalized fault prefixes and exact PC,
  instruction and branch-delay identity. Portable C fault ordering, hardware
  FCSR behavior and visual/gameplay acceptance are not claimed.

The initial related-constructor trial used descriptor resource3 and was rejected
before adoption; its byte-normalized output alone did not establish semantic C
agreement. The selected source uses resource2 and passes the independent guest,
native and effective resource control. A first private tail manifest attempted
unsupported multiple insert words; it was rejected. The accepted version uses
the existing single-word insert format, with no shared tool changes. A copied
update-table fixture initially compared the old index6 target and was corrected
to the independently captured index5. Failed trials and partial outputs remain
banked; they are not passing qualification evidence.

## Whole image, repeatability and continuation

Actual isolated Make, the independent1,454-input original-substitution link and
literal whole-ELF predictor agree. **540 changed bytes =499 code+41 accounted
metadata bytes**, including2 exact symbol permutations. There are zero
exclusions or growth. All1,454 other objects,5,947 other named functions,
conversion rows, addresses and protected **189,088 bytes /720 owners** remain
fixed. Production reproduces SHA256:

`6255f19d4262f091b3e27fe130f235ef4713286e3e4afa0ac8a1edb60f84cfc9`

The public task has13 canonical-LF files /8 tests. Fresh embedded and owned
second-tools namespace runs before and after installation recompile the full
owner and repeat ABI/table, section, guest/native, semantic-negative, guard,
rebase and access-cut checks. The image predictor is fresh; actual Make and
the independent link are explicit pinned receipt reuse. Shared32-check smokes
pass in both namespaces;10,178 unchanged helper/fixture fingerprints are fresh.

```sh
CBFD_CONSUMER_ROOT="$PWD" \
CBFD_PULSE_MODEL_CONSTRUCTOR_151B5BF0_OUT="$PWD/conker/build/game-next-function-151b5bf0-n318-private/new-replay" \
python3 -B -m unittest tools.tests.test_game_pulse_model_constructor_151b5bf0_match -v
```

Private qualification bank:428 independently read-back members,
`private-qualification-v23.zip`, SHA256
`4f29048c40f0040a25556ea64345ddcf8cf8f4b5c7dc1009d2d913cb9552dfa6`.
Subsequent banks retain production, namespaces, graph and commits. The real
tools sibling HEAD, dirty state and358 protected hashes remain preserved.
No host build, launch or Release change occurs. Tools commit before the consumer
pin; no push. README receives aggregate rows only. Graph refresh retains all
previous IDs and annotations and is explicitly scoped.

Continue with untouched **`func_150BD740`** in `generated_E8C10`; it remains
uncredited until its own original-interface, source, object and production
gates pass. Keep the90% goal and final symbol/span audit open.
