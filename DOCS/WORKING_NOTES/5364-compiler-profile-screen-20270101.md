# Compiler profile screen

At 8ba2262f9, 204 guarded functions had at most 16 edits in the ranking
and no inserted or omitted words. The [results](5364-compiler-profile-screen-20270101.csv)
cover 199 Game functions and five Init functions in 130 source files.
None of the 1,224 alternate results matched the fitted instruction words.

| Additional IDO option | Fewer differences | Same count | More differences |
| --- | ---: | ---: | ---: |
| -Wo,-noprecolor | 0 | 114 | 90 |
| -Wo,-norlodrstropt | 1 | 112 | 91 |
| -Wo,-regr,0 | 0 | 10 | 194 |
| -Wo,-noheurAB | 0 | 194 | 10 |
| -Wo,-nogenvreg | 0 | 200 | 4 |
| -Wab,-nopeep | 0 | 52 | 152 |

## Scope

The private screen used the compiler commands from forced Make dry runs.
For each function it selected the first profile reproducing every expected
ledger word and exactly the original set of differing instruction offsets.
The zero-based compile index distinguishes repeated compilations of the
same source. Seven functions needed their separate source files. The raw
screen skips assembly postprocessing and permits up to three trailing
zero words in a control slot.

Counts compare unlinked instruction words, including excess raw words
and missing nonzero words. Binding equality compares the raw relocation
map to the fitted map separately. Only 127 controls had identical binding
maps. Equal difference counts do not imply identical code or behavior.

## Follow-up

Only func_15005290 improved. Disabling reload/store optimization left
ten differences instead of eleven in its 141 words. The loop branch at
+0x1A8 changed from 0x1020FFE8 to 0x1020FFE6. Keep the production profile.
Try recovering the lifetime of the player buffer base across both allocations
before changing loop initialization. A separate 193-body source screen
of pointer aliases, cursor order and loop boundaries did not improve eleven.

The Init sound request func_1000FA64 retained 35 differences across
the owner-profile trials with field temporaries and folded boundaries.
For the matrix pair, disabling constant allocation put the translation
diagonal in f4 but introduced repeated constant loads. The weighted
vertex callbacks still require defined zero-count handling in C.

No candidate advanced to production, so no linked or ROM recount was needed.
