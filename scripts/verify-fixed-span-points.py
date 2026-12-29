"""Check the fixed-span point loop before and after scheduling."""
import csv
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import UC_HOOK_MEM_WRITE, Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, compile_literal_slot, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY, STOP = 0x151B4B78, 0x151FFF00
POOL = 0x800AA3C8
STEP = struct.pack(">f", 2000 / 9)


def compiler(tmp):
    obj = "build/src/game/generated_1E0560.c.o"
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == "func_151B4B78"]
    raw, refs = compile_literal_slot(tmp, obj, "fixed_span_points", "D_800AA3C8",
                                     2000 / 9, ENTRY, 164)
    fitted, bindings = payload(GAME / obj, "func_151B4B78")
    assert refs == bindings and len(refs) == 2
    changes = [i for i in range(0, 164, 4) if raw[i:i+4] != fitted[i:i+4]]
    assert changes == list(range(80, 132, 4)) + [136]
    assert changes == [int(row["offset"], 0) for row in rows]
    for row, i in zip(rows, changes):
        assert raw[i:i+4] == bytes.fromhex(row["expected"][2:])
        assert fitted[i:i+4] == bytes.fromhex(row["replacement"][2:])

    def bind(code):
        data = bytearray(code)
        struct.pack_into(">H", data, 10, (POOL+0x8000) >> 16)
        struct.pack_into(">H", data, 14, POOL & 0xFFFF)
        return bytes(data)

    return bind(raw), bind(fitted)


def positions():
    x = -1000.
    for _ in range(10):
        yield struct.pack(">fff", x, 0., 0.)
        x = struct.unpack(">f", struct.pack(">f", x + struct.unpack(">f", STEP)[0]))[0]


def guest(programs):
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    off = elf_slot_offset(elf, ENTRY, 164)
    assert programs[1] == elf[off:off+164] == rom[0x1E2028:0x1E20CC]
    assert rom[0x2345CC:0x2345D0] == struct.pack(">I", ENTRY)
    assert rom[0x24EE88:0x24EE8C] == STEP
    for code in programs:
        cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
        cpu.mem_map(0, 0x200000)
        cpu.mem_map(0x15000000, 0x200000)
        cpu.mem_write(ENTRY, code)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.reg_write(reg.UC_MIPS_REG_CP0_STATUS, cpu.reg_read(reg.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
        writes = []

        def record_write(cpu, access, address, size, value, data):
            writes.append((address & 0x1FFFFFFF, size))

        cpu.hook_add(UC_HOOK_MEM_WRITE, record_write)
        for flags in range(256):
            # Include literal aliases with every position and velocity field.
            addr = (POOL - 0x48 - flags*4) if flags < 60 else 0x80100000
            base = addr & 0x1FFFFFFF
            cpu.mem_write(base-4, bytes((flags+i*11) & 255 for i in range(320)))
            cpu.mem_write(base+16, bytes([flags]))
            cpu.mem_write(POOL & 0x1FFFFFFF, STEP)
            expected = cpu.mem_read(base-4, 320)
            expected[20] &= 0xFD
            for i, xyz in enumerate(positions()):
                pos = 4 + 0x48 + 24*i
                expected[pos:pos+12] = xyz
            cpu.reg_write(reg.UC_MIPS_REG_A0, addr)
            writes.clear()
            cpu.emu_start(ENTRY, STOP, count=200)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 1
            assert cpu.mem_read(base-4, 320) == expected
            # The schedules may permute independent stores. Each coordinate
            # must be written once, followed by the single flag update.
            assert writes[-1] == (base+16, 1)
            assert sorted(writes[:-1]) == [
                (base+0x48+24*i+4*j, 4) for i in range(10) for j in range(3)
            ]
    print("256 flag cases per MIPS stream, including 60 constant aliases")


def native(tmp):
    body = (GAME / "src/game/fixed_span_points.c").read_text()
    bits = ", ".join(hex(int.from_bytes(x[:4], "big")) for x in positions())
    code = body + "\nstatic const u32 expected[] = {" + bits + "};\n" + """
int run(void) {
    OwnerPoints3A7C owner;
    u8 *bytes = (u8 *)&owner;
    if (sizeof(owner) != 312 || (u8 *)owner.points - bytes != 72) return 1;
    for (int flag = 0; flag < 256; flag++) {
        for (int j = 0; j < 312; j++) bytes[j] = (u8)(flag + j);
        owner.flags = flag;
        if (func_151B4B78(&owner) != 1 || owner.flags != (flag & ~2)) return 1;
        for (int j = 0; j < 312; j++) {
            if (j == 16) continue;
            u8 target = (u8)(flag + j);
            if (j >= 72 && (j-72)%24 < 12) {
                int k = (j-72)%24;
                target = k < 4 ? (u8)(expected[(j-72)/24] >> (8*k)) : 0;
            }
            if (bytes[j] != target) return 1;
        }
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    path, exe = tmp/"test.c", tmp/"test"

    def run(text, opt):
        path.write_text(text)
        subprocess.run(native_command(opt) + ["-Iconker/src/game", path, "-o", exe], check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(code, opt) == 0
    for old, new in [("9.0f", "10.0f"), ("~2", "~1"), ("position.z", "velocity.z")]:
        assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print(256, "native cases per profile, three negative controls")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        guest(compiler(Path(folder)))
        native(Path(folder))
