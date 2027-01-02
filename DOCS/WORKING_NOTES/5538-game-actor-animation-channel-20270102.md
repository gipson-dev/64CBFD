# Actor animation channel

[requestActorAnimationChannel](../../conker/src/game/generated_AB760.c#L206)
(`func_1507E7E4`) emits all 73 words directly. The initial equality
check compares the requested channel, priority and duration in order
through one signed 32-bit local. All three unsigned inputs fit. Reading
the current channel directly for the preemption tests restores the
original branch operands. No intervening call or store changes the
channel before those tests. The definition lookup still rereads the
channel after the count helper.

Only words 15, 16, 18, 24 and 26 changed. The frame remains 48 bytes.
The five helper bindings and the other 14 functions in the compact
object are unchanged. The fitted object, private ELF and code binary
match baseline. Production retained all 1,502 tracked object hashes.

Run [the verifier](../../scripts/verify-actor-animation-channel.py)
under WSL. It compiles the current source using the Make command and
checks the complete bound slot against retail. The replay covers all
73 words in 13,920 guest cases per stream, plus 144 live mutation and
overlap cases, 972 fault prefixes, 64 argument narrowing cases and
144 executions through the linked reset caller at 0x1507EABC.
Native O0 and O2 each ran 2,097,152 cases. Both incorrect variants
failed as expected. No live gameplay or hardware testing was performed.

Game reaches 4,589 direct matches. Overall 5,224 functions now match
directly, leaving 695 guarded functions and 64,836 guard rows.
