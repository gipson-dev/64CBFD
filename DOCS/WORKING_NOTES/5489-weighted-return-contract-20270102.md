# Weighted vertex return contract

At 14760409c the three state callbacks still require one omitted word
each. Removing the return statement from func_1500B8F4 in a private
diagnostic produced the exact 113 words and bindings. Reject that change.
The caller uses the result, so falling off the end of a non-void C
function would leave its behavior undefined even for positive counts.
Eighty split-exit trials did not match. The installed returns are intact.

The [weighted verifier](../../scripts/verify-weighted-channel-states.py)
now checks the six-entry dispatch table and all 40 preset entries in
both the reference and built images. The following 20 entries select the
weighted callbacks.

| Handler | Function | Preset counts |
| --- | --- | --- |
| 2 | func_1500B8F4 | 1 through 7 |
| 3 | func_1500BAB8 | 1 through 7 |
| 5 | func_1500BC7C | 1 through 6 |

In func_1500BEC0, s3 addresses D_800DDD20. The dispatcher passes its
value as argument five, loads the count from the rule and stores v0
back into the cursor after jalr. In each callback, the last publisher
return survives the loop exit, channel state store and register restores.
This explains why the omission works for the retail presets. It does
not establish behavior for arbitrary zero-count calls.

The verifier passed all five weighted and centroid slots. Independent
one-byte mutations to the handler pointer, a weighted count and the
caller result store were each rejected. No runtime playback or gameplay
claims follow from these checks.

Two separate EEPROM screens retained both guards. In func_15007558
using the header pointer and a +2 store made IDO share the address
with later uses. Disabling constant register allocation broke the
checksum loop. In func_1500707C the explicit status and next-block
temporaries did not preserve the register schedule.
