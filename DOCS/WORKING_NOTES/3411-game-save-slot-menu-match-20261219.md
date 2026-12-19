# Note 3411 - Save slot menu

## Behavior and reachability

The menu dispatcher func_151DE8F0 calls this routine at 0x151DF078 without arguments and ignores the result. A signed selection byte switches between the play and erase choices or between the two confirmation choices. A progress value of -1 resets the selection. The elapsed time uses unsigned seconds. The cash display substitutes 1000000 for 32000 and changes the text scale temporarily.

Confirmation consumes the cancel bit even when accept wins. Play sets the next handler and passes a signed chapter byte. Erasing clears cash and progress and leaves elapsed time alone. The record field names describe observed use.

## Byte comparison

IDO emits 315 words and an 88-byte stack frame. Of those, 292 match at their final offsets. Seventeen expected-word guards move the time arguments and label relocation around the two divisions. Six more exchange t5 and t6 and defer a local sound store until after the chapter call. No pointer to the local escapes. All 1,260 bytes match retail after these adjustments.

Tools commit `c2bfad2d` tests the linked routine. The unadjusted and adjusted MIPS code each passed 4,608 modeled cases with mocked calls. Native 32-bit GCC passed the same inputs at -O0 and -O2. All 25 production regression tests passed after linking finished. No real save files, gameplay or hardware were tested.

The predicted, isolated Make and production ELF SHA-256 is `de7cc9d80139f8886ea165ed47f779312a8a505b2f1da96b1ba55f1dbfbd1585`. The prediction accounts for six symbol and string entries reordered in three groups, preserving addresses and metadata. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,363 / 5,513 (97.28%). Game 4,690 / 4,840 (96.90%). All 150 remaining differences are in Game with zero address drift.
