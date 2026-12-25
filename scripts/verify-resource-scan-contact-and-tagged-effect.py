#!/usr/bin/env python3
"""Verify the resource scan, plane callback and tagged effect on both images."""
import runpy
from pathlib import Path
import hashlib
import os
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_tagged_resource_constructor_15011d60_guest as tagged
from tools.tests import game_record_plane_callback_151319c4_oracle as plane


def resource_table(data, directory):
    offset = tagged.RESOURCE_TABLE - 0x80082B20
    window = data[offset:offset+320]
    assert hashlib.sha256(window).hexdigest() == "c639f9e73aaed37fe4b810207cf0df2322fd12a9de2f11f8f0c5e440a26d0b91"
    (directory / "resource-table-window.bin").write_bytes(window)


HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_1E73B0.c.o": [("func_151BECB8", 476, 12)],
    "build/src/game/generated_15D730.c.o": [("func_151319C4", 312, 8)],
    "build/src/game_3F1F0.c.o": [("func_15011D60", 436, 10)],
}


def exercise(text, data, init):
    with tempfile.TemporaryDirectory() as tmp, patch.object(tagged.r, "O", Path(tmp)):
        resource_table(data, Path(tmp))
        helpers = {}
        for addr, count in ((tagged.QUERY, 272), (tagged.CLAMP, 36), (tagged.FACTORY, 49),
                            (tagged.ZERO, 39), (tagged.COPY, 11)):
            region, base = (text, 0x15000000) if addr >= 0x15000000 else (init, 0x10001000)
            words = struct.unpack_from(f">{count}I", region, addr-base)
            helpers.update(zip(range(addr, addr+4*count, 4), words))
        caller = struct.unpack_from(">16I", text, tagged.CALLER-0x15000000)
        words = struct.unpack_from(">109I", text, tagged.ENTRY-0x15000000)
        for effects, case in enumerate(tagged.cases(), 1):
            expected, payload, ids, _ = tagged.reference(case)
            for outer in (None, caller):
                result = tagged.Oracle(words, case, helpers, outer).run()
                assert result.r[2] == 1 and result.lookups == 8
                assert tagged.public(result.memory) == expected
                assert [row[1][0] for row in result.calls if row[0] == tagged.LOOKUP] == ids
                if case.success:
                    assert tagged.at(result.memory, tagged.OBJECT+0x28, 76) == payload

        words = struct.unpack_from(">78I", text, plane.ENTRY-0x15000000)
        covered = set()
        for contacts, case in enumerate(plane.cases(), 1):
            symbols = plane.symbols(c=case)
            initial = plane.fixture(case, symbols)
            result = plane.Oracle(words, initial, case, s=symbols).run()
            plane.verify(result, initial, case, symbols)
            covered.update(result.visits)
        assert set(range(plane.ENTRY, plane.ENTRY+312, 4)) <= covered

        os.environ.update(CBFD_CONSUMER_ROOT=str(ROOT), CBFD_RESOURCE_HIT_OUT=tmp)
        from tools.tests import game_actor_resource_hit_scan_151becb8_execution as scan
        with patch.object(scan.p, "O", Path(tmp)):
            scan.prepare(installed=True)
            words = struct.unpack_from(">119I", text, scan.ENTRY-0x15000000)
            covered = set()
            for hits, case in enumerate(scan.cases(), 1):
                covered.update(scan.check(words, case).visits)
            assert set(range(scan.ENTRY, scan.ENTRY+476, 4)) <= covered
        print(effects*2, "tagged calls,", contacts, "contacts,", hits, "scans")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880], retail[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("306 words, 30 relocations")
