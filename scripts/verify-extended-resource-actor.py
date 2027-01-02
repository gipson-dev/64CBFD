"""Check the extended resource actor constructor against its linked and retail US slots."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
NAME = "func_1513264C"
OWNER = "build/src/game/generated_15F680.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def schedule(raw, refs):
    """Check direct allocation setup and the remaining initial ID comparison."""
    words = list(struct.unpack(">256I", raw))
    assert words[54:56] == [0x24040010, 0x24070001]
    assert words[143] == 0x546CFFFC
    assert words[137] == 0x11640007
    diff = ((words[137] >> 21) ^ (words[137] >> 16)) & 31
    words[137] ^= (diff << 21) | (diff << 16)
    return struct.pack(">256I", *words), refs


def check_lookup(code):
    """Execute the lookup through its exit test with a controlled list head."""
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
    from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A3,
                                    UC_MIPS_REG_PC, UC_MIPS_REG_V0)

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000, 0x30000)
    start, head, nodes = 0x10000, 0x20000, 0x30000
    cpu.mem_write(start, code[133*4:145*4])
    cpu.mem_write(head, struct.pack(">I", nodes))
    for n in range(100):
        cpu.mem_write(nodes + 16*n + 4, struct.pack(">I", nodes + 16*((n+1) % 100)))
    for key in (0, 1, 0x7FFF, 0x8000, 0xFFFF):
        for n in range(100):
            cpu.mem_write(nodes + 16*n + 12, struct.pack(">H", key ^ 1))
        for distance in range(101):
            if distance < 100:
                cpu.mem_write(nodes + 16*distance + 12, struct.pack(">H", key))
            cpu.reg_write(UC_MIPS_REG_A0, key)
            cpu.reg_write(UC_MIPS_REG_A1, head)
            cpu.emu_start(start, start+48, count=800)
            assert cpu.reg_read(UC_MIPS_REG_PC) == start+48
            assert cpu.reg_read(UC_MIPS_REG_A3) == nodes + 16*(distance % 100)
            assert cpu.reg_read(UC_MIPS_REG_V0) == 100-distance
            if distance < 100:
                cpu.mem_write(nodes + 16*distance + 12, struct.pack(">H", key ^ 1))


def check_native(tmp):
    text = (GAME / 'src/game/generated_15F680.c').read_text()
    start = text.index('s32 remaining = 100;', text.index('void *func_1513264C('))
    lookup = text[start:text.index('\n        if (remaining <= 0)', start)]
    program = """
#include <stdint.h>
typedef uint16_t u16;
typedef int32_t s32;
typedef struct Node { struct Node *next; u16 id; } Node;
int main(void) {
    Node nodes[100], *node, *D_800DC460 = nodes;
    u16 keys[] = {0, 1, 32767, 32768, 65535}, storage[44];
    unsigned char *descriptor = (unsigned char *)storage;
    int i;
    for (int k = 0; k < 5; ++k) {
        storage[43] = keys[k];
        for (int d = 0; d <= 100; ++d) {
            for (int j = 0; j < 100; ++j) {
                nodes[j].next = &nodes[(j + 1) % 100];
                nodes[j].id = keys[k] ^ (j != d);
            }
            @lookup
            if (remaining != 100 - d || node != &nodes[d % 100]) return 1;
        }
    }
    return 0;
}
"""
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp / 'lookup'
        subprocess.run(['gcc', opt, '-x', 'c', '-', '-o', exe], text=True,
                       input=program.replace('@lookup', lookup), check=True)
        subprocess.run([exe], timeout=5, check=True)


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "actor.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 1024 and len(refs) == len(bindings) == 37
    check_lookup(raw)
    check_lookup(fitted)
    check_native(tmp)
    print("505 lookup cases per MIPS stream and native profile")
    assert schedule(raw, refs) == (fitted, bindings)
    assert sorted(refs.values()) == sorted(bindings.values())
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 1024, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert offsets == [0x224] and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["filename"] == "generated_15F680"
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1513264C
    at = elf_slot_offset(elf, symbols[NAME], 1024)
    image = (GAME / "conker.us.bin").read_bytes()
    retail = image[0x15FAFC:0x15FEFC]
    assert struct.pack(">256I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+1024] == retail
    jal = struct.pack(">I", 0x0C000000 | ((symbols[NAME] >> 2) & 0x03ffffff))
    sites = [i for i in range(0x2D4B0, 0x240000, 4) if image[i:i+4] == jal]
    assert len(sites) == 26
    for i in sites:
        caller = elf_slot_offset(elf, 0x15000000 + i - 0x2D4B0, 8)
        assert elf[caller:caller+8] == image[i:i+8]
    print("256 words verified, 1 guard, 26 calls and delay slots")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
