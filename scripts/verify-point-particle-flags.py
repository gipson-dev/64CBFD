"""Verify both point emitters' random draws, remaining guards and linked bytes."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_1EF500.c')


def native_flags(tmp, body):
    start = body.index('#if defined(__sgi)')
    end = body.index('#endif', start) + len('#endif')
    program = """
typedef unsigned int u32;
static unsigned calls, bits;
static unsigned func_150ADA20(void) { return (bits >> calls++) & 1; }
int main(void) {
    struct { u32 flags58; } particle;
    for (bits = 0; bits < 4; bits++) {
        calls = 0;
""" + body[start:end] + """
        if (calls != 2 || particle.flags58 != (0xC201u | (bits << 6))) return 1;
    }
    return 0;
}
"""
    exe = tmp / 'check-flags'
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run(['cc', opt, '-x', 'c', '-', '-o', exe],
                       input=program, text=True, check=True)
        subprocess.run([exe], check=True)


def verify(tmp):
    source = (GAME / OWNER).read_text()
    obj, _ = compile_owner(ROOT, tmp, source, 'current')
    fitted = GAME / 'build' / OWNER.with_suffix('.c.o')
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        rows = list(csv.DictReader(stream))
    for address, size, spill in [(0x151C329C, 1084, 0x2F8), (0x151C36D8, 1076, 0x2F0)]:
        name = f'func_{address:08X}'
        start = source.index('void ' + name + '(')
        native_flags(tmp, source[start:source.index('\n}', start)])
        raw, refs = payload(obj, name)
        code, bindings = payload(fitted, name)
        assert len(raw) == len(code) == size and refs == bindings and len(refs) == 17
        guards = [row for row in rows if row['function'] == name]
        assert len(guards) == 42
        changed = {i for i in range(0, size, 4) if raw[i:i+4] != code[i:i+4]}
        assert changed == {int(row['offset'], 16) for row in guards}
        for row in guards:
            i = int(row['offset'], 16)
            assert i >= spill + 32
            assert raw[i:i+4] == bytes.fromhex(row['expected'][2:])
            assert code[i:i+4] == bytes.fromhex(row['replacement'][2:])
        assert raw[spill:spill+4] == bytes.fromhex('AFA30040')
        assert raw[spill+12:spill+16] == bytes.fromhex('8FA30040')
        linked = elf_slot_offset(elf, address, size)
        offset = address - 0x15000000 + 0x2D4B0
        bound = struct.pack(f'>{size // 4}I', *bound_blob(code, refs, symbols))
        assert bound == elf[linked:linked+size] == rom[offset:offset+size]
        print(name, size, 'bytes verified, 42 guards, direct flag spill and reload')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder))
