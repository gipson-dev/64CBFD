"""Check Game math literal bindings during Make and replay boundary cases standalone."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import ELF_HEADER, SECTION_HEADER, parse_object, read_c_string

GAME = ROOT / "conker"
# Unit, retail symbol, literal, entry point, extent.
UNITS = [
    ("wrap_radians", "D_800A56A4", 6.2831855, 0x15144B68, 96),
    ("world_bounds", "D_800A56C4", 19500., 0x1514672C, 120),
    ("matrix_fixed", "D_800A6520", 32767., 0x1515F040, 108),
    ("matrix_integer", "D_800A6524", 32767., 0x1515F0AC, 96),
]


PACKETS = [
    ("primary", "D_800A8CD4", 0.1, 0x1519EB8C, 408),
    ("update_source_actor", "D_800A8CD8", 0.1, 0x1519ED24, 96),
    ("fixed_debug_packet", "D_800A8D20", 2.019, 0x151A0E40, 232),
    ("alternate_debug_packet", "D_800A8D24", 2.019, 0x151A0F28, 232),
]


EMITTER_FACTORS = (0.3143, 0.58100003, -9.3225, 18.645, 0.094000004, 0.051000003,
                   0.080000006, 0.1, 0.324, -0.563, 0.944854)


PART_FACTORS = (0.64900005, -0.708, 0.208, 6.12, -15.3730011, 30.7460022)
PART_RELOCS = [(620, 624), (736, 740), (744, 804), (820, 824), (828, 832), (840, 868)]


def read_pool(obj):
    data = obj.read_bytes()
    header = ELF_HEADER.unpack_from(data)
    if header[0][:6] != b"\x7fELF\x01\x02" or header[1:3] != (1, 8):
        raise ValueError("Expected big-endian MIPS ELF32 object")
    sections = [SECTION_HEADER.unpack_from(data, header[6] + i * header[11])
                for i in range(header[12])]
    names = sections[header[13]]
    strings = data[names[4]:names[4] + names[5]]
    pool, = [s for s in sections if read_c_string(strings, s[0]) == ".rodata"]
    if pool[1] != 1 or pool[2] & 3 != 2:
        raise ValueError(f"Invalid read-only pool in {obj}")
    return data[pool[4]:pool[4] + pool[5]]


def pool_relocations(text, refs):
    return {i: (kind, struct.unpack_from(">H", text, i + 2)[0])
            for i, rows in refs.items() for kind, target in rows if target == ".rodata"}


def check_debris_pool(obj):
    # Eleven floats from D_800A6F94 through D_800A6FBC, followed by alignment.
    if read_pool(obj) != bytes.fromhex(
            "3da3d70a 3e99999a bf333333 be4ccccd 3dcccccd 3e6b851f "
            "3db851ec be4ccccd 36cccccd 3f4ccccd 40d55556 00000000"):
        raise ValueError("Unexpected debris constants")
    text, symbols, refs = parse_object(obj)
    expected = {}
    for name, pairs in [
        ("func_15170B90", [(192, 196, 0)]),
        ("func_15170F4C", [(120, 144, 4), (148, 172, 8), (176, 196, 12),
                           (236, 240, 16), (248, 252, 20), (256, 312, 24)]),
        ("func_15171200", [(108, 112, 28), (120, 124, 32),
                           (136, 152, 36), (760, 780, 40)]),
    ]:
        start = symbols[name]["value"]
        for hi, lo, addend in pairs:
            expected[start + hi] = ("R_MIPS_HI16", 0)
            expected[start + lo] = ("R_MIPS_LO16", addend)
    if pool_relocations(text, refs) != expected:
        raise ValueError("Unexpected debris pool references")


def check_particle_pool(obj):
    # The first float binds to D_800A7174. The flight routine's existing
    # guards bind the next three to D_800A718C, D_800A7190 and D_800A7194.
    if read_pool(obj) != bytes.fromhex("3c23d70a 3e4ccccd 3e199999 3baa10e0"):
        raise ValueError("Unexpected particle rate or flight constants")
    text, symbols, refs = parse_object(obj)
    particle = symbols["func_15174BF0"]
    flight = symbols["func_15175958"]
    expected = {}
    for fn, hi, lo, addend in [
        (particle, 212, 228, 0),
        (flight, 2244, 2248, 4),
        (flight, 2888, 2892, 8),
        (flight, 2900, 2916, 12),
    ]:
        expected[fn["value"] + hi] = ("R_MIPS_HI16", 0)
        expected[fn["value"] + lo] = ("R_MIPS_LO16", addend)
    if particle["size"] != 948 or pool_relocations(text, refs) != expected:
        raise ValueError("Unexpected particle rate or flight relocations")


def check_actor_scan(obj):
    # The scan shares .rodata with three switch tables. Their existing guards
    # replace the table references with retail labels before the final link.
    pool = read_pool(obj)
    if len(pool) != 0xC0 or pool[:4] != struct.pack(">f", 0.2):
        raise ValueError("Wrong radius factor or table extent in CDE80")
    text, symbols, refs = parse_object(obj)
    expected = {}
    for name, hi, lo, addend in [
        ("func_150A0D8C", 92, 96, 0),
        ("func_150A11C4", 1392, 1400, 4),
        ("func_150A11C4", 1480, 1488, 0x6C),
        ("func_150A25D4", 44, 52, 0x94),
    ]:
        start = symbols[name]["value"]
        expected[start + hi] = ("R_MIPS_HI16", 0)
        expected[start + lo] = ("R_MIPS_LO16", addend)
    actual = pool_relocations(text, refs)
    if symbols["func_150A0D8C"]["size"] != 692 or actual != expected:
        raise ValueError("Wrong actor scan or switch table bindings in CDE80")


def check_pool(obj, value, entry, size):
    values = value if isinstance(value, tuple) else (value,)
    expected_pool = struct.pack(f">{len(values)}f", *values).ljust((4 * len(values) + 15) & ~15, b"\0")
    if read_pool(obj) != expected_pool:
        raise ValueError(f"Wrong literal pool for {entry:08X}")
    text, symbols, refs = parse_object(obj)
    fn = symbols[f"func_{entry:08X}"]
    hi, lo = {
        0x150E8470: (432, 436),
        0x1519EB8C: (12, 32), 0x151A0E40: (4, 8), 0x151A0F28: (4, 8),
        0x150E5AE0: (844, 848), 0x150EBC80: (300, 304),
        0x1513A48C: (4, 8), 0x151DCDE0: (4, 8), 0x151254F4: (4, 8),
        0x15055E50: (288, 292), 0x1505F188: (48, 52), 0x150611E8: (848, 852), 0x15038468: (288, 292), 0x150B0094: (124, 128),
        0x150C4D20: (224, 228), 0x1501D044: (4, 12),
        0x1501B0A0: (4, 8), 0x15076D3C: (8, 12), 0x150FB188: (4, 12), 0x151B4EA4: (4, 16),
        0x150F4570: (328, 332), 0x151B6254: (4, 8), 0x151B9690: (64, 88), 0x15187D6C: (12, 28), 0x150F0A24: (4, 8), 0x150F695C: (124, 128), 0x1514EECC: (160, 168), 0x1519F4F0: (112, 128), 0x151AE984: (4, 16), 0x151AF388: (4, 16), 0x151B50F4: (4, 16),
    }.get(entry, (0, 4))
    pairs = {
        0x1500C2F0: [(68, 72), (144, 236), (632, 636), (708, 712),
                     (716, 720), (996, 1000), (1068, 1072)],
        0x1518CD20: [(256, 260), (424, 428), (432, 436), (596, 664)],
        0x15139D74: PART_RELOCS,
        0x1513A6E0: PART_RELOCS,
        0x1513ABB8: [(hi + 12, lo + 12) for hi, lo in PART_RELOCS],
        0x1513B0F8: [(616, 620), (740, 744), (748, 804), (824, 828), (832, 836), (844, 872)],
        0x151408A4: [(884, 888)],
        0x151BF340: [(576, 584)], 0x151BE210: [(436, 440)],
        0x15064B94: [(2972, 2992), (3108, 3120), (3192, 3224),
                     (3332, 3336), (3556, 3576), (3680, 3688)],
        0x15109120: [(428, 432), (444, 448)],
        0x150E8B1C: [(144, 188), (192, 196), (200, 208)],
        0x150E9178: [(148, 192), (196, 200), (204, 208), (212, 220)],
        0x150BA55C: [(148, 152), (156, 160), (276, 280), (284, 292),
                     (524, 528), (532, 536), (660, 664), (668, 672),
                     (680, 684), (692, 708), (712, 724)],
        0x15192358: [(84, 88), (208, 212), (216, 220), (244, 248),
                     (256, 260), (264, 268), (336, 340), (368, 372)],
        0x1514D64C: [(368, 372), (380, 384)],
        0x1511CB44: [(964, 968), (972, 976)],
        0x15136404: [(224, 228)],
        0x15136F50: [(316, 320), (324, 328), (568, 572), (576, 580), (988, 992), (1000, 1004)],
        0x151B4B78: [(8, 12)],
        0x15074A94: [(44, 48), (108, 116), (68, 120), (128, 156), (164, 168), (196, 212)],
        0x1503ECA0: [(112, 124), (152, 160)],
        0x1504A2B0: [(12, 48), (84, 108), (140, 144)],
        0x150C16C0: [(172, 232), (444, 448), (452, 456), (476, 480), (488, 496)],
    }.get(entry, [(hi, lo)])
    if len(pairs) != len(values):
        raise ValueError(f"Missing literal binding for {entry:08X}")
    expected = {}
    addends = {}
    for index, (hi, lo) in enumerate(pairs):
        expected[hi] = [("R_MIPS_HI16", ".rodata")]
        expected[lo] = [("R_MIPS_LO16", ".rodata")]
        addends[lo] = 4 * index
    start = fn["value"]
    if entry == 0x151B4B78:
        # The scheduling guards cover only the moved words. Check their entire
        # dependency span before allowing the padder to reorder those stores.
        from hashlib import sha256
        digest = sha256(text[start:start+size]).hexdigest()
        if digest != "8b3d37792437e6574b54514e323da43e83ad922b4d37fdd01a8857256aa6a7d9" or refs != expected:
            raise ValueError("Unexpected fixed-span point loop or relocations")
    actual = {i-start: v for i, v in refs.items() if any(n == ".rodata" for _, n in v)}
    if (fn["size"] != size or actual != expected
            or any(text[start+i+2:start+i+4] != struct.pack(">H", addends.get(i, 0)) for i in expected)):
        raise ValueError(f"Wrong extent or literal references for {entry:08X}")


def check_bindings(owner, args):
    if Path(owner).name == "generated_19E040.c.o.compact" and not args:
        return check_debris_pool(Path(owner))
    if Path(owner).name == "generated_1A20A0.c.o.compact" and not args:
        return check_particle_pool(Path(owner))
    if Path(owner).name == "generated_CDE80.c.o.compact" and not args:
        return check_actor_scan(Path(owner))
    targets = {"generated_142560.c.o.compact": [("wave_surface", "D_800A3200", (0.81, 12000.), 0x1511CB44, 2128)],
               "game_16EE20.c.o.compact": UNITS[:2],
               "generated_18A8F0.c.o.compact": UNITS[2:],
               "generated_1CBE20.c.o.compact": PACKETS[:2],
               "generated_1CC440.c.o.compact": [("side_effect_ring", "D_800A8CF0", 20000., 0x1519F4F0, 768), *PACKETS[2:]],
               "generated_90840.c.o.compact": [("interaction_movement", "D_80099868",
                                                (0.3, 0.3, 0.3, 0.2, 0.3, 0.65), 0x15064B94, 3784)],
               "generated_135D00.c.o.compact": [("primary", "D_800A24A0", (0.213000014, 0.35800001), 0x15109120, 740)],
               "generated_112F90.c.o.compact": [("primary", "D_800A1170", 0.017453292, 0x150E5AE0, 1252)],
               "generated_1188E0.c.o.compact": [("resource_effect_pair", "D_800A14FC", 1.640999913, 0x150EBC80, 568)],
               "game_981E0.c.o.compact": [("actor_distance_scale", "D_8009A0E8",
                                          (0.2, 0.3, 1500., 0.3, 1300., 0.02), 0x15074A94, 232)],
               "game_83300.c.o.compact": [("actor_boundary", "D_8009943C", 0.1, 0x15055E50, 768),
                                         ("actor_defaults", "D_8009962C", -10000., 0x1505F188, 272),
                                          ("path_steering", "D_8009968C", 0.0025, 0x150611E8, 1012)],
               "generated_1E0560.c.o.compact": [("fixed_span_points", "D_800AA3C8", 2000. / 9., 0x151B4B78, 164)],
               "generated_64120.c.o.compact": [("mode_angle_pair", "D_80098648", 57.295776, 0x15038468, 440)],
               "generated_DC6B0.c.o.compact": [("directed_model", "D_8009F7D8", 0.7, 0x150B0094, 556)],
               "generated_F21D0.c.o.compact": [("primary", "D_800A03F4", 0.1, 0x150C4D20, 380)],
               "generated_49D30.c.o.compact": [("sequence_reset", "D_800969C0", 999., 0x1501D044, 400)],
               "game_476D0.c.o.compact": [("primary", "D_800968F4", 0.008726646, 0x1501B0A0, 396)],
               "game_A28B0.c.o.compact": [("packed_scale", "D_8009A144", 0.01, 0x15076D3C, 184)],
               "game_161520.c.o.compact": [("actor_point_burst", "D_800A4950", 0.07, 0x1513A48C, 264),
                    ("default_part_burst", "D_800A4920", PART_FACTORS, 0x15139D74, 1240),
                    ("four_part_burst", "D_800A4970", PART_FACTORS, 0x1513A6E0, 1240),
                    ("paired_part_burst", "D_800A4988", PART_FACTORS, 0x1513ABB8, 1280),
                    ("two_part_burst", "D_800A49A0", PART_FACTORS, 0x1513B0F8, 1244),
                    ("ground_splashes", "D_800A4618", 5000., 0x15136404, 660),
                    ("impact_burst", "D_800A4634", (0.0929, 0.0643, 1.033617973, 0.959544003,
                     1.30000007, 1.9), 0x15136F50, 1728)],
               "generated_20A290.c.o.compact": [("primary", "D_800AB558", 0.2, 0x151DCDE0, 264)],
               "game_14FF90.c.o.compact": [("camera_target", "D_800A352C", 0.017453292, 0x151254F4, 160)],
               "generated_126F60.c.o.compact": [("resource_matrix", "D_800A1DC0", 0.3, 0x150FB188, 96)],
               "generated_121A20.c.o.compact": [("linked_emission", "D_800A1A70", 6.2831855, 0x150F4570, 864)],
               "generated_77760.c.o.compact": [("primary", "D_800990A0", (0.69314718, 3.402823466e38, 0.69314718), 0x1504A2B0, 324)],
               "generated_EEB10.c.o.compact": [("primary", "D_800A01F0", (17.4, 20.2, 24.7, 0.2, 0.4), 0x150C16C0, 696)],
               "generated_6B320.c.o.compact": [("ground_collision", "D_80098928", (0.4, 0.8), 0x1503ECA0, 536)],
               "generated_1B1600.c.o.compact": [("alternate_rotation", "D_8008D578", 0.01745329238, 0x15187D6C, 332)],
               "generated_1D92F0.c.o.compact": [("primary", "D_800A9D8C", 0.1030000076, 0x151AE984, 304),
                                                ("reverse_effect_a", "D_800A9DD4", 0.13000001, 0x151AF388, 328)],
               "generated_1E34C0.c.o.compact": [("primary", "D_800AA454", 6.2831855, 0x151B6254, 192)],
               "game_16DC80.c.o.compact": [("primary", "D_800A51F8", 0.0001, 0x151408A4, 2304)],
               "generated_1E73B0.c.o.compact": [("primary", "D_800AA914", 0.30100003, 0x151BF340, 1244),
                                               ("bound_quad", "D_800AA8A4", 0.650000036, 0x151BE210, 680)],
               "generated_1BA1D0.c.o.compact": [("semicircle_spray", "D_800A7450", (3.1415927, 1.040569, 0.853381, 0.001), 0x1518CD20, 1184)],
               "game_39750.c.o.compact": [
                   ("region_models", "D_80096120", (2e-6, 1/65535, 3.1415927, 0.013,
                                                    0.00500000035, 1.6, 1.6), 0x1500C2F0, 1504)],
               "generated_113D60.c.o.compact": [("point_particle", "D_800A1374", 0.001, 0x150E8470, 948),
                                               ("weighted_event", "D_800A13B8", (99999.9, 0.31401, 0.19324, 1960000.0), 0x150E9178, 612),
                                               ("weighted_emitter", "D_800A1384", (1.04651, 0.31712, 3240000.0), 0x150E8B1C, 576)],
               "generated_E7970.c.o.compact": [("primary", "D_8009FE30", EMITTER_FACTORS, 0x150BA55C, 916)],
               "generated_1E6B40.c.o.compact": [("primary", "D_800AA580", 0.01745329238, 0x151B9690, 724)],
               "generated_1BF090.c.o.compact": [("ground_contact_effect", "D_800A80FC",
                                                 (0.08308, 0.001, 6.2831855, -1207., 3557., 5336.,
                                                  0.206000015, 0.02495), 0x15192358, 548)],
               "generated_179F30.c.o.compact": [("paired_owner_effects", "D_800A5DF8", (0.8, 0.6), 0x1514D64C, 800),
                                                ("extended_owner_packet", "D_800A5E48", 0.15, 0x1514EECC, 580)],
               "generated_1228D0.c.o.compact": [("surface_effect", "D_800A1B74", 0.6, 0x150F695C, 412)],
               "generated_11C2B0.c.o.compact": [("attachment_burst", "D_800A1854", 14.88, 0x150F0A24, 456)],
               "generated_1E2180.c.o.compact": [("reversed_direction", "D_800AA3D4", 0.20500001, 0x151B4EA4, 316),
                                                ("reverse_effect_b", "D_800AA3E8", 0.13000001, 0x151B50F4, 328)]}
    bindings = {}
    for flag, pair in zip(args[::2], args[1::2], strict=True):
        symbol, path = pair.split("=", 1)
        if flag != "--literal-object" or symbol in bindings:
            raise ValueError("Invalid literal binding")
        bindings[symbol] = path
    if Path(owner).name == "generated_AEB40.c.o.compact":
        from verify_angle_table import check_table
        setup = owner.removesuffix(".compact") + ".object_setup_mode.compact"
        if bindings != {"jtbl_8009CD54": setup}:
            raise ValueError("Wrong object setup table binding")
        check_table(Path(setup), 0x15083384, 484, 0x20, 0x28, 0x241814, 30)
        return
    if Path(owner).name == "generated_142560.c.o.compact":
        from verify_angle_table import TABLE, SLIDE_TABLE, check, check_sliding
        angle = owner.removesuffix(".compact") + ".angle_motion.compact"
        if bindings.get(TABLE) != angle:
            raise ValueError("Wrong angle motion table binding")
        check(Path(angle))
        sliding = owner.removesuffix(".compact") + ".sliding_object.compact"
        if bindings.get(SLIDE_TABLE) != sliding:
            raise ValueError("Wrong sliding object table binding")
        check_sliding(Path(sliding))
    for unit, symbol, value, entry, size in targets[Path(owner).name]:
        if unit == "primary":
            check_pool(Path(owner), value, entry, size)
            continue
        path = owner.removesuffix(".compact") + f".{unit}.compact"
        if bindings[symbol] != path:
            raise ValueError(f"Wrong object for {symbol}")
        check_pool(Path(path), value, entry, size)


def replay():
    from itertools import product
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
    from unicorn import mips_const as m
    from tools.tests.test_game_projected_packet_draw import native_command

    rom = (GAME / "conker.us.bin").read_bytes()
    for _, symbol, value, _, _ in UNITS:
        offset = int(symbol[2:], 16) - 0x80082B20 + 0x2275E0
        if rom[offset:offset+4] != struct.pack(">f", value):
            raise ValueError(f"Unexpected US literal at {symbol}")
    u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    u.mem_map(0, 0x100000)
    u.mem_map(0x15140000, 0x20000)
    u.mem_write(0x15140000, rom[0x16D4B0:0x18D4B0])
    u.mem_write(0x82B20, rom[0x2275E0:0x2575E0])
    u.reg_write(m.UC_MIPS_REG_RA, 0x15140000)
    u.reg_write(m.UC_MIPS_REG_CP0_STATUS, u.reg_read(m.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    cases = []

    def run(entry):
        u.emu_start(entry, 0x15140000, count=2000)
        if u.reg_read(m.UC_MIPS_REG_PC) != 0x15140000:
            raise ValueError("Guest did not return")

    def bits(x):
        return struct.unpack(">I", struct.pack(">f", x))[0]

    # Compare native outputs bit for bit with the corresponding retail call.
    period = struct.unpack(">f", struct.pack(">f", UNITS[0][2]))[0]
    for x in [i / 8 for i in range(-256, 257)] + [-0., -period, period, period * 2]:
        u.reg_write(m.UC_MIPS_REG_F12, bits(x))
        run(UNITS[0][3])
        cases.append((0, bits(x), 0, 0, u.reg_read(m.UC_MIPS_REG_F0) & 0xffffffff))
    limits = [-19501., -19500., -9501., -9500., 0., 19500., 19501.]
    for x, y, z in product(limits, repeat=3):
        u.mem_write(0x1000, struct.pack(">fff", x, y, z))
        u.reg_write(m.UC_MIPS_REG_A0, 0x1000)
        run(UNITS[1][3])
        cases.append((1, bits(x), bits(y), bits(z), u.reg_read(m.UC_MIPS_REG_V0)))
    for kind, index in [(2, 0), (2, 1), (2, 2), (3, 3)]:
        for x in [-65536., -32769., -32768., -32767.5, -1.75, -0., 0., 0.5,
                  1.75, 32766.5, 32767., 32768., 65536.]:
            u.mem_write(0xDCD10, bytes(16))
            u.reg_write(m.UC_MIPS_REG_F12, bits(x))
            u.reg_write(m.UC_MIPS_REG_A1, index)
            run(UNITS[kind][3])
            result = struct.unpack(">4I", u.mem_read(0xDCD10, 16))
            if any(v for i, v in enumerate(result) if i != index):
                raise ValueError("Guest modified another slot")
            cases.append((kind, bits(x), index, 0, result[index]))

    harness = """
#include <ultra64.h>
#include "structs.h"
f32 func_15144B68(f32);
s32 func_1514672C(struct17 *);
void func_1515F040(f32, s32);
void func_1515F0AC(f32, s32);
s32 D_800DCD10[4];
f32 D_800A56C8 = -9500.0f;
f32 fabsf(f32 x) { return __builtin_fabsf(x); }
typedef union { u32 bits; f32 value; } Word;
static const u32 cases[][5] = {
""" + "".join("{%u,%uu,%uu,%uu,%uu},\n" % row for row in cases) + """
};
static int exercise(void) {
    u32 i, j;
    for (i = 0; i < sizeof(cases)/sizeof(*cases); ++i) {
        const u32 *p = cases[i];
        Word x = {p[1]}, y = {p[2]}, z = {p[3]}, result;
        struct17 point;
        if (p[0] == 0) {
            result.value = func_15144B68(x.value);
        } else if (p[0] == 1) {
            point.unk0 = x.value; point.unk4 = y.value; point.unk8 = z.value;
            result.bits = func_1514672C(&point);
        } else {
            for (j = 0; j < 4; ++j) D_800DCD10[j] = 0;
            if (p[0] == 2) func_1515F040(x.value, p[2]);
            else func_1515F0AC(x.value, p[2]);
            result.bits = D_800DCD10[p[2]];
            for (j = 0; j < 4; ++j) if (j != p[2] && D_800DCD10[j]) return 5;
        }
        if (result.bits != p[4]) return p[0] + 1;
    }
    return 0;
}
__attribute__((force_align_arg_pointer)) void _start(void) {
    __asm__ volatile("int $0x80" : : "a"(1), "b"(exercise()) : "memory");
}
"""
    sources = [GAME / "src/game" / ("translation_units" if i < 2 else "") / (row[0] + ".c")
               for i, row in enumerate(UNITS)]
    with tempfile.TemporaryDirectory() as folder:
        src = Path(folder) / "test.c"
        src.write_text(harness)
        exe = src.with_suffix(".out")
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + [*sources, src, "-o", exe], cwd=ROOT, check=True)
            subprocess.run([exe], check=True)
    print(f"{len(cases)} retail cases matched under all three native profiles")


if __name__ == "__main__":
    if len(sys.argv) == 1:
        replay()
    else:
        check_bindings(sys.argv[1], sys.argv[2:])
