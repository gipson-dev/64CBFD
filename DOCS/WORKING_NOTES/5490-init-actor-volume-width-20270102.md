# Actor sound volume width

At 6aaee2351, [playActorPositionalSound](../../conker/src/init_EB00.c#L707)
takes a u16 volume. The [verifier](../../scripts/verify-actor-sound.py)
now separates the 504 existing guest cases per stream from 1,512 cases
outside that interface. These probe a2 values 0x00010000, 0x1234F123 and
0xFFFFF123. Both streams pass the low half to direct playback. Positional
playback receives the full word in retail and the low half in raw IDO.
The production guard at +0x168 still supplies the retail word load.
There is no evidence here that a normal caller supplies nonzero upper bits.

The verifier passed both streams and 2,560 SDK32 cases at each of -O0,
-O2 and -O3. Checking the raw build against retail volume expectations
failed as intended for 0x00010000. The positional call received zero.
Providers are simulated. This does not establish audible behavior.

## Private prototype trial

An s32 volume in the implementation and declarations changed only word 90
in the selected Init profile, from 0x97AB005A to 0x8FAB0058. The other 53
functions were unchanged. The candidate passed all 2,016 guest cases with
retail volume expectations and the explicit C return on deactivation.

Do not remove the guard yet. Across the ten Game caller units, the trial
changed two other raw functions. func_1506BF5C grew from 244 to 246 words
and func_151BCA90 shrank from 483 to 473 in the default profile of
generated_1E73B0. The latter changed even when only the third parameter
type in the local declaration changed. Its paired profile was stable.
Explicit casts and masks at the two variable-volume calls failed to
restore the dispatcher. Resolve those owner differences before adopting
a wider interface. No production source or guard changes were made.

Additional private trials of the Init sequence table offset, disk timing
stores and framebuffer clear did not improve their compiler matches.
