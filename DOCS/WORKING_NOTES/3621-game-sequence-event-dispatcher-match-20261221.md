# 3621. Sequence event dispatcher, 2026-12-21

`func_1502460C` in `conker/src/game/generated_50D80.c` handles text windows, actor animation, camera settings and effect commands. It returns one when it consumes an event. Otherwise `func_1502A8A0` can try the next handler. The two call sites pass nine arguments, including the group flags saved before the object lookup.

## Matching and verification

- The US slot starts at ROM offset `0x51ABC`. IDO emits 2,032 words with a 344-byte frame. Of these, 1,827 match directly. All 82 calls and the 24 destinations of the command 108 switch are in position before guards. Only the dispatcher uses the additional `-Olimit 5000` object. The padder binds the existing `jtbl_80096B80_game` symbol.
- Tools commit `10b6d751` adds `experiments/game_sequence_event_1502460c_schedule.py`. Run it with the event compact object and US project ELF to regenerate the 205 guarded rows. It checks the register values used by branches, stores, helper calls and returns. The unguarded version reads the incoming channel stack slot before the null check. The retail version delays this read until the actor is present. The comparison assumes ordinary mapped memory and the o32 calling convention.
- The direct and guarded versions each passed 137,328 MIPS comparisons and 432 router cases using controlled helpers. The native 32-bit tests passed 48,678 cases at each of `-O0` and `-O2`. These include all 256 selector values for command 108. The effect helpers consume the low byte of the channel. Live gameplay remains untested.
- The linked function matches all 8,128 retail bytes. The other ten functions in the owner retain their text and relocations. Independent prediction, isolated Make and the production ELF agree on SHA-256 `79f140c2a9c03c23a0fef9606ed90e85231dd88bd72d7d98db9a4de12edbb0ab`. Checks covered 1,455 objects, 5,914 other functions and 189,088 protected bytes across 720 owners.
- Production totals are 5,506 / 5,510 overall and 4,833 / 4,837 in Game. The next shortest remaining Game routine is `func_15097A8C`. No host-port files changed.
