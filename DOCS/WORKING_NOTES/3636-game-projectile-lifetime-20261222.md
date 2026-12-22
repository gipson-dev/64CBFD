# Projectile lifetime callback - 2026-12-22

[func_151C1180](../../conker/src/game/generated_1ED0F0.c) replaces the assembly reference at ROM 0x1EE630. Its 252-word slot matches retail after 25 guard entries. The compiler alone emits 249 words and the original 232-byte frame.

## Callers and control flow

The word at extracted offset 0x22E398 selects func_151C1180 for slot 10 of D_800898B0. The [actor lifetime dispatcher](../../conker/src/game/generated_15F680.c) uses actor byte 0x71 to select this table entry and expires the actor on a zero return.

The segment query uses speed times the smaller of remaining time and frame duration. The optional callback from [Note 3635](3635-game-segment-callback-return-20261222.md) runs first. A callback hit submits the point effect and returns zero. A nonzero segment length enables a second trace, where a collision code of at least two submits the world effect.

With neither early exit, the actor advances by velocity times frame duration. The timer can emit a delayed effect. On expiration a stored collision code of one triggers the oriented effect. Otherwise surviving actors update the optional integer coordinates and floating-point follower position.

## Scheduling and guard removal

The comparison below uses compact offsets before any insertions.

- +0x108 adjusts the early exit displacement by three instructions.
- +0x114 through +0x148 and +0x158 through +0x164 use 18 checks for trace argument scheduling. Retail leaves two latency slots empty and loads the first velocity component on the zero-length branch-likely path. IDO instead moves the first delta load and several argument setup instructions ahead of the branch. The three insertions recover the original extent. The trace call and its argument values are unchanged.
- Six checks at +0x2CC, +0x354, +0x358, +0x364, +0x37C and +0x394 keep the attachment pointer in v1 instead of v0. The final follower uses v0 in both versions.

Each of the 25 guards rejected a changed expected input in isolation. Disabling cross-block scheduling in an isolated IDO trial restored the word count but left 53 raw differences. The production compiler settings remain unchanged. Future work should isolate the branch schedule and the six attachment register checks separately.

## Validation

The unguarded candidate was independently relocated and compared with retail across 2,304 paired MIPS executions. A further 2,304 pairs ran through func_151321D0, the actual callback table, the registration routine and the segment wrapper. Controlled callees captured effects and expiry. Cases covered zero displacement, callback success and failure, four collision codes, timer boundaries, both emission states and all attachment combinations. The native 32-bit suite exercised 4,608 calls across -O0 and -O2 and rejected ten deliberate mutations. These are execution checks with controlled dependencies. Visual behavior remains untested.

The production comparison checked all 1,475 inventoried objects, the linked ELF, the map and 189,088 protected bytes. All were unchanged. Only the language of func_151C1180 changed in the combined and Game progress reports.

- Final object SHA-256 `8ab42498c2f33559ac26a1881bb0c954d492ecec821327c9c52e7063f1ed806d`
- Final ELF SHA-256 `35e1e594002c62fc85efbec06c60e779cf85f41a0d42d72d5c655b28586ed4ab`
- The [US verifier](../../scripts/verify-us-rom.py) confirmed the extracted image and every byte of the 67,108,864-byte cartridge, SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,529 converted functions match with zero drift. The guard ledger grew by 25 entries.

## Next target

func_151C0698 is the last assembly entry in this file. Its 669-word slot begins at ROM 0x1EDB48. The direct calls at 0x150701A0 and 0x150704CC come from func_15070144 and func_15070300. Check the six arguments against the struct198 record and the 0x308-byte frame. The call to func_151C196C is at 0x151C0A1C.

The spawn path passes the packet at sp+0xCC to func_15132A4C with size 0xD0. On success it copies 0xD0 bytes from sp+0x148 into the new actor at +0x170. That agrees with the size and location of Projectile151C1180. Reuse that type to check the producer against this callback.
