# Register lifetime and scheduling experiments

At 6d856175e, [169 routines](5407-game-init-register-lifetime-screen-20270101.csv)
had at least one completed screen. No variant scored below its unchanged
control. The counts describe 16,020 generated trials, including equivalent
spellings and candidates rejected for length. Empty cells indicate no
completed screen. No source change or matching credit followed.

| Source change | Routines | Trials |
| --- | ---: | ---: |
| Insert one or two jumps to the following statement | 130 | 12,824 |
| Split a local at a later assignment | 89 | 294 |
| Reuse a local of the same type | 52 | 462 |
| Change a local integer width or signedness | 134 | 2,440 |

## Scope

The first eight [single substitution candidates](5406-register-substitutions-20270101.csv)
tested here used each eligible boundary alone and paired with up to eleven
following sites. They were 151B7328, 15133894, 15111858, 1501BBB8, 1511E780,
151C1180, 1508B2A8 and 15189A00. The wider search tested pairs up to
three sites apart in routines with at most ten guards. The other screens
used a limit of sixteen. Local reuse used textual occurrence ranges.
Loops and aliasing can invalidate that approximation. Integer variants can
also change behavior. These are compiler diagnostics only.

## Controls and limitations

The screen batched up to 64 renamed copies using owner options from Make.
It compared raw object words and relocations with the fitted slot. The
unchanged body had to reproduce the guard count and expected words outside
read-only data references. The scorer treated recursive references to each
copy as self-calls. For read-only data it normalized low addends when the
upper instruction half matched and accepted corresponding jump-table
labels from the control. It allowed up to three trailing zero words for
alignment. These shortcuts require standalone verification for any hit.

The totals exclude compilation failures, ambiguous sources, missing trials
and mismatched controls. Private scripts and per-run outcomes are under
conker/build/asm-5416-private (multi110, multi111, split112, merge113,
types114). No linked-image or runtime checks were run for these experiments.
