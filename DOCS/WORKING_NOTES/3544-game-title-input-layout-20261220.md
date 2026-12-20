# Title input layout and isolated link

Tools commit `1ef63014` continues [Note 3543](3543-game-title-input-candidate-20261220.md). The experimental callback now uses separate roster and fade counters, a signed 16-bit countdown and an explicit mode switch. The temporary owner declares `void func_1500764C(void)` before its earlier use.

| Measurement | Previous | Current | Retail |
| --- | ---: | ---: | ---: |
| Words | 547 | 563 | 563 |
| Frame bytes | 48 | 64 | 64 |
| Equal resolved words at the same offset | 22 | 289 | 563 |

All 12 switch entries resolve to their retail destinations. The 21 helper calls retain their order. The five displaced calls are at these zero-based word positions.

| Retail | Candidate |
| ---: | ---: |
| 53 | 56 |
| 94 | 95 |
| 375 | 374 |
| 382 | 381 |
| 392 | 391 |

## Behavior checks

Run under WSL from the repository root with IDO, MIPS binutils, Unicorn and GCC available.

```sh
python3 -B tools/tests/game_title_input_151de8f0_guest.py
python3 -B tools/tests/game_title_input_151de8f0_native.py
```

All 1,512 guest comparisons passed, including 200 additional countdown cases. Both deliberate faults were detected. Native tests at -O0 and -O2 covered consecutive frames, repeat inhibition, fade and confirmation timing, both confirm buttons, six submenu callbacks and a single transition. The tests use controlled helpers. Gameplay remains unverified.

## Private link

In the isolated owner only, bind the HI16/LO16 pairs at 0x754/0x75C and 0x7B0/0x7B8 to jtbl_800AB960_game. The second pair uses addend 0x18. Account for 0x30 bytes of added tables in the expected load at func_151E22BC+0xBC and remove that shift at func_151E2404+0x80. All 59 other owner functions and their relocations agreed after padding.

The isolated ELF matched the prediction using the independently resolved candidate bytes and updated symbol size. All 5,925 other function symbols checked retained their bytes and addresses. All 189,088 protected bytes across 720 owners matched.

- Production SHA-256 `56c13ed1d8603e281fc3cddebdc95e6c4bc0d53dd2162b3544644e174f6ad830`
- Experimental SHA-256 `f913d5063cdeb9bcbafe29328499a6364788c1ac28b8a19513c50975a7d9f471`

The candidate still differs from retail in 274 words. Work on initialization through call 53 first, then the later three-call block. Keep the production source and ledger unchanged until matching and production validation pass. No credit awarded.
