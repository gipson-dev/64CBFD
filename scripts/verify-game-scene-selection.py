"""Verify the scene initializer's saved-selection reload after callback dispatch."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from tools.tests.test_game_scene_initialization import SceneInitializationTest

NAME = "func_15007B3C"
SOURCE = "src/game_34F20.c"
ENTRY = 0x15007B3C
BEGIN = 0x15008074
END = 0x15008094


def verify(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "scene.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 1704
    assert len(refs) == len(bindings) == 232
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    symbols[".rodata"] = symbols["jtbl_80095A50_game"]
    words = bound_blob(code, refs, symbols)
    linked = bound_blob(fitted, bindings, symbols)
    pos = elf_slot_offset(elf, ENTRY, 1704)
    assert struct.pack(">426I", *linked) == elf[pos:pos+1704]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        offsets = [int(r["offset"], 0) for r in csv.DictReader(stream) if r["function"] == NAME]
    assert len(offsets) == 27
    assert [4*i for i in range(426) if words[i] != linked[i]] == offsets
    # The entire changed block, including both calls, must come straight from IDO.
    window = struct.pack(">426I", *words)[BEGIN-ENTRY:END-ENTRY]
    assert window == elf[pos+BEGIN-ENTRY:pos+END-ENTRY]
    # The raw switch uses text-relative offsets. Confirm that all destinations
    # resolve to the table installed in the guest fixture.
    from tools.experiments.game_actor_classifier_candidates import sections
    from tools.pad_generated_object import parse_object
    pool = sections(raw)[".rodata"][1]
    start = parse_object(raw)[1][NAME]["value"]
    table = struct.pack(">45I", *(ENTRY + i - start for i in struct.unpack_from(">45I", pool)))
    assert table == (GAME / "conker.us.bin").read_bytes()[0x23A510:0x23A5C4]
    test = SceneInitializationTest()
    traces = test.replay()
    assert len(traces) == 132 and test.replay(struct.pack(">426I", *words)) == traces
    return window


def guest(window):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x15000000, 0x100000)
    cpu.mem_map(0x10000, 0x10000)
    cpu.mem_write(BEGIN, window)
    sp = 0x18000
    calls = []

    def hook(cpu, pc, size, data):
        if pc == 0x15013000:
            calls.append("dispatch")
        else:
            calls.append((cpu.reg_read(reg.UC_MIPS_REG_A0), cpu.reg_read(reg.UC_MIPS_REG_A1)))
        for i in range(2, 16):
            cpu.reg_write(reg.UC_MIPS_REG_0 + i, 0xBAD00000 + i)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x15013000, 0x1507DFE4):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    for saved in range(256):
        for selection in (0, 1, 255, 0xFFFFFFFF):
            calls.clear()
            cpu.mem_write(sp + 44, struct.pack(">II", saved, selection))
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.emu_start(BEGIN, END, count=20)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == END
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            assert calls == ["dispatch"] + ([(selection, saved - 1)] if saved else [])


DRIVER = r"""
#include <ultra64.h>
static s32 stage, first, second, D_800BE9F0, calls;
static void func_151E81EC(void) { calls++; }
static void checkScene(void) {
@scene
}
static void func_15013000(void) { stage = 1; }
static void func_1507DFE4(s32 a, s32 b) { stage++; first = a; second = b; }
static void check(s32 selection, s32 savedSelection) {
@window
}
static int run(void) {
    s32 saved, chosen;
    for (D_800BE9F0 = 0; D_800BE9F0 < 66; D_800BE9F0++) {
        calls = 0;
        checkScene();
        if (calls != (D_800BE9F0 == 29)) return 3;
    }
    for (saved = 0; saved < 256; saved++) for (chosen = -1; chosen < 256; chosen++) {
        stage = 0;
        check(chosen, saved);
        if (stage != 1 + (saved != 0)) return 1;
        if (saved && (first != chosen || second != saved - 1)) return 2;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / SOURCE).read_text().split("void func_15007B3C(void) {", 1)[1]
    window = source[source.index("    func_15013000();"):source.index("    func_151E562C();")]
    begin = source.index("    func_15000AD0(D_800BE9F0);")
    scene = source[source.index("\n", begin)+1:source.index("    func_1500E470(", begin)]
    assert scene.count("== 29") == 1
    path, exe = tmp / "selection.c", tmp / "selection"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, gate, expected in (
            (window, scene, 0),
            (window.replace("savedSelection - 1", "savedSelection"), scene, 2),
            (window, scene.replace("== 29", "== 28"), 3),
        ):
            path.write_text(DRIVER.replace("@window", variant).replace("@scene", gate) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe]).returncode == expected


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        guest(verify(tmp))
        native(tmp)
        print("Scene initializer, 1024 guest windows and three SDK32 profiles passed")
