# Radial callback dispatcher matches directly

Starting from 33fb0ca23, [func_1514C2F0](../../conker/src/game/generated_176A00.c#L1110)
now compiles to all 96 retail words with four unchanged relocation sites.
The dispatcher saves the Y and X center coordinates before the loop and
captures the current byte angle before sampling. Advancing the index
before the angle preserves the callback arguments and signed step reload.
All 17 guards from Note 2257 were removed. The remaining 33 compact
function bodies matched the baseline, as did the full fitted object.

[The verification script](../../scripts/verify-radial-dispatch.py) compares
the unpatched function, fitted object, ELF and ROM. 900 guest cases
covered every instruction, including table and step-home mutations.
512 additional cases exercised the original sine helper for every byte
angle. Native SDK32 passed 750 cases and eight negative controls at
each of O0, O2 and O3. Callbacks were modeled. These checks do not
establish hardware or gameplay behavior.

The private link matched the production ELF and binary. Targeted Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The complete US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
