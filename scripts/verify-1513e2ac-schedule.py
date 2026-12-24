#!/usr/bin/env python3
"""Compare the two surface quad schedules using symbolic scalar expressions.

Model a disjoint record and stack, ordinary RAM, masked FP exceptions and
ABI-conforming helpers. Check ordered stores and call inputs, including both
normalization buffers. This complements execution with the real MIPS helpers.
"""
import itertools
from pathlib import Path
import re
import runpy

import capstone

quad = runpy.run_path(str(Path(__file__).with_name("verify-1513e2ac-quad.py")))


def decode(code):
    mips = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_MIPS32)
    out = []
    for ins in mips.disasm(code, 0):
        args = ins.op_str.replace("$", "").split(", ")
        out.append((ins.mnemonic, args))
    assert len(out) * 4 == len(code)
    return out


def trace(program, slope, success, choices, visited):
    # Concrete private addresses, symbolic floating-point and incoming data.
    record, stack = 0x10000, 0x20000
    r = dict(zero=0, a0=record, a1="indirect", a2="packed", a3="x", sp=stack, ra="return")
    saved = {"f" + str(i): "saved" + str(i) for i in range(20, 32)}
    r.update(saved)
    mem = {stack + 16 + 4*i: k for i, k in enumerate(("y", "z", "width", "depth", "angle"))}
    events = []
    flags = iter(choices)
    pc = 0

    def address(s):
        off, reg = re.fullmatch(r"([^()]*)\((\w+)\)", s).groups()
        return r[reg] + int(off or "0", 0)

    def step(index):
        visited.add(index)
        op, args = program[index]
        dst = args[0]
        if op == "nop":
            return
        if op in ("lw", "lwc1", "lbu", "ldc1"):
            p = address(args[1])
            if op == "lbu":
                assert p == stack + 35
                r[dst] = ("byte", mem[p-3])
            elif op == "ldc1":
                r[dst], r["f" + str(int(dst[1:])+1)] = mem[p]
            else:
                r[dst] = mem[p]
        elif op in ("sw", "swc1", "sdc1", "sh"):
            p = address(args[1])
            if op == "sh":
                assert 64 <= p-record < 128 and (p-record) % 16 in (0, 2, 4)
                events.append(("half", p-record, r[dst]))
            else:
                assert stack-272 <= p < stack+16
                mem[p] = (r[dst], r["f" + str(int(dst[1:])+1)]) if op == "sdc1" else r[dst]
        elif op in ("move", "mov.s", "mfc1"):
            r[dst] = r[args[1]]
        elif op == "mtc1":
            r[args[1]] = r[dst]
        elif op == "lui":
            r[dst] = int(args[1], 0) << 16
        elif op == "addu":
            r[dst] = r[args[1]] + r[args[2]]
        elif op in ("addiu", "sll", "sra", "slti", "andi"):
            x, k = r[args[1]], int(args[2], 0)
            if op == "andi":
                assert k == 255 and x in (("subtract64", "angle"), ("subtract64", ("byte", "angle")))
                r[dst] = "angle-minus-64-modulo-256"
            elif op == "addiu":
                if not isinstance(x, int):
                    assert k == -64
                    r[dst] = ("subtract64", x)
                else:
                    r[dst] = x + k
            elif op == "slti":
                r[dst] = int(x < k)
            else:
                assert 0 <= x <= 4 << 16
                r[dst] = x << k if op == "sll" else x >> k
        elif op == "c.eq.s":
            a, b = (r[t] for t in args)
            assert a == 0 or b == 0
            r["eq"] = a or b
        elif op in ("sqrt.s", "neg.s", "abs.s", "trunc.w.s", "mul.s", "div.s", "add.s", "sub.s"):
            operands = [r[t] for t in args[1:]]
            # IDO swaps the squared terms in the Z norm. For finite geometry
            # inputs this does not change rounding. Never reassociate a sum.
            if op == "add.s" and all(isinstance(t, tuple) and t[0] == "mul.s" and t[1] == t[2] for t in operands):
                operands.sort(key=repr)
            r[dst] = (op, *operands)
        else:
            raise AssertionError((index, op))

    def call(target):
        argc = 1 if target == 0x151423D8 else 4
        args = tuple(r["a" + str(i)] for i in range(argc))
        inputs = ()
        if target == 0x15145128:
            assert args[0] == args[1]
            inputs = tuple(mem[args[0]+i] for i in (0, 4, 8))
        events.append(("call", target, args, inputs))
        result = ("result", len(events))
        if target == 0x15144E80:
            for axis in (1, 2):
                for i in (0, 4, 8):
                    mem[args[axis]+i] = ("basis", axis, i)
        elif target == 0x15145128:
            for i in (0, 4, 8):
                mem[args[0]+i] = ("normalized", inputs, i)
        elif target == 0x1510E388:
            mem[args[2]], mem[args[3]] = "slopeX", "slopeZ"
        else:
            assert target == 0x151423D8
        for key in list(r):
            if key not in saved and key not in ("sp", "zero"):
                del r[key]
        for i in range(0, 16, 4):
            mem.pop(r["sp"]+i, None)
        r["f0" if argc == 1 else "v0"] = result

    for _ in range(600):
        op, args = program[pc]
        if op not in ("jal", "jr", "b", "beqz", "bnez", "bnel", "bc1t", "bc1tl"):
            step(pc)
            pc += 1
            continue
        visited.add(pc)
        take = True
        if op in ("bc1t", "bc1tl"):
            events.append(("zero", r["eq"]))
            take = next(flags)
        elif op in ("beqz", "bnez", "bnel"):
            x = r[args[0]]
            if op == "bnel":
                assert args[1] == "zero"
            if isinstance(x, int):
                assert op != "beqz"
                take = bool(x)
            elif op == "beqz":
                assert x == "packed"
                take = slope
            else:
                assert x[0] == "result"
                events.append(("success", x))
                take = success
        elif op == "jr":
            assert r[args[0]] == "return"
        if take or op not in ("bnel", "bc1tl"):
            step(pc+1)
        if op == "jr":
            assert r["sp"] == stack and all(r[k] == v for k, v in saved.items())
            assert r["v0"] == int(success) and next(flags, None) is None
            return events
        if op == "jal":
            call(0x10000000 | int(args[0], 0))
            pc += 2
        else:
            pc = int(args[-1], 0) // 4 if take else pc+2
    raise AssertionError("Unbounded execution")


def verify(code):
    game = quad["ROOT"] / "conker"
    off = quad["OFFSET"]
    retail = (game / "conker.us.bin").read_bytes()[off:off+quad["SIZE"]]
    programs = [decode(p) for p in (retail, code)]
    visited = [set(), set()]
    count = 0
    for slope, success in itertools.product((False, True), repeat=2):
        for choices in itertools.product((False, True), repeat=8 if slope and success else 0):
            a, b = [trace(p, slope, success, choices, seen) for p, seen in zip(programs, visited)]
            assert a == b, (slope, success, choices, next(((x, y) for x, y in zip(a, b) if x != y), None))
            count += 1
    for p, seen in zip(programs, visited):
        # IDO copied a zero assignment into the branch-likely delay slot.
        skipped = set(range(len(p))) - seen
        if skipped:
            assert len(skipped) == 1
            index, = skipped
            assert p[index][0] == "mov.s"
            assert any(op == "bc1tl" and int(args[0], 0) == (index+1)*4
                       and p[i+1] == p[index] for i, (op, args) in enumerate(p))
    print(count, "matching paths, instruction coverage", [len(v) for v in visited])


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Checks require Python assertions enabled")
    verify(quad["compile_candidate"]())
