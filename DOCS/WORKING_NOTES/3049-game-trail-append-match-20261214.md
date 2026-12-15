# 3049. Trail samples in `func_151D15D0`

On 2026-12-14, N409 replaced the zero-return stub in `conker/src/game/generated_1FA770.c`. The 235-word slot at `0x151D15D0..0x151D197C` (end exclusive) matches the US ROM. IDO produces 189 matching words directly after binding. The padded object matches all 235 words.

## What the callback does

`func_15147740` dispatches through `D_8008A23C[17]` at `0x15147820` and tests the return at `0x1514782C`. The pointer at `0x8008A280` corresponds to ROM offset `0x22ED40`. The callback returns one even when the clock is stopped. Only a positive `D_800BE9E4` advances the ring.

The routine copies the linked owner's position, sets flag 4 and appends a 40-byte record. The stored segment length and the XZ length used for the inverse are distinct. A stationary point receives a unit inverse and a zero normal. The record retains the old phase, then the owner advances by the stored segment length times 21.85. The call at offset `0x130` passes the new phase, 8192 and zero to `func_15144528` in `$f12`, `$f14` and `$a2`. The upper endpoint is inclusive.

The signed write cursor wraps at the unsigned capacity. Colliding with the oldest point consumes that slot. With three or more points and two nonzero segments, the routine smooths the previous normal using the points on either side. A squared length of at most 0.0001 clears that normal. The declarations expose the shared record's inverse length, phase and normal without changing its stride or the clipping callback.

## Verification

- The existing three-stage IDO recipe preserves the 120-byte frame and 51 neighboring functions. There are no inserted words, omitted instructions or added assembly providers. The generated padder reproduces the original substitution object byte for byte. The layout padder has identical function bodies and bindings. All 517 earlier owner guards remain in place.
- Four expected-word checks bind the two new constants to `D_800AB0A8` and `D_800AB0AC`. The other 46 checks cover two independent initializations, the `v0` and `v1` assignment in the joint calculation and scheduling the return after the final store. The proof derives these changes from the raw instructions. It preserves the unconditional branch and every branch displacement. All 50 stale guards stop assembly.
- Fifteen GNU links cover five placements of the compiler output, original and padded objects. All 235 single-word mutations, 21 wrong bindings and four dispatcher or helper mutations were rejected.
- The guest replay made 2,082 complete runs and 1,407 interrupted runs across the original, raw and padded streams. It exercised the full 100-word dispatcher as a caller and connected the original 28-word phase helper. The accessible paths visited 234 words. Word 226 is a duplicate zero-load skipped by the normal path and the branch-likely path, which loads zero in the delay slot instead. All 29 external store mutations were detected. Raw and original accesses, memory and calls agree. Padded and original machine states also agree.
- The SDK32 harness ran 320 fixtures directly and through the actual C dispatcher and helper at three optimization levels with strict aliasing and UBSan traps. All 1,920 entries passed. All 24 altered controls failed as intended.
- Production Make rebuilt one owner. The complete ELF matched the private build, independent substitution link and prediction. Of 701 changed bytes, 699 were in this function and 2 in metadata. All 5,947 other named functions, 1,454 other objects, 189,088 protected bytes across 720 data owners and conversion rows stayed fixed. No image exclusions or symbol permutations were needed.
- Both embedded and isolated sibling replays passed seven focused tests. The shared check compared 11,223 unchanged helper and fixture fingerprints. Prior broad suites were reused. The separate tools checkout retained its 358 local changes. The scoped graph refresh checks the dispatcher registration, the direct helper call and retention of every prior node ID.
- The sampled host scene still has an empty generated body. Its active build provenance remains unverified. No host files, Release artifacts or saves changed. Gameplay and hardware behavior remain untested.

## Evidence and handoff

Local evidence is under `conker/build/game-next-function-151d15d0-n409-private`. The Make report uses the count from the built guard CSV. The original report with a stale count of seven is retained separately.

Production ELF SHA-256 `b4bda7aaecac0ddf7ca7e614da0288d8640618f16ddcbda1cbae3de6d0425a85`

Private evidence archive SHA-256 `2724ea5c74b9ca6e757aab3b09f7409a415497792821f3b9926bca0d547ec827`

Total **5,009 / 5,527 (90.63%)**, Game **4,336 / 4,854 (89.33%)**, zero address drift and 518 still different. **242 more** exact functions reach 5,251 and the 95% goal.

Seven zero-return stubs remain in this owner. Start with `func_151CEC54` at selector 15 in the same table. It has 298 differing words in a 307-word slot, a 176-byte frame and two verified exact providers, `func_151CEC10` at offset `0x84` and `func_15143E64` at `0x1C4`. It receives no credit yet. Earlier private holds remain open.
