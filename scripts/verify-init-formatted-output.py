"""Compare Init formatted output against the complete retail routine and helpers."""
from pathlib import Path
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x100020D0
NAME = "func_100020D0"
SOURCE = "src/init_2070.c"
OBJ = "build/" + SOURCE + ".o"
ROM = (GAME / "conker.us.bin").read_bytes()


def cases():
    yield "", ()
    yield "literal", ()
    yield "%%", ()
    yield "%%:%c:%s", (81, 0x43000)
    yield "A%cB%c!", (65, 66)
    for width in (0, 1, 2, 31, 32, 33, 34, 64, 65, 66, 99):
        for sign in ("", "-"):
            yield "pre%" + sign + str(width) + "c.", (65,)
        for w in (width, -width):
            yield "%*.*c", (w, 3, 90)
            yield "[%*.*s]", (w, 3, 0x43000)


def replay(code, numeric=False):
    from unicorn import UC_HOOK_CODE
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_map(0, 0x90000)
    cpu.mem_write(0x10001000, ROM[0x1000:0x290D0])
    cpu.mem_write(0x2A000, ROM[0x2A000:0x2C080])
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(0x43000, b"abcdef\0")
    emit = 0x1002D000
    cpu.mem_write(emit, struct.pack(">II", 0x03e00008, 0))

    def writer(cpu, pc, size, data):
        state, ptr, length = [cpu.reg_read(r) for r in
                              (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1, reg.UC_MIPS_REG_A2)]
        assert state == 7 + len(chunks) and 0 < length <= 32
        chunks.append(bytes(cpu.mem_read(ptr & 0x1fffffff, length)))
        cpu.reg_write(reg.UC_MIPS_REG_V0, 0 if len(chunks) == fail else state + 1)

    cpu.hook_add(UC_HOOK_CODE, writer, begin=emit, end=emit)
    rows = []
    inputs = cases()
    if numeric:
        inputs = ((fmt, struct.unpack(">ii", struct.pack(">d", value)))
                  for fmt in ("%f", "%+.2f", "%e", "%G", "% .3g")
                  for value in (1., -1.5, 0.25, -0., 123.2))
    for fmt, args in inputs:
        cpu.mem_write(0x41000, fmt.encode() + b"\0")
        cpu.mem_write(0x42000, b"".join(struct.pack(">i", x) for x in args) + bytes(16))
        expected = None
        for fail in itertools.count():
            chunks = []
            for name, val in zip(("A0", "A1", "A2", "A3", "SP", "RA"),
                                 (emit, 7, 0x41000, 0x42000, 0x70000, 0x80000)):
                cpu.reg_write(getattr(reg, "UC_MIPS_REG_" + name), val)
            cpu.emu_start(ENTRY, 0x80000, count=30000)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x80000
            n = cpu.reg_read(reg.UC_MIPS_REG_V0)
            if not fail:
                expected = chunks
                values = tuple("abcdef" if x == 0x43000 else x for x in args)
                if numeric:
                    values = struct.unpack(">d", struct.pack(">ii", *args))
                assert b"".join(chunks) == (fmt % values).encode() + b"\0", (fmt, args, chunks)
            else:
                assert chunks == expected[:fail]
            assert n == sum(map(len, chunks[:-1] if fail else chunks))
            rows.append((fmt, args, fail, chunks, n))
            if fail == len(expected):
                break
    return rows


# Model the o32 argument cursor on SDK32. Numeric helpers are outside these output cases.
DRIVER = r"""
#include <ultra64.h>
#include "string.h"
@struct
u8 D_8002AAF0[] = "                                ";
u8 D_8002AB14[] = "00000000000000000000000000000000";
u8 D_8002BF80[] = "hlL", D_8002BF84[] = " +-#0";
s32 D_8002BF8C[] = {1,2,4,8,16};
char *strchr(const char *s, s32 ch) {
    do { if (*s == ch) return (char *)s; } while (*s++);
    return NULL;
}
typedef s32 *va_list;
#define va_arg(ap, type) (((type *)((ap) += (sizeof(type) + 3) / 4))[-1])
typedef PrintConversion struct246;
static void func_10001550(struct246 *st, u8 code) { __builtin_trap(); }
static int conversion;
static void _Litob(PrintConversion *st, s32 code) { conversion = code; }
size_t strlen(const char *p) { int n=0; while (p[n]) n++; return n; }
@dispatch
@body
static struct vector {
    u8 fmt[24];
    s32 args[4], fail, calls, total, sizes[16];
    u8 bytes[128];
} rows[] = {@rows};
static struct vector *row;
static s32 calls, offset;
static s32 writer(s32 state, u8 *bytes, s32 size) {
    if (state != 7 + calls || calls >= row->calls || size != row->sizes[calls]) __builtin_trap();
    for (s32 j=0; j<size; j++) if (bytes[j] != row->bytes[offset++]) __builtin_trap();
    return ++calls == row->fail ? 0 : state + 1;
}
int run(void) {
    /* Check dispatch before the 64-bit arithmetic helper runs. */
    for (int i=0; i<4; ++i) {
        PrintConversion st = {0};
        u8 buf[32] = {0};
        s32 value = -42, *cursor = &value;
        st.flags = 8;
        st.length = i == 2 ? 'h' : 0;
        conversion = 0;
        func_10002718(&st, &cursor, "dXuo"[i], buf);
        if (conversion != "dXuo"[i] || cursor != &value + 1) return 2;
        if (st.num.value != (i == 0 ? -42LL : i == 2 ? 65494LL : 4294967254LL)) return 3;
        if (buf[0] != (i == 0 ? '-' : '0') || (i == 1 && buf[1] != 'X')) return 4;
        if (st.text != buf + (i == 1 ? 2 : 1)) return 5;
    }
    for (row=rows; row<rows+sizeof(rows)/sizeof(*rows); row++) {
        calls = offset = 0;
        for (int j=0; j<4; j++)
            if (row->args[j] == 0x43000) row->args[j] = (s32)"abcdef";
        if (func_100020D0(writer, 7, row->fmt, row->args) != row->total || calls != row->calls) return 1;
    }
    return 0;
}
"""


def native(tmp, source, rows):
    layout = source[source.index("typedef struct {"):source.index("} PrintConversion;")+18]
    body = source[source.index("#define READ_FORMAT_WORD"):source.index("#undef READ_FORMAT_WORD")]
    vectors = []
    for fmt, args, fail, chunks, n in rows:
        sizes = ",".join(str(len(c)) for c in chunks)
        data = ",".join(map(str, b"".join(chunks)))
        words = ",".join(map(str, args)) or "0"
        vectors.append(f'{{"{fmt}",{{{words}}},{fail},{len(chunks)},{n},{{{sizes}}},{{{data}}}}}')
    start = source.index("void func_10002718(PrintConversion *st,")
    dispatch = source[start:source.index("\n}", start)+2]
    driver = DRIVER.replace("@dispatch", dispatch).replace("@struct", layout).replace("@rows", ",\n".join(vectors))
    path, exe = tmp / "native.c", tmp / "native"
    for opt in ("-O0", "-O2", "-O3"):
        path.write_text(driver.replace("@body", body) + START)
        subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=15)
        print(opt, len(rows), "formatter cases passed")

def verify(tmp, raw, fitted, ledger, source):
    code, refs = payload(raw, NAME)
    target, bindings = payload(fitted, NAME)
    assert len(code) == len(target) == 1608 and len(refs) == len(bindings) == 14
    with ledger.open() as stream:
        guards = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert not guards, "Init formatted output must match directly"
    assert code == target and refs == bindings
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == ENTRY
    call = elf_slot_offset(elf, 0x100020B8, 8)
    assert elf[call:call+8] == ROM[0x20B8:0x20C0] and ROM[0x20B8:0x20BC] == bytes.fromhex("0c000834")
    pos = elf_slot_offset(elf, ENTRY, 1608)
    retail = ROM[0x20D0:0x2718]
    assert elf[pos:pos+1608] == retail == struct.pack(">402I", *bound_blob(target, bindings, symbols))
    from tools.experiments.game_actor_classifier_candidates import sections
    from tools.pad_generated_object import parse_object
    name = "func_10002718"
    with ledger.open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))
    body, links = payload(raw, name)
    fitted_body, fitted_links = payload(fitted, name)
    assert len(body) == 420 * 4 and body == fitted_body and len(links) == 7
    table = "jtbl_8002BFA4_init"
    assert symbols[table] == 0x8002BFA4 and symbols[name] == 0x10002718
    for offset, kind in ((88, "R_MIPS_HI16"), (96, "R_MIPS_LO16")):
        assert list(links[offset]) == [(kind, ".rodata")]
        links[offset] = fitted_links[offset]
        assert list(links[offset]) == [(kind, table)]
    assert links == fitted_links
    slot = elf_slot_offset(elf, symbols[name], 1688)
    linked = struct.pack(">420I", *bound_blob(body, links, symbols))
    assert linked + bytes(8) == ROM[0x2718:0x2DB0] == elf[slot:slot+1688]
    assert struct.pack(">I", 0x0C0009C6) in retail
    # The dense switch covers 'E' through 'x'. Resolve every .text offset.
    sec = sections(raw)
    base = symbols[name] - parse_object(raw)[1][name]["value"]
    offsets = struct.unpack(">52I", sec[".rodata"][1])
    assert list(struct.iter_unpack(">II", sec[".rel.rodata"][1])) == [
        (i * 4, 0x102) for i in range(52)]
    assert struct.pack(">52I", *(base + x for x in offsets)) == ROM[0x2BFA4:0x2C074]
    rows = replay(retail)
    direct = struct.pack(">402I", *bound_blob(code, refs, symbols))
    assert direct == retail
    assert replay(direct) == rows
    print(len(rows), "raw IDO and retail cases matched")
    numeric = replay(retail, True)
    assert replay(direct, True) == numeric
    print(len(numeric), "guest float output cases matched")
    native(tmp, source.read_text(), rows)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OBJ}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        raw = tmp / "formatter.o"
        subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
        verify(tmp, raw, GAME / OBJ, GAME / "retail_word_patches.us.csv", GAME / SOURCE)
