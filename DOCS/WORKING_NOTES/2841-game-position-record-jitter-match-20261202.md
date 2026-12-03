# 2841 - Position-record jitter callback C match

Accepted 2026-12-02. `func_1517B500` in `conker/src/game/generated_1A89B0.c`
replaces its zero-return placeholder with the complete four-argument position
callback. Its 122-word / 488-byte slot at VA `1517B500..1517B6E8`, prepared
`1A89B0..1A8B98`, is byte-exact, with frame `0x30` and no alignment tail.
The existing O2/g3/mips2/o32 profile emits all 122 operations. Sixty-eight words
are already literal matches; 54 expected-word guards change only derived GPR
fields. No instruction is inserted or omitted. This is a guarded semantic C
match, not a claim that the unguarded object is byte-exact.

Production: **4,816 / 5,525 (87.17%) total**, **4,143 / 4,852 (85.39%) Game**.
Init remains 492/492, Debugger 181/181; zero drift, 709 different. The active
90% goal requires 4,973 total: **157 more accepted matches**.

## Recovered body and ABI

The local `PositionRecord1A89B0` view has three signed 16-bit coordinates at
offsets 0/2/4, an unsigned table index at 8, a signed byte `unkD` at D, and a
complete 14-byte extent. Unproven fields keep offset names. No shared header,
compiler profile, layout, conversion row or caller-source change is needed.

1. Multiply the incoming counter by 3 modulo 32 bits, reinterpret the result
   as SDK32 signed, divide by 2 toward zero, and store it. The explicit unsigned
   multiply avoids signed-overflow UB. Reload the input index after that store.
2. Read the unsigned byte at `D_80095CE1[index * 10]`. If the scaled signed
   counter is at least that byte shifted by 8, subtract the shifted limit once.
3. Copy coordinates to the output in their original load/store order. Compute
   the signed distance `41 - input->unkD` after these stores.
4. At distance zero, call `func_151EF610` once, then reload the mutable signed
   byte and subtract the signed remainder modulo 8, plus 4. Otherwise call RNG
   twice, retaining the first result and original distance. Reload the signed
   byte only after both calls. Apply the second result's signed remainder by
   the positive distance magnitude, followed by an arithmetic right shift by 1;
   add/subtract that offset and the first result's signed remainder modulo 8.
5. Store the low byte, copy all three current coordinates again in order, and
   return the full word zero. The fourth `u8 *` parameter is unused by this body.

Signed remainder followed by arithmetic shift differs from division by 2 for
negative odd remainders. Distance is bounded by the signed-byte load: the nonzero
divisor magnitude is 1..169, so zero-divisor and INTMIN/-1 traps are unreachable.
The eight unvisited words in the execution corpus are the retained division
trap paths; the complete instruction/CFG proof includes them.

The sole aligned literal function pointer is prepared `231988`, VA `8008CEC8`,
in callback table entry 1 at `D_8008CEBC + 12`. There is no direct JAL to the
target. The original dispatcher `func_1517BBAC` JALRs at VA `1517C6E8`, prepared
`1A9B98`, passing `(record, output vertices, callerSP + BC, output + F)` and
consuming V0 in its subsequent BEQZ. Its separate constructor path uses
`D_8008CEB8` and six argument words; that is not this callback's signature.
The dispatcher remains a production C placeholder; only its original lookup,
argument setup, dispatch and continuation window are qualified here.

RNG's canonical ABI is `s32 (void)`. Its original 11-word GLOBAL_ASM body updates
`D_80091970` and returns a logical right shift, bounded to 30 nonnegative bits.
Connected tests execute those exact words. Opaque tests additionally allow full
signed results and mutations as a stronger fixture contract; they do not claim
that the retail RNG performs those mutations.

## Closed register proof and owner qualification

Words 0..21 are unchanged. In words 22..26, raw A3 maps to retail T1 and raw T1
to retail T2. In words 27..121, the ten temporary registers rotate by one.
The liveness analysis explicitly clones branch delay slots and applies opaque
call clobbers after the call's delay instruction. It checks 147 CFG states and
163 edges, injective live-in/live-out mappings, unchanged roles across both
segment boundaries, register uses/definitions, saved state and return ABI.
Changed roles are dead at the boundaries. All opcodes, immediates, calls,
branches, spill homes, HI/LO roles and relocation bindings remain unchanged.
Physical volatile-register/fault-context identity is not claimed for raw C;
both normalized streams are literal original instructions.

- All 13 other owner functions and pools are unchanged. Both complete padding
  APIs equal independently substituting the assembled original target within
  each API. Both APIs reject stale expected words. Five structural corruption
  controls reject wrong stride, threshold, branch, spill and store operands.
- Six actual Make stages reproduce original and selected owners under unchanged
  compiler recipes. The original padded object is reproduced byte for byte,
  and selected production padding equals the independently qualified object.
- Sixteen real GNU links across four carry-boundary placements independently
  place the data symbol and RNG helper. All 122 words and seven relocation sites
  agree across original, normalized C and both complete padders.

## Execution and linked acceptance

2,748 guest cases / 10,992 executions compare original, raw and both padded
streams. They cover all 256 signed-byte/index/limit bit patterns, wrapped counter
extremes, exact scaled thresholds, signed remainders, ordered coordinate copies,
mutable byte/coordinate/index/table/counter/output state, overlapping coordinate
and mixed-width counter/table aliases, four outgoing homes, and volatile GPR/FPR
clobbers. All public bytes, callback observations, calls, return and saved state
agree. Original and both normalized complete machine states agree. Each stream
visits 114/122 words; retained trap paths are structurally proved as above.

The count includes 144 executions connected to the exact original RNG body.
Another 96 executions run the real callback-table lookup, all four argument
words, JALR, saved loop temporary and return-value continuation. Instruction
access cuts add 174 original/normalized executions. The initial caller harness
checked last-executed PC instead of the next fetch boundary; its failed fixture
is retained, and the corrected boundary records the actual continuation fetch.

1,908 native cases / 5,724 executions pass at O0/O2/O3 with SDK32 field/width/
extent assertions, separate translation units, strict aliasing and trapping
UBSan. Real enclosing objects transport explicit numeric/endian representations;
all record/output/counter/table/RNG/marker and guard bytes and ordered provider
observations are checked. Same-coordinate-array aliases are valid native cases;
the broader guest mixed-width aliases are not claimed portable C objects.
Ten bad source variants fail at runtime: missing wrap, truncated negative half,
stale byte, swapped RNG results, either missing coordinate copy, narrowed stride,
exclusive threshold, unsigned byte load and wrong return. The overflow variant
traps under UBSan; the other nine return the fixture's mismatch code.

Independent original/C whole-image links equal an every-byte prediction:
**342 changed bytes = 340 code + 2 target-size metadata bytes (12->488)**.
There are zero symbol permutations or comparison exclusions. All 720 protected
owners / 189,088 bytes retain SHA256
`0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both tools roots run fresh pre-install and installed checks with equal reports
and closed dependency sets. The packet freezes 5,959 inputs / 5,545 snapshot
copies, 33 independent qualified artifacts, 3,815 twin dependencies and seven
task files. Shared tools-check and the actual production recount pass. The
root README receives only two aggregate row changes. Graph refresh retains old
IDs; tools are committed before the consumer, followed by committed-bank replay
and six process-local drift controls. Do not count the next private candidate.

Source SHA256 `43a24aaee29918d11ff369d18052d7fe0cb791e40739086b4c77763a94a51216`.
Padded owner SHA256 `3e4b6370b0d5249b513ca58c601e5cc0c019936a94bf5d66f73ac33e73e20ca6`.
ELF SHA256 `b9a32326dd97489ef9a7a05d23064f79f03766b1c5f52264943a49b5a461bc2a`.

Preserve parked N138/N147, handwritten exclusions, real dirty sibling tools,
saves and frozen host Release. No host changes or push. Routine Claude calls
and subagents zero. Continue ordinary Game matching; the 90% goal stays active.
