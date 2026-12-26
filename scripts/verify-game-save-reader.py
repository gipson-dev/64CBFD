"""Check the current save reader against assembly, both helpers and the caller."""
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_save_checksum_load_match import HEADERS
from tools.tests import game_save_checksum_load_oracle as oracle

SOURCE = "src/game_33990.c"


def reader_controls(source):
    # Two historical mutations depend on the original comparison spelling.
    variants = original_controls(source)
    test = "D_800BE2F0.checksum != checksum"
    variants["wrong_test"] = source.replace(test, "D_800BE2F0.checksum == checksum")
    read = "    func_151DD3A0(&D_800BE900, 0x44, D_800BE2F0.bytes, 0x70);"
    branch = "    if (" + test
    variants["early_checksum"] = source.replace(read, "").replace(branch, read + "\n" + branch)
    assert len(set(variants.values())) == 13 and source not in variants.values()
    return variants


original_controls = oracle.controls


def verify(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "selected-final.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    assert oracle.F not in (GAME / "retail_word_patches.us.csv").read_text()
    fitted = tmp / "qualified-padded.o"
    fitted.write_bytes((GAME / obj).read_bytes())
    original = oracle.object_from_asm(
        oracle.F, "conker/asm/nonmatchings/game_33990/func_1500727C.s", "original-" + oracle.F)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def retail(address, size):
        off = address - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, address, size)
        assert elf[pos:pos+size] == rom[off:off+size]
        return rom[off:off+size]

    words = list(struct.unpack(">57I", retail(oracle.ENTRY, 228)))
    for i, path in enumerate((original, raw, fitted)):
        assert oracle.linked(path, "body" + str(i)) == words
    assert payload(raw, oracle.F) == payload(fitted, oracle.F)
    source = (GAME / SOURCE).read_text()
    start = source.index("void func_1500727C(void) {")
    body = source[start:source.index("\n}", start) + 2]
    (tmp / "selected-semantic-input.c").write_text(HEADERS + "/* Read the save block. */\n" + body)
    retail(0x1501C6B4, 16)
    retail(0x151DD3A0, 45 * 4)
    retail(0x15007168, 69 * 4)
    report = oracle.guest_suite()
    # Omit fixed metadata from the original guarded recovery.
    print({k: v for k, v in report.items() if k not in ("guards", "private_only", "matching_credit")})
    print(oracle.caller_suite())
    with patch.object(oracle, "controls", reader_controls):
        print(oracle.native_suite())


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory, patch.object(oracle, "o", Path(directory)):
        verify(Path(directory))
