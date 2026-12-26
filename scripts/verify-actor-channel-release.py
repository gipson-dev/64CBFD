"""Verify the installed actor-channel release dispatcher without frame guards."""
import itertools
from pathlib import Path
import re
import runpy
import struct
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.tests import test_game_actor_channel_release_match as channel


def check_guest(text):
    words = list(struct.unpack_from(">63I", text, 0x172D80))
    test = channel.ActorChannelReleaseMatchTests()
    test.words = words
    test.receipt = {}
    test.test_02_guest_paths_stack_phases_unsigned_payload_and_all_words()

    class ChangingHelpers(channel.ReleaseOracle):
        def hook(self, target):
            super().hook(target)
            if target == channel.STATUS:
                self.put(channel.CHANNELS + slot, 0x80, 1)
            elif target == channel.TEARDOWN:
                self.put(channel.PAYLOADS + slot, 0xFE, 1)

    # Force the selector and payload to change across the two calls so that
    # stale reads cannot accidentally agree with the ordinary fixture.
    count = 0
    for slot, health, current, phase in itertools.product(range(16), (0, 1), (-128, 7), (0, 8)):
        initial = channel.fixture(slot, health, 7, 1, current, phase)
        model = ChangingHelpers(words, initial, slot, 1, phase).run()
        expected = dict(initial)
        calls = []
        if health == 0:
            calls.append((channel.EFFECT, (0, 0, 0, 0x32, 0, slot)))
        calls.append((channel.STATUS, (slot,)))
        expected[channel.CHANNELS + slot] = 0x80
        if current == -128:
            expected[channel.PAYLOADS + slot] = 0xFE
            calls.extend([(channel.TEARDOWN, (slot,)),
                          (channel.APPLY, (channel.ACTORS + 0x32C * slot, 0xFE))])
        else:
            calls.append((channel.SCENE, (1, 0xFFFFFF80, 0, 0, 0)))
        assert model.calls == calls
        assert channel.public(model.memory) == channel.public(expected)
        assert model.r[29] == channel.STACK + phase
        count += 1
    print(test.receipt["guest"]["cases"], "base cases and", count, "live reload cases")


def check_native(tmp):
    source = (GAME / "src/game/generated_1A0100.c").read_text()
    body = re.search(r"^void func_15172D80\(s32 channel\) \{.*?^}", source, re.M | re.S).group()
    test = channel.ActorChannelReleaseMatchTests()
    test.output = tmp
    for opt in ("-O0", "-O2", "-O3"):
        assert test.compile_native(body, "release", opt) == 0
    changes = {
        "sentinel": ("!= -1", "== -1"),
        "health": ("health == 0", "health != 0"),
        "clear": ("[channel] = -1;", "[channel] = 0;"),
        "duration": ("0x32, 0, channel", "0x31, 0, channel"),
        "status": ("func_1517F40C(channel) != 0", "func_1517F40C(channel) == 0"),
        "current": ("D_800BE9F0 !=", "D_800BE9F0 =="),
        "scene": ("func_1501C730(1,", "func_1501C730(2,"),
        "teardown": ("func_15172CA8(channel);", "(void)channel;"),
        "payload": ("D_800DD2C0[channel]", "D_800DD2C0[0]"),
        "actor": ("&D_800CC2D0[channel]", "&D_800CC2D0[channel ^ 1]"),
    }
    for label, (old, new) in changes.items():
        assert body.count(old) == 1
        assert test.compile_native(body.replace(old, new), label, "-O2") == 20, label
    print("576 native32 cases per profile and", len(changes), "negative controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_1A0100.c.o": [("func_15172D80", 252, 13)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    # func_15018F80 passes its saved channel in the JAL delay slot.
    call = struct.pack(">I", 0x0C000000 | ((channel.match.ENTRY >> 2) & 0x03FFFFFF))
    assert [m.start() for m in re.finditer(re.escape(call), text) if m.start() % 4 == 0] == [0x19038]
    assert struct.unpack_from(">I", text, 0x1903C)[0] == 0x02002025
    check_guest(rom[0x2D4B0:0x2275E0])
    check_guest(text)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        check_native(Path(folder))
