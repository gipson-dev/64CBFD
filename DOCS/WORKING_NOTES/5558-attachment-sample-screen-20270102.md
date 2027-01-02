# Attachment sample stack screen

At 1efe11b10, the compiler emits 194 words for `func_151C5280`.
Width uses SP+0xb0 and length uses SP+0x8c. Retail uses SP+0x88 and
SP+0x8c. The target locations are the delay-slot stores at +0x1c4 and
+0x1cc and reloads at +0x228 and +0x24c.

From the repository root under WSL after a US build, run

    python3 -B scripts/screen-attachment-samples.py
    python3 -B scripts/test_attachment_samples.py
    python3 -B scripts/verify-game-attachment-effect.py

The [screen](../../scripts/screen-attachment-samples.py) sequences width,
length and intensity in separate statements. It tries all 120 declaration
orders of the five final scalars, four combinations of byte and word types
for the two selectors, and four combinations of conditional expressions
and if statements. It uses the Make compiler command with private output.
The control reproduces both existing differences. A changed register,
frame or relocation disqualifies an offset-only result.

| Result | Variants |
| --- | ---: |
| Exact | 0 |
| Width alone differs | 48 |
| Both sample slots differ | 144 |
| Other instructions differ | 1,728 |

All 192 offset-only candidates used two distinct slots from 0x8c, 0x90,
0x94 and 0x98. Each ordered pair appeared 16 times. No pair reached
0x88. The next experiment should vary temporary allocation in the fallback
coordinate calculations while retaining the forward-X spill at SP+0x80.
Repeating the five-scalar permutations alone cannot resolve this profile.

These are batched compiler comparisons. Any future hit needs a standalone
owner rebuild and behavior checks. No candidate was installed. The four
screen regression tests, installed attachment check, guard recount and
US ROM check passed. The total remains 5,232 direct functions of 5,919.
