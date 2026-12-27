"""Check the live startup motion callback against the US image and Note 2873 cases."""
from contextlib import redirect_stdout
import io
import json
import os
import struct
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_startup_motion_1500e8c0_reference as ref


def main():
    obj = "build/src/game_3BA70.c.o"
    check_compiler({obj: [("func_1500E8C0", 480, 24)]})
    with tempfile.TemporaryDirectory(dir=GAME / "build") as tmp, patch.dict(
        os.environ, CBFD_CONSUMER_ROOT=str(GAME.parent), CBFD_STARTUP_MOTION_OUT=tmp
    ):
        from tools.experiments import game_startup_motion_1500e8c0_match as packet
        from tools.tests import game_startup_motion_1500e8c0_guest as guest

        # The raw object has already been compared byte for byte, including bindings.
        words = tuple(guest.words(GAME / obj))
        elf = (GAME / "build/conker.us.elf").read_bytes()
        start = elf_slot_offset(elf, ref.ENTRY, 480)
        with (GAME / "conker.us.bin").open("rb") as rom:
            rom.seek(0x3BD70)
            assert struct.pack(">120I", *words) == elf[start:start + 480] == rom.read(480)

        visits = set()
        cases = list(ref.cases())
        assert len(cases) == 240
        for case in cases:
            expected, calls, descriptor = ref.reference(ref.fixture(case), case)
            cpu = guest.Machine(words, ref.fixture(case), case)
            cpu.run()
            assert ref.public(cpu.memory) == ref.public(expected)
            assert cpu.calls == calls and cpu.observations == [descriptor]
            assert cpu.r[29] == ref.STACK + case.phase
            for reg in (*range(16, 24), 30, 31):
                assert cpu.r[reg] == cpu.before[reg]
            visits.update(cpu.visits)
        assert set(range(ref.ENTRY, ref.ENTRY + 480, 4)) <= visits
        print("120 words, 24 bindings and 240 startup cases passed")

        # The historical harness extracts its target and declarations at import.
        source = (GAME.parent / packet.SRC).read_text()
        with patch.object(packet, "recover", return_value=source):
            from tools.tests import game_startup_motion_1500e8c0_native as native

        assert native.BODY in source
        # The archived report also carries installation flags for its frozen candidate.
        with redirect_stdout(io.StringIO()):
            native.main()
        report = json.loads((packet.O / "native-qualification.json").read_text())
        assert report["positive_profiles"] == 4 and report["native_calls"] == 1920
        assert report["effective_controls"] == 6
        print("1,920 native calls passed across four profiles and six mutations were detected")


if __name__ == "__main__":
    main()
