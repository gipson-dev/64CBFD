# 3328 — Camera vertical offset

`func_1512E140` computes a vertical eye offset relative to the focus point. It applies the ceiling limit, clamps to a camera range when both limits are set and uses the transition override when active. A reset snaps the offset. Otherwise the routine can defer the change or smooth it via `func_150495B0`. The final water check enforces a five-unit minimum above a valid surface.

## Stack-dependent behavior

The 80-byte retail frame uses sp+0x44 for a smoothing flag. The ceiling check writes it only when control bit 0x10 is clear and the actor's lower bound is below its upper bound. Skipping this block can leave a previous stack word at entry sp-12. The IDO path retains the original lifetime. With control bit 0x10 set, one fixture selected speed 2 and limit 3 with the word clear and speed 5 and limit 9 with it set, for the same target of 50.

The guest harness tested 4,096 fixtures with the initial word set to zero and one. The raw and adjusted objects agreed with retail for all 8,192 runs. Changing the word affected 1,180 fixture pairs. The guest reached 215 of 219 instructions. Indices 72, 90, 96 and 123 were not exercised.

The GCC path explicitly initializes the flag to zero to avoid an indeterminate C read. Native -O0 and -O2 reproduced all 4,096 zero-initialized records with a simulated smoothing helper. A nonzero prior stack word can produce different retail behavior. The native policy and camera behavior still need gameplay validation. The source retains retail assumptions about valid camera, actor and state pointers.

## Verification

IDO emits 219 words with 132 directly aligned. The 87 guarded changes hoist a floating zero before two likely branches, use the taken delay slots for the lower bound load and adjust floating registers. Two changes involve relocated words. All eight relocation sites were verified at five link biases. The padder rejected stale word and binding inputs. The final 220-word slot includes one alignment word.

Three calls in `func_15122170` and `func_15122980` remain present at their retail addresses. Four more retail sites in `func_15120158`, `func_15121C80` and `func_1512E8E0` are absent at those addresses in production. All 23 direct destination slots identified for `func_1512E8E0` in Note 3327 now match. Its own body remains a placeholder.

The independent prediction, isolated Make and production Make agreed on ELF SHA-256 `f43c9ec12a1bc18ea5cbdc76b34aa59c125b2d43f371e068a6ee3964ab2c4265`. All 5,947 other checked functions and 189,088 protected bytes remained unchanged. The regression suite passed 775 tests.
