# Note 3431 - MP3 spectral regions

## Behavior and reachability

The retail call at ROM 0x224E08 in func_151F78B4 supplies the decoder, granule and channel. The next call processes the resulting spectrum. func_151F63C4 saves the starting bit position before reading scalefactors and selects the band tables by MPEG version and sample-rate index.

Long blocks use two variable region boundaries. Switched blocks use a single cutoff. The function clears coefficient ranges assigned to empty tables, advances the two output cursors and calls the pair and count1 decoders. It restores the declared bit boundary and clears the unused tail up to 576 samples.

## Byte comparison

The codec's existing IDO -g profile produces all 363 words directly from C in a 104-byte frame. The Makefile now selects this function from that object. No word patches were added. The linked slot matches ROM 0x223874 through 0x223E1F. All other text and relocations in game_221290 are unchanged.

Tools commit 6a251a4b tests 768 cases across six band table rows, long and switched layouts, empty tables, partial output and overrun counts. The linked MIPS and 32-bit native GCC -O0 and -O2 runs passed. The synthetic second-channel case models aliasing of the count words with the output and checks the retail write order. The scalefactor and Huffman helpers were simulated. These tests do not establish playback quality.

All 45 linked regressions passed. The predicted, isolated Make and production ELF SHA-256 is `cc87f63ee8a972f02579136cf6fe0bf37605faf366d28ceebeade99b1eb3aa8d`. No symbols moved. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,383 / 5,513 (97.64%). Game 4,710 / 4,840 (97.31%). All 130 remaining differences are in Game with zero address drift.
