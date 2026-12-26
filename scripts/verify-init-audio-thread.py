"""Exercise the Init retrace client, audio cadence and permanent receive loop."""

import re
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x10009400
RECV, SUBMIT, CLOSE = 0x10023440, 0x100095A0, 0x10018E0C
QUEUE, DONE = 0x8003E5D0, 0x8003E608


def guest():
    obj = {"build/src/init_8F90.c.o": [("func_10009400", 416, 18)]}
    check_compiler(obj)
    check_compiler(obj, suffix=".bootstrap.compact")
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    code = sections[".init"][1]
    assert code == (GAME / "conker.us.bin").read_bytes()[0x1000 : 0x1000 + len(code)]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, code)
    cpu.mem_map(0, 0x90000)

    def put(addr, value):
        cpu.mem_write(addr, struct.pack(">I", value))

    sp = 0x80080000
    msg = 0x50000
    for i in range(3):
        put(0x3E390 + i * 4, 0x80060000 + i * 128)

    def hook(cpu, pc, size, user):
        a, b, c = [cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(3)]
        assert events, (pc, a)
        name, value = events.pop(0)
        ret = 0
        if pc == RECV:
            assert name in ("recv", "done", "drain") and c == 1 and b == sp - 12
            assert a == (DONE if name == "done" else QUEUE)
            assert cpu.mem_read(0x3B234, 4) == struct.pack(">I", sp - 28)
            assert cpu.mem_read(0x80000 - 28, 12) == struct.pack(
                ">III", 0x8007A000, QUEUE, 0
            )
            if name == "drain" and value == 2:
                cpu.emu_stop()
                return
            if name == "recv":
                cpu.mem_write(msg, struct.pack(">H", value))
                cpu.mem_write(0x2AC5C, bytes([int(force and len(events) == 3)]))
            elif name == "done":
                put(msg + 4, value)
            put(b & 0x1FFFFFFF, 0x80000000 + msg)
        elif pc == SUBMIT:
            assert name == "submit" and (a, b) == value[:2]
            ret = value[2]
        else:
            assert pc == CLOSE and name == "close" and a == 0x8003E640
            assert cpu.mem_read(msg, 2) == struct.pack(">H", value)
        for i in [*range(2, 16), 24, 25]:
            cpu.reg_write(reg.UC_MIPS_REG_0 + i, 0xBAD00000 + i)
        cpu.reg_write(reg.UC_MIPS_REG_V0, ret)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for target in (RECV, SUBMIT, CLOSE):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=target, end=target)
    count = 0
    for terminal in (4, 10, 1):
        force = terminal == 1
        for mask in range(16):
            for index in (0, 1, 2, 0xFFFFFFFF):
                put(0x3B234, 0x8007A000)
                put(0x2AE44, index)
                cpu.mem_write(0x80000 - 104, b"\xa5" * 104)
                cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
                events = []
                token = 0
                started = False
                for i in range(4):
                    ok = (mask >> i) & 1
                    events.extend(
                        [
                            ("recv", 7),
                            ("recv", 1),
                            ("submit", (0x80060000 + 128 * (index % 3), token, ok)),
                        ]
                    )
                    if ok and started:
                        token = 0x80065000 + 16 * i
                        events.append(("done", token))
                    started |= bool(ok)
                    events.append(("recv", 1))
                events.extend(
                    [
                        ("recv", terminal),
                        ("close", 4 if force else terminal),
                        ("drain", 1),
                        ("drain", 2),
                    ]
                )
                cpu.emu_start(ENTRY, 0x10000000, count=5000)
                assert not events and cpu.reg_read(reg.UC_MIPS_REG_PC) == RECV
                count += 1
    print(count, "MIPS cases passed", flush=True)


DRIVER = r"""
#include <ultra64.h>
#include <PR/n_libaudio.h>
#include "structs.h"
_Static_assert(sizeof(RetraceClient)==12,"client size");
_Static_assert(__builtin_offsetof(RetraceClient,flags)==8,"client flags");
static OSMesgQueue D_8003E5D0,D_8003E608;
static RetraceClient previous,*D_8003B234;
static struct50 buffers[3], *D_8003E390[]={buffers,buffers+1,buffers+2};
static struct51 tasks[4];
static N_ALGlobals D_8003E640;
static u8 D_8002AC5C;
static u32 D_8002AE44;
static struct53 packet;
static int terminal,mask,tick,submits,started,waiting,closed,drains,calls,error;
static struct51 *token;
static void *jump[5];
static void fail(void){ error=1;__builtin_longjmp(jump,1); }
s32 osRecvMesg(OSMesgQueue *queue,OSMesg *out,s32 block){
    RetraceClient *c=D_8003B234;
    if(++calls>20||block!=OS_MESG_BLOCK||c==&previous||c->next!=&previous||
       c->queue!=&D_8003E5D0||c->flags)fail();
    *out=&packet;
    if(waiting){
        if(queue!=&D_8003E608)fail();
        waiting=0;
        token=&tasks[submits-1];
        packet.unk4=(s32)token;
    }else{
        if(queue!=&D_8003E5D0)fail();
        if(closed){
            if(++drains==2)__builtin_longjmp(jump,1);
        }else if(tick<8){
            if(submits!=(tick+1)/2)fail();
            packet.unk0=1;
            tick++;
        }else{
            D_8002AC5C=(terminal==1);
            packet.unk0=terminal;
        }
    }
    return 0;
}
s32 func_100095A0(struct50 *buffer,struct51 *done){
    if(submits>=4||tick!=submits*2+1||buffer!=buffers+D_8002AE44%3||done!=token)fail();
    int ok=(mask>>submits++)&1;
    waiting=started&&ok;
    started|=ok;
    return ok;
}
void n_alClose(N_ALGlobals *globals){
    if(globals!=&D_8003E640||closed++||submits!=4||waiting||tick!=8||
       packet.unk0!=(terminal==1?4:terminal))fail();
}
@register
@thread
static int run(void){
    int endings[]={4,10,1};
    for(int i=0;i<3;i++)for(mask=0;mask<16;mask++)for(D_8002AE44=0;D_8002AE44<3;D_8002AE44++){
        terminal=endings[i];
        D_8002AC5C=tick=submits=started=waiting=closed=drains=calls=error=0;
        token=NULL;
        D_8003B234=&previous;
        if(!__builtin_setjmp(jump))func_10009400(0);
        if(error||drains!=2||closed!=1)return 1;
    }
    return 0;
}
"""


def native():
    def extract(file, name):
        s = (GAME / "src" / file).read_text()
        return re.search(r"^void " + name + r"\([^;]*?\) \{.*?^}", s, re.M | re.S)[0]

    driver = DRIVER.replace("@register", extract("init_50A0.c", "func_100051C8"))
    body = extract("init_8F90.c", "func_10009400")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        path = Path(tmp) / "thread.c"
        exe = path.with_suffix("")
        for i, variant in enumerate(
            [
                body,
                body.replace("frame >= 2U", "frame >= 3U"),
                body.replace("firstSubmission == 0", "firstSubmission != 0"),
                body.replace("client.flags = 0", "client.flags = 1"),
                body.replace("shutdownType = 4", "shutdownType = 10"),
            ]
        ):
            path.write_text(driver.replace("@thread", variant) + START)
            for opt in ("-O0", "-O2"):
                subprocess.run(
                    native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                    cwd=GAME.parent,
                    check=True,
                )
                assert subprocess.run([exe], timeout=5).returncode == int(i != 0)
    print("144 SDK32 cases and four controls per profile")


if __name__ == "__main__":
    native()
    guest()
