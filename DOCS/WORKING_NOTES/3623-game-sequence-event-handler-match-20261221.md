# 3623. Middle sequence event handler, 2026-12-21

`func_150265CC` replaces the zero-return stub in `conker/src/game/generated_50D80.c`. The router `func_1502A8A0` calls this handler after `func_1502460C` declines an event. Returning zero lets the router try `func_15029BB8`. The handler covers sound, fades, actor motion, animation and effects. The ninth argument comes from the unsigned sequence ID byte in `D_800C35E8`. The router preserves it across callbacks and stores it at outgoing stack offset 0x20 in the call delay slot.

## How the match was produced

The US slot starts at ROM 0x53A7C and spans 13,804 bytes. The IDO event profile with `-Olimit 5000` emits all 3,451 words with a 0x750-byte frame. **1,709 words match directly at their linked offsets. The other 1,742 require guarded changes.** The final match depends on this ledger.

Tools commit `b8bce530` provides `experiments/game_sequence_event_150265cc_schedule.py` and its adjacent JSON plan. Pass the event compact object before padding to reproduce the CSV rows. The retail-derived plan pairs 3,377 instructions, adjusts scheduling, register fields, branch targets and four table offsets, and spells out 74 local instruction changes. The tool checks the raw code and relocation digests, all 335 relocations as a multiset, and the order of all 183 direct calls. This reproduces the schedule without reading an ELF or ROM.

## Checks and limits

- Expression comparisons covered all 183 calls under controlled helper and memory assumptions. The tests included 2,048 command 0x1A cases and 640 paired debris cases using the linked debris helper with its dependencies stubbed. The x86 checks ran 1,536 cases each at O0 and O2. Host bounds checks cover invalid selectors where the guest can read outside an array or reuse stack contents.
- The padder rejected 79 changed expected words and one changed relocation. The schedule tool rejected a changed instruction and three malformed relocation sets. All 91 jump-table entries, 15,412 surrounding owner bytes and 417 outside relocations were preserved.
- The independent image prediction, isolated Make build and production ELF agreed. The audit checked 1,455 objects, 5,914 other function bodies and 189,088 protected bytes across 720 owners. ELF SHA-256 was `aeec2b9530f76dc4b577dc1ea05fd79850454d19e33236e6890f6246f041f6a8`.
- These checks establish a guarded binary match. Full gameplay, arbitrary helper effects and invalid guest inputs remain outside the test coverage. No PC port or Release files changed.

The recount reached 5,508 / 5,510 overall and 4,835 / 4,837 in Game. The remaining differences are `func_1504CB98` (4,500 words) and `func_15065A5C` (4,837 words).
