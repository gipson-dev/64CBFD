"""Verify callback 40 against the linked slot and exercise the strict emission threshold."""
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command

ENTRY = 0x150E8470
UNIT = "src/game/point_particle.c"
OWNER = "build/src/game/generated_113D60.c.o"
NAME = "func_150E8470"


def replay(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    for base in (0, 0x10000000, 0x15000000):
        cpu.mem_map(base, 0x200000)
    record, effect, stack, stop = 0x100000, 0x110000, 0x180000, 0x151FF000
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(0xA1368, struct.pack(">ffff", .25, .5, 2, .001))
    cpu.mem_write(0, struct.pack(">f", .5))
    cpu.mem_write(record + 12, b"\x07")
    cpu.mem_write(record + 1, b"\x0c")
    rnd, sample, spawn, copy = 0x150ADA20, 0x150ADA68, 0x15130280, 0x10022EC0

    def read(addr, fmt):
        return struct.unpack(">" + fmt, cpu.mem_read(addr, struct.calcsize(">" + fmt)))

    def hook(uc, addr, size, data):
        calls.append(addr)
        sp = uc.reg_read(reg.UC_MIPS_REG_SP)
        assert sp == stack - 272
        a, b, c, d = [uc.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        result = 1
        if addr == spawn:
            assert (b, c, d) == (1, 0, 12) and read(sp + 16, "II") == (7, 12)
            assert read(a + 0x30, "9f") == (3, -5, 7, 0, 0, 0, 0, 0, 0)
            assert read(a + 0x24, "fff") == (2, 115.5, 115.5)
            assert read(a + 0x58, "I") == (0x80DEC7,)
            assert read(a + 0xA, "h") == (142,)
            result = effect if success else 0
        elif addr == copy:
            assert a == effect + 0xA8 and c == 12
            assert read(b, "4Bff") == (0, 0, 5, 5, 6.5, 6.5)
            uc.mem_write(a, bytes(uc.mem_read(b, c)))
            result = a
        uc.reg_write(reg.UC_MIPS_REG_V0, result)

    for addr in (rnd, sample, spawn, copy):
        cpu.mem_write(addr, struct.pack(">II", 0x03E00008, 0xC4000000 if addr == sample else 0))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr)
    for case in range(128):
        success, dt, initial = case & 1, (case >> 1) & 3, (case >> 3) * .25
        calls = []
        cpu.mem_write(0xBE9A4, struct.pack(">f", dt))
        cpu.mem_write(record + 40, struct.pack(">4f", 3, -5, 7, initial))
        cpu.mem_write(stack - 272, bytes([case]) * 272)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.reg_write(reg.UC_MIPS_REG_A0, record)
        cpu.emu_start(ENTRY, stop, count=3000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        expected = [sample]
        value = initial + .5 * dt
        while value > 1:
            expected += [rnd]*2 + [sample]*3 + [rnd]*4 + [sample, spawn] + [copy]*success
            value -= 1
        assert calls == expected and read(record + 52, "f") == (value,)


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(part) for line in plan.splitlines() for part in line.split("&&")
            if "/cc -c " in part and part.strip().endswith(" " + UNIT)]
    obj = tmp / "raw.o"
    assert cmd[-3] == "-o"
    subprocess.run([*cmd[:-2], obj, UNIT], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert len(raw) == 948 and len(refs) == 23
    mapped = {i: [(kind, "D_800A1374" if name == ".rodata" else name) for kind, name in rows]
              for i, rows in refs.items()}
    assert (raw, mapped) == payload(GAME / OWNER, NAME)
    assert sections(obj)[".rodata"][1] == struct.pack(">f", .001).ljust(16, b"\0")
    subprocess.run(["python3", "-B", "scripts/verify-child-pool.py"], cwd=GAME.parent, check=True)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, ENTRY, 948)
    replay(elf[pos:pos+948])
    native(tmp)
    print("237 direct words, 23 bindings, 128 guest and 384 native cases, 3 negative controls")


def native(tmp):
    body = (GAME / UNIT).read_text()
    fixture = Path(__file__).with_suffix(".c").read_text()
    for opt in ("-O0", "-O2", "-O3"):
        cases = [(body, 0)]
        if opt == "-O2":
            for old, new in (("if (emitter->accumulator > 1.0f)", "if (emitter->accumulator >= 1.0f)"),
                             ("definition.velocity.x = zero", "definition.velocity.x = 1"),
                             ("0.001f", "0.002f")):
                assert body.count(old) == 1
                cases.append((body.replace(old, new), 42))
        for code, expected in cases:
            path = tmp / "particle.c"
            exe = tmp / "particle"
            path.write_text(code + fixture)
            subprocess.run([*native_command(opt), "-fno-strict-aliasing", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == expected


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
