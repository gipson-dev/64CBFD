# 3616. Position records and billboard vertices, 2026-12-21

The caller `func_1517DE5C` supplies the player center, a radius of 1,500, the camera angle and the view position. It ignores the return value. The recovered `void func_1517BBAC` sorts the records along the selected axis, searches for a starting record, checks distance and resource state, then runs the selected callback. A rejected record consumes no vertex slot. Accepted centers expand to four camera-facing vertices. The routine also advances the four animation counters per channel.

All three burst calls pass the full Y coordinate plus 68. Widening Y to `s32` in `func_15170500` prevents premature truncation in the caller. The burst routine's 740 compact bytes and relocations and its complete production object stayed unchanged.

## Matching evidence

- IDO emits 1,286 words in a 216-byte frame. Only 293 words match at the same offsets before scheduling. The 993 checked rows account for register allocation, spill slots, branch targets and delay slots, the split quad offset calculation and the order of the two width products. No words are inserted or omitted. The derivation in tools commit `f95359fe` uses the pinned compiler payload and relocation map. It requires no retail image.
- The padded routine matches all 5,144 bytes at US ROM offset `0x1A905C`. All 13 neighboring functions retained their bytes and relocations.
- The unguarded C passed 2,048 controlled MIPS cases and 4,096 cases exercising all four game callbacks with real sort, distance and trigonometry routines. Both runs reached all 20 call sites. The 32-bit UBSan replays at -O0 and -O2 each matched 7,027,034 bytes across 2,048 cases. Controlled helpers limit these checks to the replay environment.
- Independent prediction, isolated Make and production agreed on ELF SHA-256 `41b85788a49f62509eec228e2c9fa425b1e7ba1f04217ed808000f276abbc4f3`. All 5,914 other function bodies and addresses and 189,088 protected bytes across 720 owners stayed unchanged. The audit covered 1,455 link inputs. The build restored the ledger timestamp after checking the append and rebuilt both edited source files.
- Production recount gives 5,501 / 5,510 overall and 4,828 / 4,837 Game. All nine differences are in Game. This N64 change makes no claim about PC port gameplay.
