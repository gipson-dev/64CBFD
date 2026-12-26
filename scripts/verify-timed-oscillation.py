"""Check the IDO scale pool during Make, or replay the callback standalone."""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import ELF_HEADER, SECTION_HEADER, parse_object, read_c_string

GAME = ROOT / "conker"
SCALE = bytes.fromhex("3cbfb15b")


def check_pool(obj):
    data = obj.read_bytes()
    header = ELF_HEADER.unpack_from(data)
    if header[0][:6] != b"\x7fELF\x01\x02" or header[1:3] != (1, 8):
        raise ValueError("Expected big-endian MIPS ELF32 object")
    sections = [SECTION_HEADER.unpack_from(data, header[6] + i * header[11])
                for i in range(header[12])]
    names = sections[header[13]]
    strings = data[names[4]:names[4] + names[5]]
    pool, = [s for s in sections if read_c_string(strings, s[0]) == ".rodata"]
    if (pool[1] != 1 or pool[2] & 3 != 2
            or data[pool[4]:pool[4] + pool[5]] != SCALE + bytes(12)):
        raise ValueError("Expected the retail 0.0234f scale and padding")
    text, symbols, refs = parse_object(obj)
    fn = symbols["func_151B9214"]
    expected = {0xBC: [("R_MIPS_HI16", ".rodata")], 0xC4: [("R_MIPS_LO16", ".rodata")]}
    actual = {i: v for i, v in refs.items() if any(n == ".rodata" for _, n in v)}
    if (fn["value"] or fn["size"] != 252 or actual != expected
            or any(text[i+2:i+4] != bytes(2) for i in expected)):
        raise ValueError("Unexpected timed oscillation extent or scale relocations")


def replay():
    from tools.tests import test_game_timed_oscillation_transition_guard_match as oracle

    rom = (GAME / "conker.us.bin").read_bytes()
    if rom[0x24F024:0x24F028] != SCALE:
        raise ValueError("Unexpected US scale")
    case = oracle.GameTimedOscillationTransitionGuardMatchTests()
    case.words = struct.unpack_from(">63I", rom, 0x1E66C4)
    case.test_02_guest_live_callbacks_both_routes_and_word_coverage()

    source = (GAME / "src/game/timed_oscillation.c").read_text()
    body = source[source.index("s32 func_151B9214"):]
    header = (GAME / "include/game/timed_oscillation.h").read_text()
    types = header[header.index("typedef struct"):header.index("#endif")]
    with tempfile.TemporaryDirectory() as directory:
        src = Path(directory) / "exercise.c"
        exe = src.with_suffix(".out")
        for old, new, status in [("", "", 0), ("0.0234f", "0.125f", 11),
                                 ("transitionTime -=", "transitionTime +=", 11),
                                 ("return 1;", "return 0;", 10)]:
            harness = oracle.native_harness(body.replace(old, new))
            harness = harness.replace(oracle.candidate.TYPES, types)
            # Guest tests vary the backing RAM. Native C uses the original ROM literal.
            scale, = [line for line in harness.splitlines() if line.startswith("    scale =")]
            src.write_text(harness.replace(scale, "    scale = number(0x3cbfb15bu);"))
            for profile in (("-O2",) if status else ("-O0", "-O2", "-O3")):
                subprocess.run(oracle.native_command(profile) + [
                    "-mstackrealign", "-fno-strict-aliasing", "-ffp-contract=off",
                    str(src), "-o", str(exe)], check=True, cwd=ROOT)
                if subprocess.run([exe]).returncode != status:
                    raise ValueError(f"Unexpected native result for {profile} {old}")
    print("2048 guest cases, 768 native cases and three negative controls passed")


if __name__ == "__main__":
    if len(sys.argv) == 1:
        replay()
    else:
        _, owner, flag, binding = sys.argv
        symbol, path = binding.split("=", 1)
        if flag != "--literal-object" or symbol != "D_800AA564" or path != owner.removesuffix(".compact") + ".timed_oscillation.compact":
            raise ValueError("Incorrect timed oscillation pool binding")
        check_pool(Path(path))
