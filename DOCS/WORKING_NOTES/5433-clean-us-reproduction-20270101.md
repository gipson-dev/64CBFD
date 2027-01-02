# Independent clean US reproduction

The US ROM rebuilt from committed revision 9306f24f3 and tools 3d3e4c07
matches the private reference across all 67,108,864 bytes. A manual
clean build and a second scripted build in separate temporary directories
both passed. See the [scripted receipt](5433-clean-us-reproduction-20270101.json)
for the exact Git revisions, stream names and hashes.

## Reproduce

From the checkout in WSL with the configured build dependencies, run
`python3 -B scripts/verify-clean-us.py -j 6`. Build logs go to stderr
and the JSON result goes to stdout. This run used Python 3.13.5 and
GNU Binutils 2.44. Keep the private US baserom at the repository root.
The pinned submodule commits must be available locally. The audit uses
Git archives of HEAD and its gitlinks, so uncommitted source edits are
outside its scope. Allow about 2 GiB of temporary space in /tmp.

1. Export the build sources, IDO compiler and pinned tools into an empty
   directory. Extract the US inputs and regenerate missing assembly.
   Require an empty object inventory before compiling.
2. Build code, compare the 2,467,288-byte binary against the extracted
   reference and check all clean object paths against the linker map.
3. Move the five extracted streams aside inside the temporary directory.
   Run the replacement rules from the fresh ELF, compare each stream
   including the new Game RZIP and assemble the outer ROM.
4. Compare every byte against the reference and verify SHA-1
   `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Regenerate progress.csv
   and recount the clean ELF. Check that the ELF remained unchanged.

## Results and limits

- The clean and production maps list the same 1,454 object paths. The
  historical 1,475-file monitoring set serves a separate change check.
  The map text differed. ELF, code binary and progress CSV were identical.
- All 5,919 functions matched, including 492 Init, 5,246 Game and 181
  Debugger. This build includes the normal matching guards and retained
  assembly. Guard-free C remains 5,171 of 5,919.
- The rebuild uses the supplied ROM for extraction and unchanged assets.
  Repeat this audit after subsequent conversions and the assembly review.
  This result applies to the pinned US revision only.

## Motion target investigation

A separate private sweep of 2,304 control-flow variants for func_150DFCA8
did not recover the retail f14 load. The two guards stay in place.
