"""Check script packet ABI, provider selection and count restoration on US builds."""
import csv
from pathlib import Path
import runpy
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_0, UC_MIPS_REG_PC

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
SOURCE = "src/game_C8950.c"
OBJECT = "build/" + SOURCE + ".o"
PACKET = 0x800D2F60
COUNT = 0x800D3840
ROM = (GAME / "conker.us.bin").read_bytes()
GROUPS = (*range(1, 13), 14, 15)


def bind(code, refs):
    """Apply the absolute data bindings with the signed low-half carry."""
    data = bytearray(code)
    for offset, entries in refs.items():
        (kind, symbol), = entries
        assert kind in ("R_MIPS_HI16", "R_MIPS_LO16") and symbol.startswith("D_")
        address = int(symbol[2:], 16)
        if kind == "R_MIPS_HI16":
            assert data[offset+2:offset+4] == bytes(2)
            value = (address + 0x8000) >> 16
        else:
            value = address + struct.unpack_from(">h", code, offset+2)[0]
        struct.pack_into(">H", data, offset+2, value & 65535)
    return bytes(data)


def replay(entry, table, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, ROM[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, ROM[0x2275E0:0x255880])
    cpu.mem_write(entry, code)

    def put(addr, *values):
        cpu.mem_write(addr & 0x1FFFFFFF, struct.pack(f">{len(values)}I", *values))

    def get(addr, n):
        return struct.unpack(f">{n}I", cpu.mem_read(addr & 0x1FFFFFFF, 4*n))

    def reg(i):
        return cpu.reg_read(UC_MIPS_REG_0 + i)

    providers = get(table, 15)
    assert tuple(i+1 for i, p in enumerate(providers) if p) == GROUPS

    def provider(machine, pc, size, user):
        assert pc == providers[group-1]
        assert (reg(4), reg(5), reg(6)) == (selector, key, PACKET)
        assert get(COUNT, 1) == (count+2,)
        assert get(PACKET, 14) == expected
        calls.append(pc)
        put(COUNT, 0x12345678)
        machine.reg_write(UC_MIPS_REG_0 + 2, 0x95000000 + case)

    for address in set(providers) - {0}:
        put(address, 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, provider, begin=address, end=address)

    sp, stop = 0x801F0000, 0x15001000
    for case in range(672):
        calls = []
        wrapper = case >= 616 and entry == 0x1509BFB0
        group = 2 if wrapper else GROUPS[case % 14]
        count = 1 if wrapper else case // 14 % 11
        selector = case * 73 & (255 if wrapper else 4095)
        key = 0x81000000 + case
        args = tuple(0x71000000 + 17*case + j for j in range(10))
        expected = (selector, key, *args[:count]) + (0xCCCCCCCC,)*(12-count)
        put(PACKET, *([0xCCCCCCCC]*14))
        put(COUNT, 500+case)
        put(sp+16, *args[1:])
        cpu.mem_write(0xCC40F, bytes([selector & 255]))
        registers = (0, key, args[0], 0) if wrapper else (count, group*4096+selector, key, args[0])
        for i, value in enumerate(registers, 4):
            cpu.reg_write(UC_MIPS_REG_0 + i, value)
        cpu.reg_write(UC_MIPS_REG_0 + 29, sp)
        cpu.reg_write(UC_MIPS_REG_0 + 31, stop)
        cpu.emu_start(0x1508EB90 if wrapper else entry, stop, count=600)
        assert cpu.reg_read(UC_MIPS_REG_PC) == stop and reg(29) == sp
        assert len(calls) == 1 and reg(2) == 0x95000000 + case
        assert get(COUNT, 1) == (500+case,) and get(PACKET, 14) == expected


def native(work, name, table, body):
    harness = """
typedef int s32;
typedef __builtin_va_list va_list;
#define va_start __builtin_va_start
#define va_arg __builtin_va_arg
#define va_end __builtin_va_end
s32 D_800D3840, D_800D2F60[14];
static int n, calls, error;
static int provider(int group, int sel, int key, int *p) {
    int count = n / 14 % 11;
    calls++;
    if (p != D_800D2F60 || D_800D3840 != count + 2 ||
        group != n%14 + 1 + (n%14 >= 12) || sel != ((n*73)&4095) ||
        key != -500-n || p[0] != sel || p[1] != key) error = 1;
    for (int j=0; j<12; j++)
        if (p[j+2] != (j<count ? n*17+j : -1)) error = 1;
    D_800D3840 = -1;
    return -700-n;
}
"""
    for j in GROUPS:
        harness += f"static int p{j}(int a,int b,int *p){{return provider({j},a,b,p);}}\n"
    entries = ",".join(f"p{j}" if j in GROUPS else "0" for j in range(1, 16))
    harness += f"int (*D_{table:X}[])(int,int,int*)={{{entries}}};\n" + body
    harness += """
__attribute__((force_align_arg_pointer)) void _start(void) {
    for (n=0; n<672; n++) {
        int group = n%14 + 1 + (n%14 >= 12), x=n*17;
        D_800D3840 = 500+n;
        for (int j=0; j<14; j++) D_800D2F60[j]=-1;
        int r = DISPATCH(n/14%11,group*4096+(n*73&4095),-500-n,
                         x,x+1,x+2,x+3,x+4,x+5,x+6,x+7,x+8,x+9);
        if (r != -700-n || D_800D3840 != 500+n || calls != n+1) error = 1;
    }
    __asm__ volatile("int $0x80"::"a"(1),"b"(error):"memory");
}
""".replace("DISPATCH", name)
    source, exe = work / "test.c", work / "test"
    for opt in ("-O0", "-O2", "-O3"):
        for i, variant in enumerate((harness, harness.replace("0xfff;", "0xff;"),
                                     harness.replace("count + 2;", "count + 1;"))):
            source.write_text(variant)
            subprocess.run(native_command(opt) + [source, "-o", exe], check=True)
            assert subprocess.run([exe]).returncode == int(i != 0)


def verify(work):
    text = (GAME / SOURCE).read_text()
    plan = subprocess.check_output(["make", "-n", "-W", SOURCE, OBJECT], cwd=GAME,
                                   text=True, stderr=subprocess.DEVNULL)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if line.startswith("../ido/") and line.endswith(" " + SOURCE)]
    raw_object = work / "dispatch.o"
    subprocess.run(cmd[:-2] + [raw_object.relative_to(GAME), SOURCE], cwd=GAME, check=True)
    read_elf = runpy.run_path(str(ROOT / "scripts/verify-assembly-inventory.py"))["read_elf"]
    base, game = read_elf((GAME / "build/conker.us.elf").read_bytes())[0][".game"]
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        ledger = list(csv.DictReader(f))
    for entry, table, callers in [(0x1509BE40, 0x80088498, 106), (0x1509BFB0, 0x800884D4, 71)]:
        name = f"func_{entry:X}"
        jal = 0x0C000000 | ((entry >> 2) & 0x03FFFFFF)
        sites = [base + 4*i for i, (word,) in enumerate(struct.iter_unpack(">I", game)) if word == jal]
        assert len(sites) == callers
        for site in sites:
            assert struct.unpack_from(">I", ROM, site-0x15000000+0x2D4B0)[0] == jal
        offset = entry-0x15000000+0x2D4B0
        slot = ROM[offset:offset+368]
        assert game[entry-base:entry-base+368] == slot
        raw, refs = payload(raw_object, name)
        fitted, bindings = payload(GAME / OBJECT, name)
        assert len(raw) == 372 and len(refs) == 16
        assert raw[:64] == fitted[:64] and bind(fitted, bindings) == slot
        guards = [r for r in ledger if r["function"] == name]
        assert len(guards) == 13 and min(int(r["offset"], 0) for r in guards) == 64
        for code in (slot, bind(raw, refs)):
            replay(entry, table, code)
        start = text.index("s32 " + name + "(s32 count, ...) {")
        native(work, name, table, text[start:text.index("\n}", start)+2])
        print(name, callers, "direct calls, 672 cases per stream and native profile", flush=True)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as tmp:
        verify(Path(tmp))
