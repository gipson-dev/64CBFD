"""Check descriptor history against the retail callback and independent SDK32 vectors."""
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments import game_descriptor_matrix_history_15188f84_match as history
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OBJ = "build/src/game/generated_1B5CC0.c.o"
HARNESS = r"""
static Mtx banks[512], matrices[4], expected[512];
static u8 descriptors[4 * 160];
static MatrixDescriptorIndex15188F84 entries[] = {{1,0},{3,0},{2,0}};
static MatrixDescriptorIndex15188F84 *ids = entries;
static Mtx *live = matrices;
MatrixDescriptorIndex15188F84 **D_80089240[] = {&ids};
Mtx **D_80089250[] = {&live, &live};
u16 D_800DBEE8[] = {3};
u8 *D_800DBEF4 = descriptors;
static int calls;
void bcopy(const void *source, void *destination, int length) {
    calls++;
    for (int i = 0; i < length; i++) ((u8 *)destination)[i] = ((const u8 *)source)[i];
}
static int run(void) {
    for (int i = 0; i < 256; i++) ((u8 *)matrices)[i] = 13 * i + 51;
    for (int page = 0; page < 2; page++) {
        D_800BE9C0 = page;
        for (int n = 0; n < 256; n++) {
            for (int key = 0; key < 4; key++) {
                for (int i = 0; i < 512 * 64; i++)
                    ((u8 *)expected)[i] = ((u8 *)banks)[i] = i / 64 + i / 16384 + i;
                ListNode15188A58 node = {0};
                node.kind = n;
                node.cleared = n / 2;
                node.key = (s32)(descriptors + key * 160);
                node.buffer = (u8 *)banks;
                if (key) {
                    for (int j = 0; j < n; j++) {
                        Mtx *src = j == n-1 ? matrices + key : banks + (1-page)*n + j + 1;
                        expected[page*n+j] = *src;
                    }
                }
                calls = 0;
                void (*callback)(ListNode15188A58 *) = func_15188F84;
                callback(&node);
                if (calls != (key ? n : 0) || node.cleared != (key && n ? n/2+1 : 0)) return 1;
                for (int i = 0; i < 512 * 64; i++)
                    if (((u8 *)expected)[i] != ((u8 *)banks)[i]) return 1;
            }
        }
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / "src/game/generated_1B5CC0.c").read_text()
    start = source.index("typedef struct { u16 identity, retained; } MatrixDescriptorIndex15188F84;")
    body = source[start:source.index("\n}", start)+2]
    header = "#include <ultra64.h>\nu8 D_800BE9C0;\n" + source[
        source.index("typedef struct ListNode15188A58"):source.index("extern ListNode15188A58 *D_800DF7CC")]

    def run(opt, code):
        exe = tmp / "native"
        args = native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(header + code + HARNESS + START).encode(),
                       cwd=GAME.parent, check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [("cleared = 0", "cleared = 1"), ("other + 1", "other"),
                     ("destination, 64", "destination, 63"), ("cleared++", "cleared--")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("2048 cases per native profile and four mutation controls passed", flush=True)


def verify(tmp):
    check_compiler({OBJ: [(history.FUNCTION, 404, 15)]})
    native(tmp)
    # Point the historical oracle at today's ELF without modifying its frozen bank.
    history.OUT = tmp
    baseline = tmp / "baseline/conker/build"
    baseline.mkdir(parents=True)
    image = GAME / "build/conker.us.elf"
    (baseline / image.name).symlink_to(image)
    from tools.tests import game_descriptor_matrix_history_15188f84_guest as guest

    elf = image.read_bytes()
    offset = elf_slot_offset(elf, guest.ENTRY, 404)
    linked = struct.unpack_from(">101I", elf, offset)
    retail = struct.unpack_from(">101I", (GAME / "conker.us.bin").read_bytes(), 0x1B6434)
    bound = tuple(bound_blob(*payload(GAME / OBJ, history.FUNCTION), guest.S))
    assert linked == retail == bound
    guest.streams = lambda: {"object": bound, "linked": linked, "retail": retail}
    for case in guest.cases():
        initial = guest.fixture(case)
        model = guest.Oracle(bound, initial, case)
        model.run()
        guest.check(model, initial, case)
    print(len(list(guest.cases())), "guest cases")
    guest.connected()
    print(guest.callers())


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
