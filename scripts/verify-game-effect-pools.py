"""Check the IDO effect constant pools before rebinding .rodata."""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.pad_generated_object import ELF_HEADER, SECTION_HEADER, read_c_string

# Big-endian float words from US offsets 0x244CD0, 0x245184, 0x2454D8, 0x245818, 0x245B08, 0x246EB4, 0x24F000 and 0x24FF48.
POOLS = {
    "game_BC510": ("D_8009DD20", "be4ccccd 3e4ccccd"),  # HUD sprite scales
    "generated_EEE70": ("D_800A0210", "408147ae 3ecccccd bf666666 3dcccccd 3f666666"),
    "generated_F9430": ("D_800A06C4", "415e6667"),
    "generated_100810": ("D_800A0A18", "43360b61 3f4e147c 3e645a1d 3f256042 bf4b4396"),
    "generated_10B7D0": ("D_800A0D58", "3e3851ec 44308000"),
    "generated_1104D0": ("D_800A1048", "4488a000 44c18000"),
    "generated_1E6260": ("D_800AA540", "418a872b 3db43958 40c90fdb 422d3333 41f1999a "
                                      "3e4ccccd 3f4ccccd 3f19999a 358637bd"),
    "game_131F30": ("D_800A23F4", "40eccccc 4122147b"),
    "game_2062D0": ("D_800AB488", "43eb8000 461de800 38d1b717 3a83126f"),
}


def check_pool(obj, symbol):
    base, words = POOLS[obj.name.split(".")[0]]
    data = obj.read_bytes()
    header = ELF_HEADER.unpack_from(data)
    if header[0][:6] != b"\x7fELF\x01\x02" or header[1:3] != (1, 8):
        raise ValueError("Expected big-endian MIPS ELF32 object")
    sections = [SECTION_HEADER.unpack_from(data, header[6] + i * header[11])
                for i in range(header[12])]
    names = sections[header[13]]
    strings = data[names[4]:names[4] + names[5]]
    pool, = [s for s in sections if read_c_string(strings, s[0]) == ".rodata"]
    expected = bytes.fromhex(words)
    expected += bytes(-len(expected) % 16)
    if (symbol != base or pool[1] != 1 or pool[2] & 3 != 2
            or data[pool[4]:pool[4] + pool[5]] != expected):
        raise ValueError(f"{obj} needs the retail effect pool at {base}")


if __name__ == "__main__":
    _, symbol, obj = sys.argv
    check_pool(Path(obj), symbol)
