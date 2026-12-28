"""Replay parallel array reset with current bounds, fixed destinations and both stack phases."""
import csv
from pathlib import Path
import runpy
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_parallel_array_reset_oracle as oracle
from tools.tests.test_game_parallel_array_reset_match import NATIVE
from tools.tests.test_game_projected_packet_draw import native_command

NAME = 'func_1508DA1C'
ENTRY = 0x1508DA1C
SOURCE = 'src/game/generated_B3020.c'


def compile_owner(tmp, game):
    obj = 'build/' + SOURCE + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f' -o {obj}.compact ' in line]
    prep, = [line for line in plan if line.endswith(' > ' + cmd[-1])]
    with (tmp / 'unit.c').open('wb') as out:
        subprocess.run(shlex.split(prep.split(' > ')[0]), cwd=GAME, stdout=out, check=True)
    subprocess.run(cmd[:-2] + [tmp / 'unit.o', tmp / 'unit.c'], cwd=GAME, check=True)
    raw, refs = payload(tmp / 'unit.o', NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(raw) == len(fitted) == 208 and refs == bindings and len(refs) == 2
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    assert [int(row['offset'], 0) for row in rows] == list(range(116, 136, 4))
    patched = bytearray(raw)
    for row in rows:
        offset = int(row['offset'], 0)
        assert struct.unpack_from('>I', raw, offset)[0] == int(row['expected'], 0)
        struct.pack_into('>I', patched, offset, int(row['replacement'], 0))
    assert patched == fitted
    words, retail = [list(bound_blob(code, refs, oracle.DEFAULT)) for code in (raw, fitted)]
    assert words[29:34] == [retail[i] for i in (30, 29, 32, 33, 31)]
    assert retail == list(struct.unpack_from('>52I', game, ENTRY-0x15000000))
    assert struct.unpack_from('>II', game, 0x9e0f8) == (0x0d423687, 0)
    return words, retail


def guest(words, retail):
    seen = set()
    cases = 0
    redirects = set()
    for case in oracle.cases():
        for phase in (0, 8):
            memory, context = oracle.fixture(case, phase)
            trace = []
            expected = oracle.reference(memory, trace=trace)
            if oracle.read(expected, oracle.STATE, 4) != context:
                redirects.add(case.mode)
            raw, linked = [oracle.ResetModel(code, memory, phase).run() for code in (words, retail)]
            assert raw.events == linked.events and not raw.calls and not linked.calls
            assert raw.memory == linked.memory and oracle.public(raw.memory) == oracle.public(expected)
            assert [e[1:] for e in raw.events if e[0] == 'W' and
                    not oracle.STACK-256 <= e[1] < oracle.STACK+128] == trace
            assert raw.r[16:24] == raw.before[16:24] and raw.r[29] == raw.before[29]
            # The branch delay slot initializes a different scratch register when
            # the second count is nonpositive. Only the fitted code promises retail v0.
            if case.second <= 0:
                assert raw.r[2] == context + 0xf70 and linked.r[2] == context + 0xeb0
            else:
                assert raw.r == linked.r
            seen.update(linked.visits)
            cases += 1
    assert redirects == {1, 2, 3, 4} and seen == set(range(ENTRY, ENTRY+208, 4))
    return cases


def caller(game):
    # The script dispatcher has one direct JAL. Its epilogue preserves v0,
    # even though the C interface has no numerical return contract.
    calls = [0x15000000 + i*4 for i, (op,) in enumerate(struct.iter_unpack('>I', game))
             if op == 0x0d423687]
    assert calls == [0x1509e0f8]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, game)
    stack, stop = 0x180000, 0x15000000
    cpu.mem_write(0xd23b0, struct.pack('>I', oracle.CONTEXT))
    for case in oracle.native_cases():
        memory, context = oracle.fixture(case)
        after = oracle.reference(memory)
        addresses = range(context, context + oracle.SIZE)
        cpu.mem_write(context, bytes(memory[i] for i in addresses))
        cpu.mem_write(stack+32, struct.pack('>II', 0x55aa, stop))
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.emu_start(calls[0], stop, count=3000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack+72
        assert cpu.reg_read(reg.UC_MIPS_REG_S0) == 0x55aa
        offset = 0xeb0 if case.second <= 0 else 0xf70 + 4*case.second
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == context + offset
        assert cpu.mem_read(context, oracle.SIZE) == bytes(after[i] for i in addresses)


def native(tmp):
    text = (GAME / SOURCE).read_text()
    start = text.index('void ' + NAME + '(void) {')
    body = text[start:text.index('\n}', start)+2]
    rows, patches = [], []
    for case in oracle.native_cases():
        before, context = oracle.fixture(case)
        after = oracle.reference(before)
        offset = len(patches)
        for i in range(oracle.SIZE//4):
            value = oracle.read(after, context+i*4, 4)
            if value != oracle.read(before, context+i*4, 4):
                patches.extend((i, value))
        rows.append('{%d,%d,%d,%d,%d}' % (case.first, case.second, case.pattern,
                                           offset, (len(patches)-offset)//2))
    template = NATIVE.replace('CASES', ',\n'.join(rows)).replace('PATCHES', ','.join(map(str, patches)))
    template = '#include "cbfd_function_names.h"\n' + template
    path, exe = tmp / 'native.c', tmp / 'native'
    controls = [('resetEB0[i] = -1', 'resetEB0[i] = 0'), ('reset1070[i] = 1', 'reset1070[i] = 0'),
                ('+ 0xEA4', '+ 0x10'), ('reset12F4[i] = 0', 'reset12F4[i] = 1'),
                ('i < *(s32 *)((u8 *)D_800D23B0 + 0x10)', 'i <= *(s32 *)((u8 *)D_800D23B0 + 0x10)')]
    for profile in ('-O0', '-O2', '-O3'):
        for old, new in [('', ''), *controls]:
            path.write_text(template.replace('SOURCE_BODY', body.replace(old, new)))
            subprocess.run(native_command(profile) + ['-mstackrealign', '-fno-strict-aliasing',
                                                       path, '-o', exe], check=True)
            assert subprocess.run([exe], timeout=15).returncode == (21 if old else 0)
    return len(rows)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    sections, _ = runpy.run_path(str(Path(__file__).with_name('verify-assembly-inventory.py')))['read_elf'](
        (GAME / 'build/conker.us.elf').read_bytes())
    game = sections['.game'][1]
    assert game == (GAME / 'conker.us.bin').read_bytes()[0x2d4b0:0x2275e0]
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        tmp = Path(directory)
        print(guest(*compile_owner(tmp, game)), 'paired guest cases')
        caller(game)
        print(native(tmp), 'native cases per profile')
