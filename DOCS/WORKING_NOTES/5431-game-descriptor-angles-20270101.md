# Descriptor sampler angle stack slots

Starting at 502a8fd15, declare angle0 before angle1 in the spherical
case of func_1514470C (sampleDescriptorPosition). This preserves all
three separate random draws and the period read after the third draw.
The second angle now spills directly to sp+0x2C. Only the first angle
store and reload at words 176 and 181 need sp+0x30 corrected to sp+0x28.
The frame remains 152 bytes. All 14 relocations are unchanged.

A nested call trial reached one difference but read and assigned height
in separate arguments without sequencing. Reject that form. No new
guard-free function credit.

## Private source screening

Count only compiled groups with a validated control. Single statement
boundary changes gave 5,702 alternatives across 116 functions. The
declaration scan gave 2,954 across 123 functions and found the angle
swap. Adjacent assignment swaps gave 356 across 94 functions. The
func_151897A4 lead reduced 14 sites to 12 in a separate replay. Check
input dependencies and pointer aliasing before considering it further.
The sets overlap. Private files in asm-5443-private include layout.json
for declarations, joins.json and swap.json.

## Checks

- Tools 3d3e4c07 checks both original and replacement words against the
  retail slot. All 12 descriptor tests passed. The eight host methods
  also passed at O0 and O3 in addition to O2.
- Unicorn executed 256 sphere cases per stream for previous raw, new raw
  and retail instructions with modeled draw and spherical helper calls.
  Checked output, argument bits, return and stack restoration. Changed the
  period on the third draw to detect premature loads.
- Private assembly reproduced the object, ELF and binary. Targeted Make
  preserved 1,475 object hashes, ELF, map, binary and progress CSV.
  All 5,919 linked functions matched. The 67,108,864-byte US ROM retained
  SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The pre-existing pointer assignment warning at func_15144B34 remains
  outside this function. The independent clean build is pending.

Private verification files are in conker/build/asm-5444-private.
