# Note 3432 - MP3 granule dispatch

## Behavior and reachability

func_151F8088 installs func_151F78B4 at decoder offset 0x8478. func_151F86B0 calls it with the decoder pointer and checks the integer result. A failed refill returns zero. A negative bit position after refill returns one without writing output.

The callback decodes granule zero, runs stereo processing and selects the long or short transform for each band. Mixed blocks use long windows for the first two bands. For inactive bands it copies the previous overlap into the output block and clears that overlap. Each 580-halfword output starts with 16, 0, -16, 0 followed by 18 rows of 32 scaled samples.

## Verification

The final placeholder in game_221290.c now uses the existing IDO -g codec profile. All 427 words match directly after relocation at ROM 0x224D64 through 0x22540F. No word patches were added. Production retained the adjacent refill comment omitted in the isolated source. The object and image comparisons include this final production build.

Tools commit 90fdddc7 adds 90 linked MIPS cases checking the helper arguments, decoder memory, output ordering and return value. Separate 32-bit native runs passed 90 cases each at GCC -O0 and -O2. These use simulated helpers and synthetic channel layouts. Playback quality remains untested.

All 46 linked regressions passed. Predicted, isolated Make and production ELF SHA-256 is `ad5582959cb9faaa7413d67af6b431a6209cac139adb423ff9c75c56e378c254`. No symbols moved. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,384 / 5,513 (97.66%). Game 4,711 / 4,840 (97.33%). All 129 remaining differences are in Game.
