# Mixed Game geometry slots - 2026-12-24

The audit now walks executable ranges inside the two mixed slots. It still verifies every byte of both original extents. Only these two reasons change from the [4107 snapshot](4107-assembly-decisions-20261224.tsv).

| Layout symbol | Executable range (end exclusive) | Evidence for keeping assembly |
| --- | --- | --- |
| D_150A9C40 | 150AA470..150AA4D0 | Seven callers pass bounds in f0..f2 and coordinates in f3..f5. The 24-word helper returns a six-bit outcode in v0 via ra. |
| func_150AA814 | 150AA814..150AA98C | Eight callers pass a point in f3..f5 and vertices in f23..f31. The 94-word helper can call 150AA778 three times and returns through t9 with v0 set in the delay slot. |

The first table entry at 150A9C3C belongs to the preceding layout slot, after the return through t7 and its store. Address pairs at 150A8464 and 150A905C reference that zero. All 513 floats through 150AA43C agree with sin(i*pi/1024) within 0.0000006. Three format strings and alignment occupy the next 48 bytes. The second helper ends before another 16-byte vertex format string and four zero bytes. The inventory skips both data regions when scanning calls and rejects direct transfers into them.

## Verification

Run from the repository root with Python 3 and Unicorn available for the guest test.

```sh
python3 -B scripts/verify-assembly-inventory.py --decisions --boundaries --registers --interiors
python3 -B scripts/verify-mixed-geometry.py
```

All 541 original slots passed. The retail and linked Game text and data agreed. Each image passed 875 mask cases including equality at both bounds and 336 triangle cases across three axes and both windings. The guest test starts at each JAL and checks the return PC, path and result. Triangle samples cover early rejection, the tolerance band and points beyond the diagonal. Exact edge behavior and gameplay remain untested. Separate in-memory mutations at 150A9C3C, 150AA440, 150AA984 and 150AA99F each failed the boundary checks.

No production changes. Game remains 5,246/5,330 C with 84 assembly slots. No matching credit added.
