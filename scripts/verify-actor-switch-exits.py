"""Verify actor switch exits and their retained GameData jump tables."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import bind_literal_base
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_1C1150.c"
TARGET = "build/" + UNIT + ".o"
SLOTS = [
    ("func_15194BF0", 100, 0x1C20A0, [(52, "jtbl_800A82F0_game"), (112, "jtbl_800A8464_game")]),
    ("func_15194FF4", 123, 0x1C24A4, [(72, "jtbl_800A84C0_game"), (104, "jtbl_800A86A8_game")]),
]


UNITS = {
    'func_15194BF0': ('actor_reaction', 116),
    'func_15194FF4': ('actor_preset', 145),
}


def verify(tmp):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    rom = (GAME / "conker.us.bin").read_bytes()
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(r["function"] in UNITS for r in csv.DictReader(stream))
    for name, words, offset, tables in SLOTS:
        unit, count = UNITS[name]
        output = f"{TARGET}.{unit}.compact"
        cmd, = [shlex.split(part) for line in plan.splitlines() for part in line.split(" && ")
                if "/cc -c " in part and f" -o {output} " in part]
        base = tables[0][1]
        assert cmd[-1] == f"src/game/{unit}.c"
        assert f"--literal-object {base}={output}" in plan
        obj = tmp / (unit + ".o")
        subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
        raw, refs = payload(obj, name)
        fitted, bindings = payload(GAME / TARGET, name)
        assert len(raw) == words * 4 and raw == fitted and len(refs) == 12
        assert list(bind_literal_base(refs, base).items()) == list(bindings.items())
        address = int(name[5:], 16)
        assert symbols[name] == address
        pos = elf_slot_offset(elf, address, len(raw))
        code = struct.pack(f">{words}I", *bound_blob(raw, bindings, symbols, elf_order=True))
        assert code == elf[pos:pos+len(raw)] == rom[offset:offset+len(raw)]
        for i, table in tables:
            assert refs[i] == [("R_MIPS_HI16", ".rodata")]
            assert refs[i+8] == [("R_MIPS_LO16", ".rodata")]
            assert struct.unpack_from(">h", raw, i+10)[0] == symbols[table] - symbols[base]

        # The compiler stores function-relative destinations, one R_MIPS_32 per entry.
        pool = sections(obj)
        assert list(struct.iter_unpack(">II", pool[".rel.rodata"][1])) == [
            (4*i, 0x102) for i in range(count)]
        offsets = struct.unpack_from(f">{count}I", pool[".rodata"][1])
        assert all(x % 4 == 0 and x < len(raw) for x in offsets)
        table = struct.pack(f">{count}I", *(address+x for x in offsets))
        start = elf_slot_offset(elf, symbols[base], len(table))
        at = 0x2275E0 + symbols[base] - 0x80082B20
        assert table == elf[start:start+len(table)] == rom[at:at+len(table)]
        guest(address, code, symbols[base], table, symbols)
        print(name, words, "direct words,", count, "table entries and 256 guest IDs")


def guest(entry, code, base, table, symbols):
    """Exercise the two switch ranges and the out-of-range branches."""
    from unicorn import UC_HOOK_CODE, Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
    from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2,
                                   UC_MIPS_REG_PC, UC_MIPS_REG_RA, UC_MIPS_REG_SP)

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(entry, code)
    cpu.mem_write(base & 0x1FFFFFFF, table)
    actor, stack, stop = 0x110000, 0x180000, 0x15000000
    reaction = entry == 0x15194BF0
    common = {0, 1, 2, 3, 4, 17, 20, 22, 59, 88, 90, 95, 116, 117, 122, 128,
              135, 136, 144, 150, 152, 156, 157, 159, 160, 176, 177, 178, 180}
    active = common | ({91} if reaction else {80, 83, 112, 153})
    helpers = ['func_15136C3C', 'func_15145A50', 'func_1507CD64',
               'func_15190518', 'func_1518F51C']
    calls = []
    for helper in helpers:
        pc = symbols[helper]
        cpu.mem_write(pc, bytes.fromhex('03e0000800000000'))
        cpu.hook_add(UC_HOOK_CODE, lambda uc, addr, size, key: calls.append(key),
                     helper, begin=pc, end=pc)
    for identity in range(256):
        calls.clear()
        cpu.mem_write(actor+4, bytes([identity]))
        for reg, value in [(UC_MIPS_REG_A0, 0x120000), (UC_MIPS_REG_A1, actor),
                           (UC_MIPS_REG_A2, 0), (UC_MIPS_REG_SP, stack), (UC_MIPS_REG_RA, stop)]:
            cpu.reg_write(reg, value)
        cpu.emu_start(entry, stop, count=256)
        assert cpu.reg_read(UC_MIPS_REG_PC) == stop and cpu.reg_read(UC_MIPS_REG_SP) == stack
        if reaction:
            expected = helpers[:2 if identity == 22 else 3] if identity in active else []
        else:
            expected = helpers[3:] if identity in active else helpers[3:4]
        assert calls == expected, (identity, calls, expected)


def native(tmp):
    source = tmp / "exits.c"
    units = [GAME / f"src/game/{unit}.c" for unit, _ in UNITS.values()]
    source.write_text(HARNESS + '\n'.join(f'#include "{path}"' for path in units) + CASES)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "test"
        subprocess.run(native_command(opt) + [source, "-o", exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
        print(opt, "actor exits passed")


HARNESS = r"""
#include <ultra64.h>
#include "structs.h"
struct127 D_800CC2D0[2], actor, source;
u8 D_800BE616, created[256];
int calls, success, preset;
void func_15136C3C(u8 *a, u8 b, u8 c, u8 d, u8 e, u8 f, u8 g, s32 h) {
    calls = calls * 10 + 1;
}
void func_15145A50(struct127 *a) { calls = calls * 10 + 2; }
void func_1507CD64(struct127 *a, s32 b) { __builtin_trap(); }
void func_15063B64(struct127 *a) { __builtin_trap(); }
void func_15190518(u8 *a) { calls = calls * 10 + 3; }
void *func_1518F51C(void *a, u8 b, s16 value, s8 d, s8 e, s8 f, u8 g, s32 h, u8 i, s32 j) {
    calls = calls * 10 + 4;
    preset = value;
    return success ? created : NULL;
}
void *memcpy(void *out, const void *in, u32 size) {
    for (u32 i = 0; i < size; i++) ((u8 *)out)[i] = ((const u8 *)in)[i];
    return out;
}
"""

CASES = r"""
static int run(void) {
    for (int i = 0; i < 6; i++) {
        actor.id = i < 3 ? 22 : 124;
        actor.unk65 = i % 3;
        calls = 0;
        for (int j = 0; j < 2; j++) {
            D_800CC2D0[j].unk232 = 9;
            D_800CC2D0[j].unk218 = (void *)&actor;
        }
        func_15194BF0(NULL, &actor, NULL);
        if (calls != (i < 3 ? 12 : 0) || actor.unk65) return 1;
        for (int j = 0; j < 2; j++) {
            int hit = j + 1 == i % 3;
            if (D_800CC2D0[j].unk232 != (hit ? 10 : 9) ||
                D_800CC2D0[j].unk218 != (hit ? NULL : (void *)&actor)) return 2;
        }
    }
    for (int i = 0; i < 64; i++) {
        u8 *flag = (u8 *)&D_800CC2D0[0] + 0x1AC;
        *flag = 0;
        actor.id = i & 32 ? 180 : 0;
        actor.unk31C = i & 1 ? (void *)&D_800CC2D0[0] : NULL;
        success = i & 2;
        D_800BE616 = i & 4;
        source.id = 255;
        source.unk124 = i & 8 ? 2 : 0;
        calls = preset = 0;
        created[0x90] = 0;
        func_15194FF4(&source, &actor, i & 16);
        int copied = success && D_800BE616 && (i & 16);
        if (calls != 34 || preset != (D_800BE616 ? 250 : 300)) return 3;
        if (*flag != (copied && (i & 1)) || created[0x90] != (copied ? 125 : 0)) return 4;
        if (copied) {
            PresetPayload1C1150 payload;
            memcpy(&payload, created + 0x90, sizeof(payload));
            if (payload.count != 5 || payload.source != (i & 8 ? &D_800CC2D0[1] : &source)) return 5;
        }
    }
    return 0;
}
__attribute__((force_align_arg_pointer)) void _start(void) {
    int status = run();
    __asm__ volatile("int $0x80" : : "a"(1), "b"(status) : "memory");
}
"""

if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
        native(Path(folder))
