"""Check the positional sound callback, registration site and Init accumulator."""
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

NAME = "func_150E33CC"
ENTRY = 0x150E33CC
HELPER = 0x1000E7A0
SOURCE = "src/game/generated_1104D0.c"
OBJ = "build/" + SOURCE + ".o"
VALUES = (0, 1, -1, 2, -2, 255, 256, -32769, 0x12345678, 0x7FFFFFFF, -0x80000000)


def images(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if " -o " + OBJ + ".compact " in line]
    obj = tmp / "callback.o"
    subprocess.run(cmd[:-2] + [obj, SOURCE], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    assert len(code) == 72 and refs == {44: [("R_MIPS_26", "func_1000E7A0")]}
    assert payload(GAME / OBJ, NAME) == (code, refs)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(r["function"] == NAME for r in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert syms[NAME] == ENTRY and syms["func_1000E7A0"] == HELPER
    raw = struct.pack(">18I", *bound_blob(code, refs, syms))
    at = elf_slot_offset(elf, ENTRY, 72)
    retail = rom[0x11087C:0x1108C4]
    assert raw == retail == elf[at:at+72]
    # The sound request takes the callback as argument eight at sp+0x1C.
    at = elf_slot_offset(elf, 0x150E34A4, 72)
    site = elf[at:at+72]
    assert site == rom[0x110954:0x11099C]
    assert site[:8].hex() == "3c0d150e25ad33cc" and site[32:36].hex() == "afad001c"
    assert site[64:68].hex() == "0c003e99"
    helper = rom[0xE7A0:0xE8C4]
    at = elf_slot_offset(elf, HELPER, len(helper))
    assert helper == elf[at:at+len(helper)]
    return (retail, raw), helper


def guest(code, helper):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    for address, size in [(0, 0x100000), (0x10000000, 0x10000), (0x150E3000, 0x1000)]:
        cpu.mem_map(address, size)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(HELPER, helper)
    read, write = cpu.reg_read, cpu.reg_write
    calls = []

    def trace(machine, pc, size, data):
        calls.append((read(reg.UC_MIPS_REG_A0), read(reg.UC_MIPS_REG_A1)))

    cpu.hook_add(UC_HOOK_CODE, trace, None, HELPER, HELPER)
    for value in VALUES:
        for noise in (0, 0xFFFFFFFF, 0x12345678):
            calls.clear()
            word = value & 0xFFFFFFFF
            cpu.mem_write(0x30000, struct.pack(">I", word))
            cpu.mem_write(0x41F04, struct.pack(">4I", 7, 0, 42, 13))
            for i, arg in enumerate((noise, noise, 0x30000, noise)):
                write(reg.UC_MIPS_REG_A0 + i, arg)
            write(reg.UC_MIPS_REG_SP, 0x80000)
            write(reg.UC_MIPS_REG_RA, 0x150E3F00)
            cpu.emu_start(ENTRY, 0x150E3F00, count=150)
            assert read(reg.UC_MIPS_REG_PC) == 0x150E3F00 and read(reg.UC_MIPS_REG_SP) == 0x80000
            assert read(reg.UC_MIPS_REG_V0) == int(value == 0)
            assert calls == ([(2, word)] if value else [])
            assert cpu.mem_read(0x41F04, 16) == struct.pack(">4I", 7, word, 42 + bool(value), 13)
            assert cpu.mem_read(0x30000, 4) == struct.pack(">I", word)


DRIVER = r"""
static u32 flagsSeen, calls;
static s32 valueSeen;
void func_1000E7A0(u32 flags, s32 value) {
    calls++;
    flagsSeen = flags;
    valueSeen = value;
}
int main(void) {
    s32 values[] = {CASES};
    for (unsigned i = 0; i < sizeof(values)/sizeof(*values); ++i) {
        s32 value = values[i];
        calls = 0;
        if (func_150E33CC(-1, 5, &value, 7) != !value || value != values[i]) return 1;
        if (calls != !!value || (value && (flagsSeen != 2 || valueSeen != value))) return 2;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / SOURCE).read_text()
    start = text.index("extern void func_1000E7A0(")
    body = text[start:text.index("\n}", start) + 2]
    driver = DRIVER.replace("CASES", ", ".join(map(str, VALUES)))
    path, exe = tmp / "native.c", tmp / "native"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, status in [(body, 0), (body.replace("~0U", "0xFFFFU"), 2),
                                (body.replace("value == 0", "value != 0"), 1)]:
            assert not status or body != variant
            path.write_text("typedef int s32; typedef unsigned int u32;\n" + variant + driver)
            subprocess.run(["cc", opt, str(path), "-o", str(exe)], check=True)
            assert subprocess.run([exe]).returncode == status


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as directory:
        tmp = Path(directory)
        streams, helper = images(tmp)
        for stream in streams:
            guest(stream, helper)
        native(tmp)
        print("18 direct words, 33 cases per guest, 11 native cases and two controls per profile")
