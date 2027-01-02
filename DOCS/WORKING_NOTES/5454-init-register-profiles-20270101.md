# Init register allocation trials

At 35ce20b80, the unchanged init_B1B0 owner compiled twice with identical
control bodies and relocations. The [profile results](5454-init-register-profiles-20270101.csv)
compare the compact object against the control with the existing ledger
applied. Each differing word or binding counts once. A -1 marks a different
function size, excluded from the minimum.

| Routine | Control differences | Retail size out of 392 | Best at retail size |
| --- | ---: | ---: | ---: |
| func_1000B3D4 | 3 | 1 | 87 |
| func_1000C7E8 | 20 | 390 | 35 |
| func_1000D2F8 | 9 | 0 | n/a |
| func_1000E17C | 18 | 53 | 90 |
| func_1000E934 | 2 | 288 | 13 |

The trials used Make's assembly preprocessing and IDO command with temporary
paths. Combining each of the 48 single options with the existing loop-unroll
argument reproduced all 48 score vectors. Keep the owner profile unchanged.

A separate isolated func_10001420 loop screen used regr 1 through 14,
rege 0 through 9 and either no extra switch, no_r23 or noprecolor.
Of 420 builds, 360 retained nine words. All 360 differed at six words
before relocation. The control and retail loops use different registers
for the address and cursor. Future work should target the address expression
and register lifetimes with the original compiler profile.

These private trials changed no production inputs. No matching credit,
new full build or runtime verification is claimed.
