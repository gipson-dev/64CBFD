"""Compare the paired animation timer against the linked US MIPS function.

Run from the repo root on Linux with Unicorn, gcc and mips-linux-gnu-objdump.
"""
import ctypes as c
from pathlib import Path
import random
import re
import struct
import subprocess as sp
import tempfile
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_V0, UC_MIPS_REG_PC
k = 'func_1507E2B0'
entry = 0x1507e2b0
dump = sp.check_output(['mips-linux-gnu-objdump', '-d', '--disassemble=' + k, 'conker/build/conker.us.elf'], text=True)
code = bytes.fromhex(''.join(re.findall('(?m)^15[0-9a-f]+:\\s+([a-f0-9]{8})\\s', dump)))
assert len(code) == 272
u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
u.mem_map(0x15000000, 0x100000)
u.mem_map(0x10000, 0xd0000)
u.mem_write(entry, code)
u.mem_write(0x150ada20, bytes.fromhex('03e0000800000000'))
workspace = tempfile.TemporaryDirectory()
d = Path(workspace.name)
s = Path('conker/src/game/generated_AB760.c').read_text()
i = s.index('void ' + k + '(')
(d / 'timer.c').write_text('typedef unsigned char u8; typedef int s32; typedef unsigned u32; u8 D_800C35EA; int D_800BE9E4,calls,roll; int func_150ADA20(void){calls++;return roll;}\n' + s[i:s.index('\n}', i) + 2])
libs = []
for opt in ['-O0', '-O2', '-O3']:
    f = d / (opt + '.so')
    sp.run(['gcc', opt, '-fPIC', '-shared', '-o', f, d / 'timer.c'], check=True)
    lib = c.CDLL(str(f))
    libs.append((getattr(lib, k), c.c_ubyte.in_dll(lib, 'D_800C35EA'), *[c.c_int.in_dll(lib, n) for n in ['D_800BE9E4', 'roll', 'calls']]))

def rng(u, addr, size, data):
    hits.append(addr)
    u.reg_write(UC_MIPS_REG_V0, roll)
u.hook_add(UC_HOOK_CODE, rng, begin=0x150ada20, end=0x150ada20)

assert c.sizeof(c.c_void_p) == 8
random.seed(100)
for n in range(4096):
    hits = []
    a = bytearray(832)
    a[4] = 43 if n % 23 == 0 else 0
    a[295] = 255 if n % 2 else 0
    a[106:111] = bytes([random.randrange(5), random.randrange(5), n % 3, 0, n % 256])
    gate = int(n % 29 == 0)
    delta = random.choice([-2 ** 31, -1, 0, 1, 255, 256, 2 ** 31 - 1, n % 256])
    roll = random.getrandbits(32)
    b = bytearray(320)
    b[288] = int(n % 7 == 0)
    a[796:800] = (0x20000).to_bytes(4, 'big')
    u.mem_write(0x10000, bytes(a))
    u.mem_write(0x20000, bytes(b))
    u.mem_write(0xc35ea, bytes([gate]))
    u.mem_write(0xbe9e4, struct.pack('>i', delta))
    for reg, val in [(UC_MIPS_REG_A0, 0x10000), (UC_MIPS_REG_SP, 0x40000), (UC_MIPS_REG_RA, 0x15000000), (UC_MIPS_REG_V0, roll)]:
        u.reg_write(reg, val)
    u.emu_start(entry, 0x15000000, count=120)
    assert u.reg_read(UC_MIPS_REG_PC) == 0x15000000
    expect = u.mem_read(0x10000, len(a))
    child = c.create_string_buffer(bytes(b))
    # Four prefix bytes align the native pointer at actor offset 0x31C.
    a[796:804] = expect[796:804] = struct.pack('P', c.addressof(child))
    for fn, g, dt, r, ct in libs:
        actor = c.create_string_buffer(b'xxxx' + bytes(a))
        g.value = gate
        dt.value = delta
        r.value = roll
        ct.value = 0
        fn(c.byref(actor, 4))
        assert actor.raw[4:-1] == expect and ct.value == len(hits), (n, expect[106:111], actor.raw[110:115], ct.value, len(hits))
print('4096 paired timer cases passed at O0, O2 and O3')
