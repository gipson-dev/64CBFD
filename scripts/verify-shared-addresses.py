"""Verify IDO relocation pairing, linked bytes and behavior of shared-base loads."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

C = ROOT / 'conker'
UNITS = {
    'game_981E0': (0x1507515C, 0x150727F0),
    'game_83300': (0x150626EC,),
    'game/generated_CD5A0': (0x150A019C,),
    'game/generated_CDE80': (0x150A29C8,),
    'game/generated_215960': (0x151EA15C,),
    'game/generated_90840': (0x15063C60,),
    'game/generated_20A3A0': (0x151DCEF0, 0x151DCFD8),
}


def verify(tmp, private=None):
    elf = ((private / 'test.elf') if private else C / 'build/conker.us.elf').read_bytes()
    rom = (C / 'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    with (private / 'guards.csv' if private else C / 'retail_word_patches.us.csv').open() as f:
        guards = {row['function'] for row in csv.DictReader(f)}
    streams = {}
    for unit, addresses in UNITS.items():
        obj = private / (Path(unit).name+'.o') if private else C / ('build/src/'+unit+'.c.o')
        for addr in addresses:
            name = f'func_{addr:08X}'
            assert name not in guards and syms[name] == addr
            data, refs = payload(obj, name)
            if private:
                raw, original = payload(Path(str(obj)+'.compact'), name)
                assert raw == data and list(original.items()) == list(refs.items())
            offset = elf_slot_offset(elf, addr, len(data))
            pos = addr - 0x15000000 + 0x2D4B0
            count = len(data)//4
            truth = list(struct.unpack_from(f'>{count}I', rom, pos))
            linked = list(struct.unpack_from(f'>{count}I', elf, offset))
            words = list(bound_blob(data, refs, syms, elf_order=True))
            assert truth == linked == words, name
            streams[addr] = truth, linked, words
            # Check every nonzero field addend with a base spanning signed LO16 carry.
            for i, rows in refs.items():
                kind, symbol = rows[0]
                if kind != 'R_MIPS_LO16' or data[i+2:i+4] == bytes(2):
                    continue
                addend = int.from_bytes(data[i+2:i+4], 'big', signed=True)
                high = next(j for j in reversed(list(refs)[:list(refs).index(i)])
                            if refs[j] == [('R_MIPS_HI16', symbol)])
                for low in (0x1000, 0x7FFC, 0x8000, 0xFFFC):
                    base = 0x80400000 + low
                    moved = bound_blob(data, refs, {**syms, symbol: base}, elf_order=True)
                    assert moved[high//4] & 65535 == (base+addend+0x8000) >> 16
                    assert moved[i//4] & 65535 == (base+addend) & 65535
    print('Nine linked functions and signed relocation carries passed', flush=True)
    actors(tmp, streams)
    records(tmp, streams, rom, elf)
    from tools.tests.test_game_multiplayer_panel import PanelTests
    PanelTests.setUpClass()
    panel = PanelTests()
    panel.test_guest()
    panel.test_native()
    if not private:
        panel.test_linked_results()
    print('Panel checks passed')


def actors(tmp, streams):
    from tools.tests import game_linked_actor_request_oracle as request
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x15000000, 0x100000)
    for addr in (0x1507515C, 0x150626EC):
        code = streams[addr][2]
        cpu.mem_write(addr, struct.pack(f'>{len(code)}I', *code))
    base, stride = 0x800CC2D0, 812
    helper = 0x15060F28
    cpu.mem_write(helper, bytes.fromhex('03e0000800000000'))

    def hook(machine, pc, size, unused):
        calls.append((machine.reg_read(reg.UC_MIPS_REG_A0), machine.reg_read(reg.UC_MIPS_REG_A1)))

    cpu.hook_add(UC_HOOK_CODE, hook, begin=helper, end=helper)
    for n in range(2048):
        owner = n % 26
        bank = bytearray(26*stride)
        first = 0
        expected = []
        for i in range(26):
            active = (i+n) % 4
            tag = 255 if (i+n) % 3 == 0 else 17
            match = i == 25 or (n % 5 and (i+n) % 9 == 0)
            action = 255 if (i+n) % 2 else 1
            struct.pack_into('>IB', bank, i*stride, active, tag)
            bank[i*stride+0x65] = owner+1 if match else 0
            bank[i*stride+0x127] = action
            if active and match:
                if tag != 255 and not first:
                    first = base+i*stride
                if i < 25 and action == 255:
                    expected.append((base+i*stride, n))
        calls = []
        cpu.mem_write(base & 0x1FFFFFFF, bytes(bank))
        for addr in (0x1507515C, 0x150626EC):
            cpu.reg_write(reg.UC_MIPS_REG_SP, 0x300000)
            cpu.reg_write(reg.UC_MIPS_REG_RA, 0x150F0000)
            cpu.reg_write(reg.UC_MIPS_REG_A0, base+owner*stride)
            cpu.reg_write(reg.UC_MIPS_REG_A1, n)
            cpu.emu_start(addr, 0x150F0000, count=2000)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x150F0000
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x300000
            if addr == 0x1507515C:
                assert cpu.reg_read(reg.UC_MIPS_REG_V0) == first
        assert expected == calls and cpu.mem_read(base & 0x1FFFFFFF, len(bank)) == bank
    assert request.source.SELECTED.strip() in (C/'src/game_83300.c').read_text()
    with patch.object(request, 'o', tmp):
        request.native_suite()
    src = (C/'src/game_981E0.c').read_text()
    start = src.index('struct127 *func_1507515C(struct127 *owner) {')
    body = src[start:src.index('\n}', start)+2]
    harness = """#include <ultra64.h>
#include "structs.h"
struct127 D_800CC2D0[26];
""" + body + """
static int run(void) {
    int n,i;
    for (n=0;n<65536;n++) {
        struct127 *first=NULL;
        for(i=0;i<26;i++){
            struct127 *a=&D_800CC2D0[i];
            a->interaction_state=(n+i)%4;
            a->id=(n+i)%3 ? 7 : 255;
            a->unk65=(i==25 || (n%5 && (n+i)%9==0)) ? n%26+1 : 0;
            if(!first && a->interaction_state && a->id!=255 && a->unk65) first=a;
        }
        if(func_1507515C(&D_800CC2D0[n%26])!=first) return 1;
    }
    return 0;
}
""" + START
    for opt in ('-O0', '-O2', '-O3'):
        for limit in (26, 25):
            path = tmp / 'owner.c'
            path.write_text(harness.replace('i < 26', f'i < {limit}'))
            exe = tmp / 'owner'
            subprocess.run(native_command(opt)+[path, '-o', exe], check=True, cwd=ROOT)
            assert subprocess.run([exe]).returncode == int(limit == 25)
    print('Actor guest and native checks passed', flush=True)


def records(tmp, streams, rom, elf):
    from tools.tests import test_game_record_timer_update_match as timer
    from tools.tests import test_game_record_occupancy_150a29c8_match as occupancy
    for mod, case, addr, unit in (
        (timer, timer.RecordTimerUpdateTests(), 0x150A019C, 'CD5A0'),
        (occupancy, occupancy.RecordOccupancyTests(), 0x150A29C8, 'CDE80'),
    ):
        case.out = case.fresh = tmp
        case.root, case.rom, case.elf = ROOT, rom, elf
        case.truth, case.words, case.raw = streams[addr]
        case.receipt = case.receipts = {}
        assert mod.source.SELECTED.strip() in (C / f'src/game/generated_{unit}.c').read_text()
        if mod is timer:
            case.test_02_guest_flags_unsigned_wrap_thresholds_and_accesses()
            case.test_04_native32_SDK_defined_arithmetic_and_controls()
        else:
            case.test_02_ordered_model_width_bounds_and_original_shift()
            case.test_03_original_all_calls_delay_consumers_and_complete_caller()
            case.test_05_native32_real_SDK_and_effective_controls()
        print(unit, list(case.receipts), flush=True)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=C / 'build') as directory:
        verify(Path(directory))
