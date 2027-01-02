# Blended endpoint additions

[advanceBlendedEndpoints](../../conker/src/game/generated_1BA1D0.c#L1259)
(`func_1518EF54`) emits all 65 words directly. Assigning each saved
coordinate to a local in the final addition keeps the product first
and the base coordinate second. This preserves the position reads
and the multiply before addition. The only changes to the selected
raw output are the source operands at words 51, 57 and 61. Both
timestep references are unchanged.

The [verifier](../../scripts/verify-blended-endpoints.py) requires exact
compiler bytes and an empty guard list. With `--replay`, the five tests
passed 7,568 guest cases per body, 1,584 overlap cases across 88 aligned
layouts, 288 caller phases and 185 fault prefixes. Native UBSan replay
covered 4,096 direct and 4,096 callback cases each at O0, O2 and O3
with 16 negative controls. Guest NaNs are compared by classification.
No hardware floating-point flags or gameplay were tested.

Across all three owner profiles, each neighboring function retained
its bytes and relative bindings. The unused copy of this routine in
the no-redundant-store profile grew from 264 to 276 bytes, shifting
later offsets within that temporary object. Make selects only
`func_151918BC` from that profile. The fitted object is identical.
The staged link preserved the ELF and binary, and the map matched
after adjusting private paths. The production build preserved all
1,502 tracked object hashes and the complete US ROM.

Game reaches 4,585 direct functions. The project has 5,220 direct
matches and 699 guarded functions with 64,853 rows.
