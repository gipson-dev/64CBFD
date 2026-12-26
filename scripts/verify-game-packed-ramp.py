"""Verify the direct 246-word RGB callback prefix and guarded dead return."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path


from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

from tools.tests import test_game_packed_color_callback as oracle
from tools.tests.test_game_packed_color_match import PackedColorMatchTests

NAME = "func_1516E8CC"


def guest(tmp):
    obj = "build/src/game/generated_19A8B0.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "raw.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, linked_refs = payload(GAME / obj, NAME)
    assert len(code) == 984 and len(refs) == 10 and refs == linked_refs
    assert fitted == code + bytes.fromhex("03e0000800000000")
    with (GAME / "retail_word_patches.us.csv").open() as f:
        rows = [r for r in csv.reader(f) if r[1] == NAME]
    assert [int(r[2], 0) for r in rows] == [0x3D0, 0x3D4]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    test = PackedColorMatchTests()
    test.out = tmp
    (tmp / "before-elf").write_bytes(elf)
    test.rom = (GAME / "conker.us.bin").read_bytes()
    test.raw = list(bound_blob(code, refs, symbols))
    test.words = list(bound_blob(fitted, refs, symbols))
    test.truth = list(struct.unpack_from(">248I", test.rom, 0x19BD7C))
    at = elf_slot_offset(elf, 0x1516E8CC, 992)
    assert test.words == test.truth == list(struct.unpack_from(">248I", elf, at))
    assert test.raw == test.truth[:246]
    test.test_02_raw_guarded_retail_live_words_aliases_and_private_state()
    test.test_03_every_fired_guest_access_prefix_and_private_state()
    test.test_07_actual_updater_dispatch_callback_and_cleanup()
    print("3072 guest cases, access fault prefixes and 256 connected cases passed")


DRIVER = r"""
#include <ultra64.h>
static u8 table[] = {@table};
#define D_800A6E00 table
#define D_800A6E0C (table + 12)
static s32 D_800BE9E4;
@body
static const s32 cases[][11] = {@cases};
static int run(void) {
    u32 i;
    for (i = 0; i < sizeof(cases)/sizeof(cases[0]); i++) {
        s16 storage[26] = {0};
        u8 *p = (u8 *)storage;
        const s32 *c = cases[i];
        p[31] = c[0];
        p[36] = c[1];
        p[38] = c[2];
        D_800BE9E4 = c[3];
        storage[10] = 32000;
        if (func_1516E8CC(p) != c[4] || p[31] != c[5] ||
            storage[10] != c[6] || storage[11] != c[7] ||
            p[28] != c[8] || p[29] != c[9] || p[30] != c[10]) return 1;
    }
    return 0;
}
"""


def native(tmp):
    src = (GAME / "src/game/generated_19A8B0.c").read_text()
    start = src.index("s32 " + NAME + "(")
    body = src[start:src.index("\n}", start)+2]
    cases = []
    for i in range(512):
        args = [i % 256, (i // 8) % 41, (1, 9)[i // 256], (0, 1, 2, 5)[i % 4]]
        mem = oracle.fixture(args[0], args[1], args[3], 32000, args[2])
        for offset in (22, 23, 28, 29, 30):
            mem[oracle.RECORD + offset] = 0
        expected, result = oracle.reference(mem)
        data = bytes(expected[oracle.RECORD+j] for j in range(52))
        row = args + [result, data[31], *struct.unpack_from(">hh", data, 20), *data[28:31]]
        cases.append("{" + ",".join(map(str, row)) + "}")
    driver = DRIVER.replace("@table", ",".join(map(str, oracle.TABLE))).replace("@cases", ",\n".join(cases))
    path, exe = tmp / "test.c", tmp / "test"
    for variant in (body, body.replace("<< 5", "<< 4"), body.replace("record + 0x16", "record + 0x14")):
        path.write_text(driver.replace("@body", variant) + START)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == int(variant != body)
    print("512 native cases plus two negative controls at O0/O2/O3 passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        native(Path(tmp))
        guest(Path(tmp))
