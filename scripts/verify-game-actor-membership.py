"""Verify group membership, including linked actor identity and the group-zero gate."""
import struct
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_actor_list_query_150229e4_oracle as model

OBJ = 'build/src/game/generated_49D30.c.o'
NAME = 'func_150229E4'


def guest():
    check_compiler({OBJ: [(NAME, 292, 10)]})
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert all(symbols[k] == v for k, v in model.symbols().items())
    code, refs = payload(GAME / OBJ, NAME)
    offset = elf_slot_offset(elf, model.ENTRY, 292)
    assert struct.pack('>73I', *bound_blob(code, refs, symbols)) == elf[offset:offset+292] == rom[0x4FE94:0x4FFB8]
    # The compiler and fitted payloads are identical, including all relocation sites.
    core = SimpleNamespace(ROOT=GAME.parent, ROM=0x4FE94, bound_blob=bound_blob)
    inputs = dict(normal=code, normal_refs=refs, raw=code, refs=refs)
    # Rebind once per symbol layout so the historical model does not read
    # the complete retail image for every individual test case.
    bind = model.programs
    cache = {}

    def programs(core, inputs, symbols):
        key = tuple(sorted(symbols.items()))
        if key not in cache:
            cache[key] = bind(core, inputs, symbols)
        return cache[key]

    with patch.object(model, 'programs', programs):
        result = model.guest(core, inputs)
        callers = model.caller_suite(core, inputs)
    print('Guest', result['cases'], 'access cuts', result['executed_fault_cuts'],
          'caller windows', callers['original_sites'], 'caller cases', callers['cases'], flush=True)


DRIVER = """
static struct127 actor;
static u16 flags[2][256];
static GroupActorRecord15022528 records[2][256];
static int run(void) {
    u32 failed = 0;
    for (u32 n = 0; n < sizeof(rows) / sizeof(rows[0]); n++) {
        const Case *c = &rows[n];
        actor.interaction_state = (s32)c->active;
        actor.unk5 = c->type;
        actor.unk65 = c->slot;
        actor.unique_id = c->slot ? c->id ^ 0x55 : c->id;
        for (int g = 0; g < 2; g++) {
            D_800C35C8[g] = flags[g];
            D_800C35F0[g] = (u8 *)records[g];
            D_800C363A[g] = c->count;
            for (int i = 0; i < 256; i++) {
                flags[g][i] = i % 3 == 0 ? 0 : i % 3 == 1 ? 0x8000 : 0xFFFF;
                records[g][i].kind = i % 3 == 1 ? 3 : 2;
                records[g][i].actorId = c->id ^ 0x80;
            }
            if (g == (c->type == 4) && c->hit >= 0 && c->hit < c->count) {
                flags[g][c->hit] = c->flag;
                records[g][c->hit].kind = c->kind;
                records[g][c->hit].actorId = c->id;
            }
        }
        if (!c->gate) D_800C35C8[0] = 0;
        D_800CBFDF[c->slot * sizeof(actor)] = c->id;
        for (u32 j = 0; j < sizeof(tests) / sizeof(tests[0]); j++) {
            if (tests[j](c->present ? &actor : NULL) != c->expected) {
                if (j == 0) return 1;
                failed |= 1u << (j - 1);
            }
        }
    }
    return failed == (1u << (sizeof(tests) / sizeof(tests[0]) - 1)) - 1 ? 0 : 2;
}
"""


def native(out):
    src = (GAME / 'src/game/generated_49D30.c').read_text()
    start = src.index('s32 func_150229E4(struct127 *actor) {')
    body = src[start:src.index('\n}', start)+2]
    edits = [
        ('if (actor->interaction_state == 0) return 0;', ''),
        ('D_800C35C8[0] == NULL', 'D_800C35C8[0] == NULL && actor->unk5 != 4'),
        ('actor->unk5 == 4', 'actor->unk5 == 3'),
        ('ownerSlot * sizeof(struct127)', '(ownerSlot - 1) * sizeof(struct127)'),
        ('D_800CBFDF[ownerSlot * sizeof(struct127)]', 'actor->unique_id'),
        ('(*enabled)[index] != 0', '(*enabled)[index] == 1'),
        ('(*enabled)[index] != 0', '(s16)(*enabled)[index] > 0'),
        ('[index].kind == 2', '[index].kind % 256 == 2'),
        ('[index].actorId', '[index / 2].actorId'),
        ('return 2;', 'return 1;'),
        ('index < D_800C363A[group]', 'index < (s8)D_800C363A[group]'),
    ]
    variants = [body] + [body.replace(a, b) for a, b in edits]
    assert len(set(variants)) == len(variants)
    code = '#include <ultra64.h>\n#include "structs.h"\n'
    code += src[src.index('typedef struct GroupActorRecord15022528'):src.index('} GroupActorRecord15022528;')+len('} GroupActorRecord15022528;')]
    code += """
_Static_assert(sizeof(struct127) == 812 && sizeof(GroupActorRecord15022528) == 8, "record layout");
u16 *D_800C35C8[2];
u8 *D_800C35F0[2], D_800C363A[2], D_800CBFDF[25 * 812];
typedef struct {u32 present, active, type, slot, id; s32 count, hit, flag, kind, gate, expected;} Case;
"""
    for j, variant in enumerate(variants):
        code += variant.replace(NAME, f'candidate{j}') + '\n'
    code += 'static s32 (*tests[])(struct127 *) = {' + ','.join(f'candidate{j}' for j in range(len(variants))) + '};\n'
    rows = []
    for c in model.cases():
        if c.alias or c.phase or c.slot >= 25:
            continue
        value, _ = model.reference(model.fixture(c), c)
        values = (int(bool(c.pointer)), c.active, c.actor_type, c.slot, c.identity, c.count,
                  c.hit, c.flag, c.record_kind, c.gate, value)
        rows.append('{' + ','.join(map(str, values)) + '}')
    code += 'static const Case rows[] = {\n' + ',\n'.join(rows) + '};\n'
    path, exe = out / 'query.c', out / 'query'
    path.write_text(code + DRIVER + model.START)
    for opt in ('-O0', '-O2', '-O3'):
        subprocess.run([*model.native_command(opt), '-mstackrealign', '-fno-strict-aliasing',
                        path, '-o', exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print('Native cases per profile', len(rows), 'controls', len(edits))


if __name__ == '__main__':
    guest()
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp:
        native(Path(tmp))
