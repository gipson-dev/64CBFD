"""Check the current attachment surface effect against the US image and RNG transcripts."""
from pathlib import Path
import shutil
import struct
import tempfile
from unittest.mock import patch

from verify_ido_slots import check_compiler, GAME
from tools.experiments import game_attachment_surface_effect_150babe0_match as source
from tools.tests import game_attachment_surface_effect_150babe0_native as native
from tools.tests import game_attachment_surface_effect_150babe0_oracle as guest


def check_guest(obj):
    lookup = {name: fields[1] for _, name, fields, _ in guest.symbol_rows(
        (GAME / "build/conker.us.elf").read_bytes())}
    words = guest.bound_blob(*guest.payload(obj, source.NAME), lookup)
    rom = (GAME / "conker.us.bin").read_bytes()
    assert struct.pack(">259I", *words) == rom[source.ROM:source.ROM + source.SIZE]
    seen = set()
    count = 0
    for case in guest.cases():
        initial = guest.fixture(case)
        expected, service = guest.reference(initial, case)
        actual = guest.Oracle(words, initial, case).run()
        assert guest.public(actual.memory) == guest.public(expected), case
        assert actual.service.calls == service.calls, case
        assert all(actual.r[i] == v for i, v in actual.saved.items()), case
        assert tuple(actual.f[20:]) == actual.saved_fp, case
        seen.update(actual.visits)
        count += 1
    # Other selectors have no defined attachment. Both retail callers use 0 or 1.
    missing = set(range(source.ENTRY, source.ENTRY + source.SIZE, 4)) - seen
    assert missing == {source.ENTRY + 0xA4, source.ENTRY + 0xA8}
    assert count == 896
    print(count, "guest cases and", len(seen), "instructions visited", flush=True)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    obj = Path(source.OBJECT).relative_to("conker")
    check_compiler({str(obj): [(source.NAME, source.SIZE, 27)]})
    check_guest(GAME / obj)
    # Reuse the original caller and constructor fixtures with the current inputs.
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        out = Path(folder)
        shutil.copyfile(GAME / obj, out / "padded-generated.o")
        with patch.object(source, "OUT", out), patch.object(source, "FROZEN", GAME.parent):
            print(guest.callers(), flush=True)
            print(guest.constructor_prefix(), flush=True)
            result = native.run(use_installed=True)
            assert result["cases_per_positive_run"] == 448
            assert result["positive_runs"] == 3 and result["effective_negatives"] == 12
