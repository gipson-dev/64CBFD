# Motion ring integration (2027-01-02)

Game callback `func_151CD674` (`integrateMotionRing`) now compiles directly to all 82 retail words after relocation. The new `conker/src/game/motion_ring.c` uses the same literal-unit build path as the adjacent sampler. It loads the limit before the entries, reads the cursor from the owner, integrates position before updating velocity, retires entries below the limit and clamps the first surviving entry.

## Verification

- Removed 50 ledger rows. IDO emitted the pair BE828F5D and BE028F5D in retail order. Native builds keep the original mapped data symbols. The fitted object now references D_800AAFC0 plus four for the second coefficient. The only changed text byte is that addend. The only changed relocation targets are its HI16 and LO16. The motion pool verifier checks the pair, including signed-low carry boundaries.
- Compared all 48 remaining raw owner functions and the three neighboring literal units, including their relocation maps and pools. Private ELF, binary and path-normalized map matched. Production Make matched the predicted owner object, the remaining 1,501 retained object hashes and all four production outputs.
- Bound the candidate against retail and checked all 82 words. The guest oracle visited 81 words in 2,297 finite disjoint-storage cases. Added 441 cases to the 1,856 standard cases using retail coefficients, all cursor pairs at capacity seven, count six, flags zero, velocity one, threshold zero, steps 0.5, 1 and 2 and initial positions -5, 0 and 5.
- Ran the same cases with the native mapped coefficient expressions at -O0, -O2 and -O3 under UBSan. Each profile rejected all nine adapted negative controls. The neighboring sampler and emitter checks passed separately.
- All 5,919 linked routines and the US ROM match. Debugger remains direct throughout.
