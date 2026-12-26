"""Run the variadic table fixtures against both direct C implementations."""
import re
import struct
import unittest
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.tests import test_game_variadic_table_address_match as address
from tools.tests import test_game_variadic_table_range_match as ranges

SOURCE = "src/game_57FA0.c"
TARGETS = [("func_1502B020", 240, 3), ("func_1502B110", 276, 4)]


def verify(module, group, name, size):
    source = (GAME / SOURCE).read_text()
    body = re.search(r"^u32 \*?" + name + r"\([^;]*?\) \{.*?^}", source, re.M | re.S)[0]
    rom = (GAME / "conker.us.bin").read_bytes()
    offset = module.ENTRY - 0x15000000 + 0x2D4B0
    retail = rom[offset:offset+size]

    def require_direct(words):
        assert struct.pack(f">{size//4}I", *words) == retail
        return list(words)

    # Use the original execution fixtures with the current source and no store swaps.
    prefixes = ("test_native_", "test_boundary_", "test_actual_lookup_",
                "test_connected_", "test_retail_init_")
    tests = [n for n in dir(group) if n.startswith(prefixes)]
    assert len(tests) == (6 if module is address else 5)
    with patch.object(module, "source_body", return_value=body), \
            patch.object(module, "apply_linked_guards", require_direct):
        suite = unittest.TestSuite(group(n) for n in tests)
        result = unittest.TextTestRunner(verbosity=2).run(suite)
        assert result.wasSuccessful() and not result.skipped and result.testsRun == len(tests)


if __name__ == "__main__":
    check_compiler({"build/" + SOURCE + ".o": TARGETS})
    verify(address, address.GameVariadicTableAddressMatchTests, *TARGETS[0][:2])
    verify(ranges, ranges.GameVariadicTableRangeMatchTests, *TARGETS[1][:2])
