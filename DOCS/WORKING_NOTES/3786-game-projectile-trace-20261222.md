# Projectile trace - 2026-12-22

func_151C229C calls func_151C43E0 at 0x151C26C4 with a stack-sourced time step. func_151C2734 calls at 0x151C278C with D_800BE9A4. Both test the return word for continuation. These are the only direct Game calls and the retail image has no aligned pointer to this routine.

Flag 4 enables the trace. The distance is speed times the smaller of remaining time and the requested time step. A zero distance skips the query. Flag 8 inverts one query option. A hit code of at least two forwards the target, original owner, projectile, point, normal and trace to func_151C2EF0 and returns zero. All other paths return one.

The local trace reserves the full space from stack +0x64 up to the owner spill at +0xD8. Its final 16 bytes preserve that spacing without assuming the trace provider writes them. The compiler emits 76 words with a 224-byte frame and two JAL bindings. Ten guarded words exchange v1 and t0 for the flags and continuation byte. The private comparison checked each changed register field and preserved all other bits.

Raw and padded MIPS each passed 1,024 direct cases and 1,024 at each caller's argument setup. The controlled query checked 15 arguments and changed the stored owner. The impact hook verified the saved owner and all five other arguments. Native SDK32 passed 65,536 cases per profile at -O0 and -O2 and caught mutations to the hit threshold, flag bit and time comparison. The tests did not execute the full callers, collision engine or impact effects.

The frozen 541-slot inventory has 315 assembly entries covering 252,704 bytes with 180 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,736 converted functions matched with zero address drift. Of these, 4,008 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
