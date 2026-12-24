"""Check timer activation through the command dispatcher and in native C."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import UC_MIPS_REG_SP, UC_MIPS_REG_RA, UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_V0

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from tools.experiments.game_owner_radial_height_match import elf_slot_offset

GAME = ROOT / 'conker'
ENTRY, CALLER = 0x150A0264, 0x150AE0F8
TABLE, REQUEST, END, STACK = 0xD3010, 0x300000, 0x310000, 0x31F000


def guest(rom, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x80000, 0x60000)
    cpu.mem_map(REQUEST, 0x20000)
    cpu.mem_map(0x150A0000, 0x10000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(CALLER, rom[0xDB5A8:0xDB644])
    registration = rom[0x22CF08:0x22CF0C]
    assert registration == struct.pack('>I', ENTRY)
    cpu.mem_write(0x88420 + 10*4, registration)
    for index in range(10):
        for status in range(256):
            for alias in (False, True):
                target = index * 12
                data = bytearray([0xA5]*120)
                data[target] = status
                value = 0xFFFF0000 | ((status+index+1) & 15)
                if alias:
                    struct.pack_into('>I', data, target+4, value)
                cpu.mem_write(TABLE, bytes(data))
                request = struct.pack('>III', 0xB000 | index, value, 0x12345678)
                cpu.mem_write(REQUEST, request)
                cpu.reg_write(UC_MIPS_REG_SP, STACK)
                cpu.reg_write(UC_MIPS_REG_RA, END)
                cpu.reg_write(UC_MIPS_REG_A0, index if alias else REQUEST)
                cpu.reg_write(UC_MIPS_REG_A1, TABLE+target if alias else 0)
                cpu.emu_start(ENTRY if alias else CALLER, END, count=90)
                if status < 128:
                    data[target] = 128 | (status & 3) | ((value & 15) << 2)
                    data[target+4:target+8] = bytes(4)
                assert cpu.reg_read(UC_MIPS_REG_V0) == int(status < 128)
                assert cpu.reg_read(UC_MIPS_REG_SP) == STACK
                assert cpu.mem_read(TABLE, 120) == data
                assert cpu.mem_read(REQUEST, 12) == request
    print('2560 dispatcher and 2560 in-place guest cases passed', flush=True)


def native(tmp, source):
    harness = r'''
GeneratedCD5A0Record D_800D3010[10];
u16 D_80088510[16], D_8008851C[16];
s32 D_800BE9E4;
static int run(void) {
    if (sizeof(GeneratedCD5A0Record)!=12) return 1;
    for (int status=0; status<256; status++)
    for (int kind=0; kind<16; kind++)
    for (int alias=0; alias<2; alias++)
    for (int i=0; i<10; i++) {
        GeneratedCD5A0Record *record=&D_800D3010[i], request;
        request.value=0xFFFFFFF0U | kind;
        record->flags.word=0xA5A5A5A5U;
        record->flags.bytes.status=status;
        record->value=alias ? request.value : 123;
        record->unk8=456;
        u32 original=record->value;
        int result=func_150A0264(i, alias ? record : &request);
        if (result!=(status<128)) return 2;
        if (record->flags.bytes.status!=(status<128 ? 128|(kind<<2)|(status&3) : status)) return 3;
        if (record->value!=(status<128 ? 0 : original) || record->unk8!=456) return 4;
        for (int j=0; j<3; j++) if (record->flags.bytes.pad1[j]!=165) return 5;
    }
    func_150A00F0();
    GeneratedCD5A0Record cmd;
    cmd.value=5;
    if (!func_150A0264(4,&cmd)) return 6;
    D_80088510[5]=2;
    D_800BE9E4=2;
    func_150A019C();
    if (D_800D3010[4].value) return 7;
    func_150A02D0(4,0,NULL);
    func_150A019C();
    return D_800D3010[4].value==1 ? 0 : 8;
}
''' + START.replace('void _start', '__attribute__((force_align_arg_pointer)) void _start')
    path, exe = tmp / 'timer.c', tmp / 'timer'
    early = source.replace('record->flags.timer.kind = request->value;',
                           'record->value = 0; record->flags.timer.kind = request->value;')
    for opt, text, expected in [('-O0', source, 0), ('-O2', source, 0), ('-O3', source, 0),
                                ('-O2', early, 3)]:
        path.write_text(text + '\n' + harness)
        subprocess.run(native_command(opt)+['-Wl,--defsym,D_800D3014=D_800D3010+4', path, '-o', exe],
                       cwd=ROOT, check=True)
        result = subprocess.run([exe]).returncode
        assert result == expected, (opt, result, expected)
    print('Three native profiles and the premature clear control passed')


def verify(tmp):
    source = (GAME / 'src/game/generated_CD5A0.c').read_text()
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    name = 'func_150A0264'
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == name for row in csv.DictReader(stream))
    obj, _ = compile_owner(ROOT, tmp, source, 'raw')
    text, symbols, refs = parse_object(obj)
    i, size = symbols[name]['value'], symbols[name]['size']
    assert size == 108
    relocs = {k-i: v for k, v in refs.items() if i <= k < i+size}
    code = struct.pack('>27I', *bound_blob(text[i:i+size], relocs))
    offset = elf_slot_offset(elf, ENTRY, size)
    assert code == rom[0xCD714:0xCD780] == elf[offset:offset+size]
    guest(rom, code)
    native(tmp, source)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
