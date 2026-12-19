# Note 3332 â€” Trigger contact dispatch

The guard-assisted match covers `func_150A11C4`. The production recount leaves 231 Game functions.

The camera interpreter calls this routine with an actor. It checks cached regions and forced contacts across three 64-bit masks, selects a region by priority, updates contact history and dispatches record commands. The camera declaration now returns void. The selector `func_15080500` takes the fifth argument stored in the call delay slot at 0x150A1C10. It ignores that field. Its 5,312-byte object stayed identical.

## Match boundaries

The paired IDO compile uses `-Wo,-rege,7` in the generated assembly slice rule. The raw 224-byte frame, 27 calls and both switch tables fit the original layout. 314 of 759 linked words match directly. The ledger has 447 checks including relocation changes. Adding 36 switch entries shifts the compact table for `func_150A25D4` by 144 bytes. Only its expected input at +0x34 changes, preserving the emitted instruction. All 27 neighboring functions and 173 neighboring relocations stayed fixed.

The padded function matched 759 words and 89 external relocations. Twelve link placements included biases 0x4F48 and 0x4F5C to check high-half carry. Both stale-word and stale-relocation controls failed as intended. All 12 internal-label and PC16 tests passed under WSL.

## Behavior and limits

Four guest suites ran 2,048 cases each with no differences. A 640-case trace covered the branch outcomes and switch destinations. Seven negative controls detected changes. Native checks used 2,048 fixtures at -O0 and -O2. The selector was separately checked over 2,323 cases with four fifth-argument patterns. Most external calls were mocked. Path checks assume stable nonaliasing inputs, valid tables of at most 192 records and no exceptions. A retail prefetch can read a discarded mask on a skip.

For actor slots below 16 the routine reads saved contact history. For higher slots retail can consume prior stack contents at sp+0x80. GCC builds require a host implementation of `triggerPreviousMaskAtStackOffset`. No PC port or gameplay acceptance is claimed.

## Production evidence

Isolated and production Make each ran five compiles. Their maps agreed and both ELF files matched the independently predicted SHA-256 `81959a0010567ba7225f5f6253279cbcb3bc2cc55c90324380c72e7d69f99194`. All 1,454 other objects, 5,947 unrelated functions, 189,088 protected bytes across 720 owners and all progress CSVs stayed unchanged. A repeat dry run planned no compiler work.

Total 5,295 / 5,526 (95.82%). Game 4,622 / 4,853 (95.24%). Init 492 / 492 and Debugger 181 / 181. Zero address drift.

The end comparison in `func_150A2864` now uses the address of the shared pointer symbol `D_800D3270` instead of a conflicting array declaration. Its emitted code is unchanged. The scoped Graphify refresh checked 39 definitions across three files and retained all 113,391 prior node IDs.

## Next candidate audit

In `conker/asm/D4450.s`, `func_150A70C0` spans 66 words through 0x150A71C4. As [Note 2970](2970-game-interior-label-inventory-and-retail-layout-reconciliation-20261210.md) records, `func_150A717C` is an interior label. Three quadrant branches jump there with live FPU state. Keep the two labels together.

The routine adds a scaled, rounded wave displacement to the signed halfword at offset 2 of each 16-byte vertex, using the fifth argument as the source array. The lookup folds an 8-bit index around the quarter-wave table at D_8009A220. It advances the phase at offset 0x10 by the signed byte at 0x12 and masks it to 12 bits. The loop checks its end after writing. Check positive counts, FCSR rounding and aliasing at call sites before attempting a C replacement. The unusual pre-frame store and trapping arithmetic suggest handwritten assembly. No matching credit was added for this routine.

## Candidate tests

The direct call in `func_15177A94` at 0x15177C20 passes the indexed destination at s2+0x20, unsigned halfword count at s2+0x16, wave state at s0+4 and byte indices from s0+0x24. Its delay slot writes v1 at sp+0x10. The two reaching loads select the pointer at v0+0x28 or the indexed pointer at v0+0x20. The call site alone gives no positive-count guarantee.

Private run N714 used the 264 retail bytes at ROM offset 0xD4570. A C candidate folded the byte index minus (phase >> 4) at 64, 128 and 192, then applied nearbyintf to the scaled table value. The first 1,024 guest fixtures used default rounding. Another 1,024 set FCSR explicitly across all four rounding modes. Both sets matched the native Y outputs and phase at GCC -O0 and -O2. Cases included in-place and separate buffers, counts 1, 17, 127 and 256, synthetic table entries and finite amplitudes. The guest harness checked untouched destination bytes and wave state. Mutations to rounding, phase shift, quadrant index, phase step and source selection each failed. These checks do not cover exception flags, arbitrary overlap or zero counts.

With IDO -O2 -g3 -mips2 -Wo,-loopunroll,0 the plain cast emits 60 instructions including trunc.w.s at +0xB8. Retail uses cvt.w.s at +0xC0 and respects FCSR. The cast fails the behavioral control. Intrinsic probes for rintf, lrintf, nearbyintf and roundf all emitted calls and required 88 to 90 instructions. Keep the semantic candidate private. The next compiler test needs an inline conversion that respects FCSR before schedule work is useful. No ledger or production source changes.

## Compiled wave candidate and remaining queue

N714 follow-up. A private IDO candidate rounds the single-precision product by adding and subtracting a double with magnitude 1.5 times 2^52 and the same sign as the product. The sign matters for negative fractions under round-toward-zero. A volatile double intermediate separates the operations. With loop unrolling disabled, the linked candidate uses 66 instructions and a 32-byte frame. Only word 64 (the return jump) is identical at the retail offset. The different control flow, stack traffic and floating-point operations rule out treating the difference as register scheduling.

Compared linked MIPS against retail on 1,024 mixed fixtures and 1,024 more covering all 256 indices per case, phase buckets, half steps and adjacent float values under four rounding modes. Destination and phase checks passed. The second output stream hashed to `9ab46739cf7fe9828c4a3e99e5256d7651b6e3b332357922d36caea0b0e1f429`. A different fold that mishandled angle 192 failed the mixed test. These checks do not prove FCSR status, scratch registers, stack side effects or exceptional conversions. No raw instruction replacement is proposed.

The production ELF hash still agrees with the previous recount. All 231 differing slots were checked against their ROM ranges. Screening for internal absolute jumps, trapping integer arithmetic and cvt.w identified `func_15198570` as the shortest remaining candidate without those patterns. This is a prioritization heuristic.

N715 rebuilt the N384 flamethrower collision draft in the current generated_1C2C60 owner. The default profile gives 146 words and a 160-byte frame versus retail 151 and 160. Retail retains the actor stride 812 in s6 and generates two division checks. IDO loads it into at and omits both checks. Pointer subtraction, mutable locals, explicit register locals and the docopy option all retained that difference. Register limits 1 through 10 and the tested allocation and motion options did not recover the checks. Investigate constant lifetimes at the conditional event call before further scheduling work. Neither private experiment earns matching credit.
