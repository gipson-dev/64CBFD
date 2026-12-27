"""Verify the directional burst against IDO, the linked image and the retail ROM."""
import csv
import itertools
import subprocess
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests.test_game_directional_burst_match import DirectionalBurstMatchTests, edge, guest, source, controls

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_19A8B0.c')
NAME = 'func_15170500'


def verify(tmp, owner, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = owner.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 736 and len(refs) == 8
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>184I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, 0x15170500, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 736] == rom[0x19D9B0:0x19DC90]
    print('All 184 words and 8 relocation sites match without guards.')
    start = text.index('void func_15170500(')
    body = text[start:text.index('\n}', start) + 2]
    case = BurstChecks()
    case.root, case.out, case.rom = ROOT, tmp, rom
    case.truth = list(struct.unpack_from('>184I', rom, 0x19D9B0))
    case.words = list(struct.unpack('>184I', raw))
    (tmp / 'before-elf').write_bytes(elf)
    (tmp / 'before-preset_owner').write_text(text)
    case.test_03_all_184_words_private_states_and_independent_packets()
    case.check_faults()
    case.check_callers()
    case.test_08_actual_current_rng_trig_factories_and_allocator()
    with patch.object(source, 'SELECTED', body):
        case.check_native()
    for receipt in sorted(tmp.glob('*.json')):
        print(receipt.name, receipt.read_text().strip())


# Adapt the historical burst tests to direct IDO output and the current word Y ABI.
class BurstChecks(DirectionalBurstMatchTests):
    def check_faults(self):
        pairs = 0
        for compact, phase, mode in itertools.product((0, 0x12340100), (0, 8), range(4)):
            memory, args = guest.fixture(compact, pattern=2)
            whole = guest.BurstOracle(self.truth, memory, args, 0xFFFFFFFF, phase, mode).run()
            for cut in range(whole.accesses):
                models = [guest.BurstOracle(words, memory, args, 0xFFFFFFFF, phase, mode, fault=cut) for words in (self.words, self.truth)]
                for model in models:
                    with self.assertRaises(guest.AccessFault):
                        model.run()
                self.assertEqual(guest.state(models[0]), guest.state(models[1]))
                pairs += 1
        class Writer(guest.BurstOracle):
            def hook(model, target):
                super().hook(target)
                if target == source.previous.COSINE and model.trig_count == 1:
                    model.put(model.r[29] + 0xD4, 0xABCD00FE, 4)
        for compact in (0, 1):
            memory, args = guest.fixture(compact)
            models = [Writer(words, memory, args, 0xFFFFFFFF).run() for words in (self.words, self.truth)]
            self.assertEqual(guest.state(models[0]), guest.state(models[1]))
            self.assertEqual(models[0].calls[2], (source.previous.SINE, 0xABCD00FE))
        self.receipt('faults', fired_prefix_pairs=pairs, exact_literal_fault_state=True,
            yaw_home_guest_poison_pairs=2, raw_home_equal=True,
            no_portable_C_home_poison_claim=True)

    def check_callers(self):
        jal = struct.pack('>I', 0x0C000000 | (source.ENTRY >> 2 & 0x3FFFFFF))
        self.assertEqual([i for i in range(0, len(self.rom) - 3, 4) if self.rom[i:i + 4] == jal], [0x1A9A48, 0x1A9AE4, 0x1AA1B4])
        cases = 0
        for rom, entry, count, compact in ((0x1A9A1C, 0x1517C56C, 13, 0), (0x1A9AB8, 0x1517C608, 13, 0),
                (0x1AA18C, 0x1517CCDC, 12, 1)):
            words = list(struct.unpack_from('>%dI' % count, self.rom, rom))
            for phase, y in itertools.product((0, 8), (-32768, -1, 32767)):
                memory, args = guest.fixture()
                points = 0x24000
                for i, value in enumerate((-123, y, 321)):
                    guest.put(memory, points + i * 2, value, 2)
                guest.put(memory, 0x25000, points)
                model = guest.BurstOracle(words, memory, args, phase=phase, entry=entry)
                model.r[23], model.r[19], model.r[2], model.r[25] = 0x25000, 0, points, 0
                with self.assertRaises(edge.CallBoundary):
                    model.run()
                self.assertEqual(model.entry_args, (-123 & 0xFFFFFFFF, (y + 68) & 0xFFFFFFFF, 321, 0, compact, 255, 0))
                cases += 1
        self.assertEqual(cases, 18)
        self.receipt('callers', windows=3, cases=cases)

    def check_native(self):
        before = (self.out / 'before-preset_owner').read_text()
        factories = []
        for name, count in (('func_1516D4E8', 31), ('func_1516D99C', 49)):
            prototype = source.build.body(before, name).split('{', 1)[0]
            factories.append(prototype + '{u32 p[%d]={' % count + ','.join('arg%d' % i for i in range(count))
                + '};u32 i;gotCount=%d;for(i=0;i<%d;i++)got[i]=p[i];}\n' % (count, count))
        harness = r'''typedef unsigned char u8;typedef short s16;typedef unsigned short u16;
typedef int s32;typedef unsigned int u32;typedef float f32;
u16 D_800CC34A;static u32 rngWord,got[49],gotCount,order[5],orderCount;
static s32 func_151EF610(void){order[orderCount++]=0;D_800CC34A=0x4321;return(s32)rngWord;}
static f32 func_150489B0(u8 a){order[orderCount++]=1;return(f32)((s32)a-128)/128.0f;}
static f32 func_15048A40(u8 a){order[orderCount++]=2;return(f32)((s32)a-128)/64.0f;}
static __attribute__((noinline,noclone)) f32 rounded(f32 x){volatile f32 y=x;return y;}
FACTORIES
BODY
static void(*volatile invoke)(s16,s32,s16,s32,s32,u8,s32)=func_15170500;
static int check(u32 value,u32 compact,u32 variant){
 s16 x=(s16)value,z=(s16)(value^0xAAAA);s32 y=(s32)(s16)value+68;
 u32 angle=0xABCD0000u|value,context=value*1103515245u+12345u,wanted[49],i,n=compact?31:49;
 u8 flags=(u8)value,yaw,polar;f32 c,s,p,vx,vz;s32 random,fx,fz;
 D_800CC34A=(u16)(value^0xAACD);yaw=(u8)(compact?angle:D_800CC34A);
 rngWord=variant?value*1664525u+1013904223u:(u32)((s32)value-32768);random=(s32)rngWord;
 polar=(u8)(random%50);c=rounded((f32)((s32)yaw-128)/128.0f);
 s=rounded((f32)((s32)yaw-128)/64.0f);p=rounded((f32)((s32)polar-128)/128.0f);
 vx=rounded(c*p);vz=rounded(-s*p);vx=rounded(vx+vx);vz=rounded(vz+vz);
 fx=(s32)rounded(vx*256.0f);fz=(s32)rounded(vz*256.0f);
 for(i=0;i<49;i++)wanted[i]=0;wanted[0]=(u32)(s32)x;wanted[1]=(u32)(s32)(s16)y;wanted[2]=(u32)(s32)z;
 wanted[3]=42;wanted[5]=wanted[6]=wanted[7]=255;wanted[12]=6;
 wanted[13]=(u8)(fx>>8);wanted[14]=(u8)fx;wanted[15]=(u8)(fz>>8);wanted[16]=(u8)fz;
 if(compact){wanted[22]=1;wanted[23]=512;wanted[24]=358;wanted[25]=255;wanted[26]=(u32)(s32)(s16)-50;
 wanted[29]=flags;wanted[30]=context;}else{wanted[27]=512;wanted[28]=358;wanted[31]=20;
 wanted[34]=wanted[35]=255;wanted[36]=(u32)(s32)(s16)-50;wanted[37]=200;wanted[38]=9;wanted[39]=1;
 wanted[41]=1;wanted[42]=50;wanted[43]=20;wanted[47]=flags;wanted[48]=context;}
 orderCount=gotCount=0;invoke(x,y,z,(s32)angle,compact?(s32)0x12340100u:0,flags,(s32)context);
 if(orderCount!=4||order[0]!=0||order[1]!=1||order[2]!=2||order[3]!=1)return 10;
 if(gotCount!=n)return 11;for(i=0;i<n;i++)if(got[i]!=wanted[i])return 12;
 if(D_800CC34A!=0x4321)return 13;return 0;}
static int run(void){u32 v,c,r;int result;if(sizeof(void*)!=4||sizeof(s16)!=2||sizeof(s32)!=4)return 14;
 for(v=0;v<65536;v++)for(c=0;c<2;c++)for(r=0;r<2;r++){result=check(v,c,r);if(result)return result;}return 0;}
void _start(void){int r=run();__asm__ volatile("int $0x80"::"a"(1),"b"(r));__builtin_unreachable();}
'''
        negatives = {name: body for name, body in controls().items() if name != 'word-default-load'}
        negatives['wrong-negation'] = source.SELECTED.replace('vz = -func_', 'vz = func_')
        assert all(v != source.SELECTED for v in negatives.values())
        exits = {}
        for name, body, profile, valid in [('O2', source.SELECTED, '-O2', True), ('O0', source.SELECTED, '-O0', True)] + [
                ('negative-' + name, body, '-O2', False) for name, body in negatives.items()]:
            path = self.out / ('native-' + name + '.c')
            path.write_text(harness.replace('FACTORIES', ''.join(factories)).replace('BODY', body))
            command = ['cc', '-m32', profile, '-std=c11', '-fno-strict-aliasing', '-msse2', '-mfpmath=sse',
                '-mstackrealign', '-ffp-contract=off', '-ffreestanding', '-nostdlib', '-static', '-fno-pie', '-no-pie',
                '-fno-stack-protector', '-Wall', '-Wextra', '-Werror', '-Wno-misleading-indentation']
            if valid:
                command += ['-fsanitize=undefined', '-fsanitize-undefined-trap-on-error']
            result = subprocess.run([*command, str(path), '-o', str(path.with_suffix(''))], capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            result = subprocess.run([str(path.with_suffix(''))], timeout=40)
            self.assertIn(result.returncode, (0,) if valid else (10, 11, 12, 13), name)
            exits[name] = result.returncode
        self.receipt('native', cases_per_O2_O0=262144, all_65536_coordinate_bit_patterns_each=True,
            seven_argument_typed_function_pointer=True, both_formally_projected_factory_packets=True,
            all_flag_bytes_high_mode_angle_context_and_signed_randoms=True, UBSan_selected=True,
            effective_native_negatives=len(negatives), exits=exits, no_guest_stack_fault_FCSR_claim=True)

if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
