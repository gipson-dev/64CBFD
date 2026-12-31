"""Verify bone attachment emitter scheduling from fresh IDO output and US fixtures."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_15190898"
SOURCE = "src/game/generated_1BA1D0.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1796 and len(refs) == len(bindings) == 36
    assert hashlib.sha256(code).hexdigest() == "e5ca96d185fb1e4b997df69d6a5b5a408620ab78dc5c3834ee30f8a940da7ec3"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    # IDO emits the random slot walk directly, including its branch delay slot.
    assert all(i * 4 not in changed for i in (250, 251, 255, 257, 260, 261))
    assert len(rows) == 84 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x15190898
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x1BDD48:0x1BE44C]
    assert elf[pos:pos+1796] == retail
    truth = struct.unpack(">449I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    callback = elf_slot_offset(elf, 0x8008BB28, 4)
    assert elf[callback:callback+4] == rom[0x2305E8:0x2305EC] == struct.pack(">I", symbols[NAME])
    candidate = runner(struct.pack(">449I", *bound_blob(code, refs, symbols)))
    reference = runner(retail)
    seen = set()
    for case in range(1024):
        expected = reference(case)
        assert candidate(case) == expected, case
        seen.update(pc for pc in expected[0] if isinstance(pc, int))
    assert seen == set(HELPERS), seen
    print("449 words, 84 guards, 1024 paired attachment emitter cases passed")


HELPERS = (0x1513D524, 0x15143134, 0x1513F680, 0x150ADA20, 0x1504715C,
           0x1516972C, 0x10022EC0, 0x151491F4)


def runner(code):
    """Model creation, transforms, detach, random draws, ground, disposal, copy and fallback."""
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
    from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_SP, UC_MIPS_REG_PC, UC_MIPS_REG_RA, UC_MIPS_REG_V0

    entry = 0x15190898
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    for base in (0, 0x10000000, 0x15000000):
        cpu.mem_map(base, 0x200000)
    cpu.mem_write(entry, code)
    initial = cpu.context_save()
    calls = []

    def put(addr, fmt, *values):
        cpu.mem_write(addr, struct.pack(">" + fmt, *values))

    def helper(u, pc, size, ctx):
        nonlocal random, born
        src, dst, count = [u.reg_read(UC_MIPS_REG_A0 + i) & 0x1fffffff for i in range(3)]
        result = 0
        calls.append(pc)
        if pc == 0x15143134:
            calls.append((src, dst, count))
            u.mem_write(dst, bytes(u.mem_read(src, 12)))
        elif pc == 0x150ADA20:
            random = (random * 1664525 + 1013904223) & 0xffffffff
            result = random
        elif pc == 0x1513D524:
            calls.append(bytes(u.mem_read(src, 70)))
            if success:
                result = 0x80120000 + born * 512
                born += 1
        elif pc == 0x1504715C:
            u.mem_write(src, bytes(range(36)))
        elif pc == 0x151491F4 and success:
            result = 0x80122000
        elif pc == 0x10022EC0:
            assert count in (12, 96)
            u.mem_write(src, bytes(u.mem_read(dst, count)))
            result = u.reg_read(UC_MIPS_REG_A0)
        u.reg_write(UC_MIPS_REG_V0, result)

    for pc in HELPERS:
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)

    random = born = success = 0

    def tick(case):
        nonlocal random, born, success
        calls.clear()
        cpu.context_restore(initial)
        random, born, success = case, 0, case & 1
        n = 1 + (case // 2) % 6
        live = (case // 6) % (n + 1)
        # Modes 0 to 2 exercise mixed slots. Then reject by height, omit bones,
        # mismatch the tag, expire the emitter or mark the parent inactive.
        mode = case // 128 % 8
        cpu.mem_write(0x100000, bytes(0x4000))
        cpu.mem_write(0x120000, bytes(0x2100))
        cpu.mem_write(0x17fe00, bytes([case & 255]) * 512)
        put(0xbe9e4, "I", 1)
        put(0xbe9a4, "ff", 1, 0.5)
        put(0x8fa70, "IIIfIhh", 0, n, 0x80103000, 1, n, 20, 5)
        put(0x100010, "IBxhBxxxfII", 0x80101000, int(mode == 5), 0,
            int(mode == 6), 1 + case % 4, live, 0x80102000)
        put(0x101000, "I", int(mode != 7))
        put(0x101118, "f", 15 if mode == 3 else 0)
        put(0x1011d4, "I", 0 if mode == 4 else 0x80110000)
        for j in range(n):
            put(0x103000 + j * 16, "fffI", j + 3, 12, j + 5, 0)
            if j < live:
                put(0x102000 + j * 12, "Ii", 0x80121000 + j * 512, (case + j) % 3)
        cpu.reg_write(UC_MIPS_REG_A0, 0x80100000)
        cpu.reg_write(UC_MIPS_REG_RA, entry + 4096)
        cpu.reg_write(UC_MIPS_REG_SP, 0x180000)
        cpu.emu_start(entry, entry + 4096, count=10000)
        assert cpu.reg_read(UC_MIPS_REG_PC) == entry + 4096
        assert cpu.reg_read(UC_MIPS_REG_SP) == 0x180000
        return tuple(calls), cpu.mem_read(0x100000, 0x4000), cpu.mem_read(0x120000, 0x2100)

    return tick


def native(folder, source, reference):
    """Check native free-list links and detached velocities against guest memory."""
    from tools.tests.test_game_projected_packet_draw import native_command

    code = source.read_text()
    start = code.index("typedef struct {\n    f32 x, y, z;\n} AttachmentPoint15190898;")
    end = code.index("\n}", code.index("void func_15190898(", start)) + 2
    rows = []
    for case in range(1024):
        calls, state, children = reference(case)
        values = [*struct.unpack_from(">fi", state, 28), struct.unpack_from(">h", state, 22)[0],
                  calls.count(0x1516972C), calls.count(0x1513F680), calls.count(0x1513D524)]
        for j in range(6):
            child, ticks, link = struct.unpack_from(">IiI", state, 8192+12*j)
            values.extend([(child-0x80120000)//512 if child else -1, ticks,
                           (link-0x80102000)//12 if link else -1])
            values.extend(struct.unpack_from(">fff", children, 4096+512*j+272))
        rows.append("{" + ",".join(map(str, values)) + "}")
    split = code.index("extern f32 D_800A8014;", start)
    harness = r"""
#include <ultra64.h>
#include "structs.h"
""" + code[start:split] + r"""
static s32 D_800BE9E4=1;
static f32 D_800BE9A4=1, D_800BE9A8=0.5f;
static AttachmentPreset15190898 D_800A9D40[1];
static u32 seed;
static int success, born, released, disposed, attempts;
static u8 fallback[64];
static AttachmentChild15190898 pool[16];
AttachmentSetup15190898 D_8008FA70[1];
f32 D_800A8014;
u8 D_800AB310[1], D_800AB404[1];
void *memcpy(void *dst, const void *src, unsigned n) {
    for (unsigned i=0; i<n; ++i) ((u8*)dst)[i]=((const u8*)src)[i];
    return dst;
}
static u32 func_150ADA20(void) { return seed=seed*1664525u+1013904223u; }
static void func_15143134(f32 *src,f32 *dst,u8 *bone) { memcpy(dst,src,12); }
static void func_1513F680(struct171 *p,u8 a,u8 b,u8 c,u8 d) { ++released; }
static void func_1516972C(struct102 *p) { ++disposed; }
void func_1504715C(void *out,void *parent) {
    for(int j=0;j<36;j++) ((u8*)out)[j]=j;
}
void *func_1513D524(void *p,u8 a,u8 b,u8 c,u8 d,u8 e,s32 f,u8 g,s32 h) {
    ++attempts;
    return success ? &pool[born++] : NULL;
}
u8 *func_151491F4(s16 a,s8 b,s8 c,u8 d,u8 e,s32 f,u8 g,s32 h) {
    return success ? fallback : NULL;
}
""" + code[split:end]
    harness += "\nstatic const f32 expected[][42]={\n" + ",\n".join(rows) + r"""
};
static u8 bones[64];
static AttachmentAnchor15190898 anchors[6];
static AttachmentSlot15190898 slots[6];
static AttachmentParent15190898 parent;
static AttachmentEmitter15190898 self;
static int test(void) {
    for(int n=0;n<1024;n++) {
        const f32 *r=expected[n];
        int count=1+n/2%6, live=n/6%(count+1), mode=n/128;
        seed=n; success=n&1; born=released=disposed=attempts=0;
        for(unsigned j=0;j<sizeof(pool);j++) ((u8*)pool)[j]=0;
        for(int j=0;j<6;j++){
            slots[j]=(AttachmentSlot15190898){0};
            anchors[j].pos=(AttachmentPoint15190898){j+3,12,j+5};
            if(j<live){ slots[j].child=&pool[8+j]; slots[j].ticks=(n+j)%3; }
        }
        D_8008FA70[0]=(AttachmentSetup15190898){0,{0},count,anchors,1,count,20,5};
        parent.active=mode!=7; parent.height=mode==3?15:0; parent.bones=mode==4?NULL:bones;
        self.actor=&parent; self.tag=mode==5; self.timer=0; self.flags=mode==6;
        self.amount=1+n%4; self.used=live; self.slots=slots;
        func_15190898(&self);
        if(self.amount!=r[0] || self.used!=r[1] || self.timer!=r[2] ||
           disposed!=r[3] || released!=r[4] || attempts!=r[5]) return 1;
        r+=6;
        for(int j=0;j<6;j++,r+=6){
            AttachmentPoint15190898 v=pool[8+j].motion.velocity;
            if((slots[j].child?slots[j].child-pool:-1)!=r[0] || slots[j].ticks!=r[1] ||
               (slots[j].next?slots[j].next-slots:-1)!=r[2] ||
               v.x!=r[3] || v.y!=r[4] || v.z!=r[5]) return 2;
        }
    }
    return 0;
}
void _start(void) { int result=test(); __asm__ volatile("int $0x80" :: "a"(1), "b"(result)); }
"""
    src, exe = folder / "emitter.c", folder / "emitter"
    src.write_text(harness)
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run([*native_command(opt), "-mstackrealign", src, "-o", exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=10)
        print(opt, "1024 native cases passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "emitter.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
        retail = (GAME / "conker.us.bin").read_bytes()[0x1BDD48:0x1BE44C]
        native(Path(folder), GAME / SOURCE, runner(retail))
