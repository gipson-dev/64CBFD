# Descriptor resource constructor byte match - 2026-11-30

`func_15157010` in `conker/src/game/generated_183640.c` now matches all
**109 retail words**, with its original **64-byte frame** and no alignment
tail. Recovered C emits **105 words directly**; four exact expected-word guards
restore two independent cursor/index initialization pairs. They swap only
`OR S0,S3,zero` and `OR S1,zero,zero`, with disjoint destinations and no memory,
trap, frame, branch, relocation, insertion or omission changes.

Fresh production is **4,761/5,525 (86.17%) total**, **4,088/4,852 (84.25%)
Game**, Init **492/492** and Debugger **181/181**. There is zero address drift,
**764 different C functions**, and exactly **one new C match**. **212 more**
reach 4,973/5,525 and the active 90% goal. The preceding accepted checkpoint is
[Note 2784](2784-game-actor-snapshot-renderer-private-frame-recovery-20261130.md).

## Source, ABI and behavior

The complete function is VA `0x15157010..0x151571C4`, ROM
`0x1844C0..0x184674`, 436 bytes. Its canonical name and eight-word o32 ABI
remain intact: descriptor address word, selector, f32 scale, buffer record count,
opaque value118, extra byte count, u8 mode and owner word. The scale is carried
in A2 because preceding arguments are integer words. V0 returns the allocated
address word, or zero after allocation failure. Meaningful local names describe
observed operations; unknown field/global meanings remain opaque.

Descriptor flags choose kind54, kind91 for bit0x80, or kind76 for bit0x10;
bit0x80 has priority. Allocation adds0x120 bytes, then copies the88-byte
descriptor at node+0x10. The attachment provider's status remains ignored.
Two identity matrices at0x7C/0xBC are installed through reloaded attachment
pointers at0x3E0/0x3E4, followed by the original selector/scale setup call.
The constructor writes the record count, clears only byte0x100, stores value118,
clears four buffer words and the summary word, and conditionally allocates
buffers and a summary. The signed inclusive `D_80082FA0` bound is reloaded
after each buffer callback. It is not clamped to the four initially cleared
slots. No cleanup or null-attachment recovery is invented for the original
ignored setup status.

Provider source establishes the six-word resource allocator, seven-word
attachment setup, six-word selector/scale wrapper and the two buffer factories.
Five aligned JAL references are real original code windows; no literal entry
pointer is found. Eight-word setup/return windows at all five sites and the
complete32-word descriptor-copy wrapper execute80 times across four streams.
They check all arguments, returned words, wrapper failure/success paths,
post-constructor56-byte payload copying and saved registers. Two wrong-input
controls are rejected. The four other large enclosing callers are not claimed
fully executed.

## Qualification

- Both padders and the actual three-stage Make recipe reproduce all109 original
  target words. All25 raw/padded neighbors, references and initialized pools
  remain unchanged. The O2/g3/mips2/o32 profile and headers are unchanged.
  Existing owner CFE warnings are compared with the pinned selected diagnostics;
  no warning-free build is claimed.
- Sixteen independent GNU links cover four code/data placements and HI16/LO16
  carry boundaries. Symbolic evaluation proves both initialization pairs commute
  for arbitrary register values. Eight padder corruption controls reject stale
  expectations, duplicates, wrong relocation bindings and out-of-range offsets.
- 2,186 guest cases through four streams give8,744 executions and cover all109
  words, all256 descriptor flag bytes, allocation outcomes, dynamic bound changes,
  ignored setup status, helper mutations, aliases and incoming homes. Complete
  modeled lower-32-bit registers, FPRs, memory and access traces agree. All four
  streams agree at258 dispatched memory-access cut points. Six instruction
  controls change the independent reference result or required call arguments.
- Actual SDK32 C passes2,059 cases at each of O0/O2/O3, 6,177 executions,
  with strict aliasing, no inlining and UBSan traps. Layout/width assertions,
  exact call arguments/order and complete resource, child, alternate-child and
  descriptor digests are checked. Seven source controls fail. Two extra native
  argument-boundary cases are separately checked against original guest code.
  Native acceptance is finite, disjoint allocated storage; guest-only aliases,
  incoming homes, wrapping sizes and non-finite float payloads stay separate.
  Providers are bounded contracts, not execution of every allocator implementation.
- Independent original-ASM and candidate full links agree. A separate predictor
  reconstructs every ELF byte:333 changed instruction bytes and two function-size
  bytes, **335 total**, no growth, permutations or exclusions. The symbol extent
  changes28->436. All189,088 protected data bytes across720 owners retain their
  values and addresses. Four image controls reject unrelated or target changes.
- Both selected tools roots pass four fresh pre-install tests, eight total,
  with nine equal reports,332/333 imported modules and339 equal opened tools
  inputs. Only the verified empty namespace shim differs. Installed tests use
  actual production object/ELF words, the live C body and original caller windows;
  unchanged owner/image/rebase evidence is explicitly reused through21 snapshots.
  Shared root `make tools-check` passes. The real dirty sibling remains intact.

A negative control exposed an early fixture overlap between NODE and STACK,
which hid some output bytes from public comparison. The accepted fixture places
NODE at0x80000 and STACK at0x40000, asserts output observation, and passes the
corrected controls and complete reruns. Rebase classification was also corrected
so `memcpy` and `guMtxIdentF` receive code-region addresses rather than data
addresses. These diagnostic failures do not modify production.

## Production and continuation

Production compiles only `generated_183640.c` and equals the independently
predicted ELF. Both progress CSVs retain their conversion rows: this replaces a
previously counted C placeholder. Root README changes only its Total/Game
aggregate matching rows. Detailed narrative stays in this note. Exact raw
proposal bytes and Git's configured CRLF/LF serialization are checked separately.

Transient frozen inputs, source screens, guard derivation, guest/native/caller
receipts, strict image, selected-root closures and committed bank are in
`conker/build/game-resource-constructor-15157010-n134-private`. Reproduce the
focused suite with `python3 -m unittest tools.tests.test_game_resource_constructor_15157010_match -v`;
post-install suite is `tools.tests.test_game_resource_constructor_15157010_installed`.
The packet preflight is needed for the banked non-code phase.

Codex is the only writer. This routine uses zero Claude calls; the previous
renderer advisory is not reused as match evidence. Ten further cursor-type and
volatile-global probes do not resolve `func_151895F4`; that earlier frame screen
stays private and uncredited. A read-only check finds an instruction translation
in the old host sibling's `recomp_scene/donor_mtx.c`, but no active Git/build
manifest there. Host applicability remains unverified, with no host edits,
Release build, or launch.

Graphify is refreshed with retained old-node evidence; the refresh covers this
owner, the focused Python helpers and documentation fingerprints. It is not a
full-corpus extraction. Tools are committed before the consumer source/docs/pin,
and the committed checkpoint is replayed. Next screen `func_151669A0` while
preserving the unresolved renderer and other private candidates. The90% goal
remains active.

## Checkpoint replay correction

The first committed replay correctly refused a stale copied function ID in
the private native checkpoint checker. Its identity gate now checks this
manifest's canonical `func_15157010`, and the exact corrected checker hash is
repinned in both tools roots. The original committed bank remains immutable;
a separate replay bank records the tooling-only repair. Both selected roots
rerun the installed source/object/ELF, SDK32 C and caller tests. Six simulated
drift controls include the original wrong-function identity, stale HEAD,
live documentation/ELF changes, counterfeit bank data and corrupt graph gzip.
The production C, four guards, object and ELF are unchanged by this repair.

The next private `func_151669A0` screen now emits all108 retail words directly
with its120-byte frame and no guards. It remains uninstalled and uncredited
pending complete owner, ABI/caller, guest/native, full-image and production gates.
