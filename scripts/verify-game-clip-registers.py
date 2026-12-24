#!/usr/bin/env python3
"""Exercise the retail triangle clipping register interfaces on synthetic geometry."""
from itertools import product
from pathlib import Path
import runpy
import struct

from unicorn import Uc, UC_HOOK_CODE, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
RETURN = 0x15000000
CALLS = (0x150AAB78, 0x150AABB8, 0x150AABF4, 0x150AAF60, 0x150AAFA0, 0x150AAFDC)
EDGES = ((0, 1), (0, 2), (1, 2))
LIMITS = (2, 3, 4)


def machine():
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    base, data = sections[".game"]
    assert base == RETURN
    retail = (GAME / "conker.us.bin").read_bytes()
    assert data == retail[0x2D4B0:0x2D4B0 + len(data)]
    jal = 0x0C000000 | ((0x150AA678 >> 2) & 0x3FFFFFF)
    assert tuple(base + i * 4 for i, (w,) in enumerate(struct.iter_unpack(">I", data)) if w == jal) == CALLS
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(base, 0x200000)
    cpu.mem_write(base, data)
    cpu.mem_map(0, 0x100000)
    addr, constants = sections[".game_data"]
    assert addr == 0x80082B20 and constants == retail[0x2275E0:0x2275E0 + len(constants)]
    cpu.mem_write(addr & 0x1FFFFFFF, constants)
    # Independent single-precision values occupy both even and odd registers.
    cpu.reg_write(reg.UC_MIPS_REG_CP0_STATUS, cpu.reg_read(reg.UC_MIPS_REG_CP0_STATUS) | (1 << 26))
    return cpu


def floats(cpu, first, values):
    for i, value in enumerate(values, first):
        cpu.reg_write(reg.UC_MIPS_REG_F0 + i, int.from_bytes(struct.pack(">f", value), "big"))


def run(cpu, start, end=RETURN):
    cpu.reg_write(reg.UC_MIPS_REG_RA, RETURN)
    cpu.emu_start(start, end, count=3000)
    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
    return cpu.reg_read(reg.UC_MIPS_REG_V0)


def masks(point):
    faces = sum((1 if p > h else 2 if p < -h else 0) << (2*i)
                for i, (p, h) in enumerate(zip(point, LIMITS)))
    pairs = 0
    for i, (a, b) in enumerate(EDGES):
        for j, (u, v) in enumerate(product((1, -1), repeat=2)):
            if u * point[a] + v * point[b] > LIMITS[a] + LIMITS[b]:
                pairs |= 1 << (4*i + j)
    corners = sum(1 << j for j, signs in enumerate(product((1, -1), repeat=3))
                  if sum(p*s for p, s in zip(point, signs)) > sum(LIMITS))
    return faces, pairs, corners


def check_masks(cpu):
    for i, point in enumerate(product(range(-6, 7, 2), repeat=3)):
        floats(cpu, 0, LIMITS + point)
        actual = tuple(run(cpu, addr) for addr in (0x150AA470, 0x150AA4D0, 0x150AA5A8))
        assert actual == masks(point), (point, actual, masks(point))
    return i + 1


def check_edges(cpu):
    # Cross one face at t=1/2. The other coordinate either stays inside,
    # touches the adjacent face, or misses the box by one unit.
    count = 0
    for i, site in enumerate(CALLS):
        a, b = EDGES[i % 3]
        cases = list(product(range(3), (-1, 1), (0, 1, 2), (False, True)))
        # 6 * (1/7) rounds up in single precision. The interpolated Y is
        # just above 3, so the delay-slot AND must remove the tested face.
        cases.append((1, 1, -1, False))
        for axis, sign, offset, reverse in cases:
            side = (axis + 1) % 3
            p, q = [0]*3, [0]*3
            p[axis] = sign * (LIMITS[axis] + 1)
            q[axis] = sign * (LIMITS[axis] - 1)
            p[side] = LIMITS[side] - 1 + offset
            q[side] = LIMITS[side] - 1 + offset
            # For a miss, avoid trivial shared outcodes at the two endpoints.
            if offset == 2:
                p[side] -= 1
                q[side] += 1
            if offset == -1:
                p, q = (0, 4, 0), (0, -3, 0)
            vertices = [(16, 16, 16)] * 3
            vertices[a], vertices[b] = (q, p) if reverse else (p, q)
            floats(cpu, 0, LIMITS)
            for j, vertex in enumerate(vertices):
                floats(cpu, 23 + 3*j, vertex)
                faces, pairs, corners = masks(vertex)
                cpu.reg_write(reg.UC_MIPS_REG_T4 + j, faces | (pairs << 8) | (corners << 24))
            cpu.reg_write(reg.UC_MIPS_REG_T9, 0)
            result = run(cpu, site - 24, site + 8)
            assert result == int(offset == 2), (hex(site), p, q, result)
            if offset == -1:
                assert cpu.reg_read(reg.UC_MIPS_REG_F4) & 0xFFFFFFFF == 0x40400002
            assert cpu.reg_read(reg.UC_MIPS_REG_T8) == site + 8
            assert cpu.reg_read(reg.UC_MIPS_REG_T9) in (0x150AA6AC, 0x150AA6CC, 0x150AA6F8,
                                                       0x150AA718, 0x150AA744, 0x150AA764)
            count += 1
    return count


def subtract(a, b):
    return tuple(x-y for x, y in zip(a, b))


def cross(a, b):
    return tuple(a[i]*b[j] - a[j]*b[i] for i, j in ((1, 2), (2, 0), (0, 1)))


def dot(a, b):
    return sum(x*y for x, y in zip(a, b))


def reference(vertices):
    """Integer separating axis test for a triangle and an origin-centered box."""
    edges = [subtract(vertices[i], vertices[j]) for i, j in EDGES]
    normal = cross(edges[0], edges[1])
    basis = [(1, 0, 0), (0, 1, 0), (0, 0, 1)]
    for axis in basis + [normal] + [cross(e, b) for e in edges for b in basis]:
        radius = dot(tuple(map(abs, axis)), LIMITS)
        projections = [dot(v, axis) for v in vertices]
        if min(projections) > radius or max(projections) < -radius:
            return 1, normal + (dot(normal, vertices[0]),)
    return 0, normal + (dot(normal, vertices[0]),)


def triangles():
    for x, y, z in product(range(-5, 6), repeat=3):
        yield ((x, y, z), (x+3, y-2, z+1), (x-1, y+4, z-2))
    # The large triangles cover a box cross-section without any edge entering it.
    for axis, extent in enumerate(LIMITS):
        for k in (-extent-1, -extent, 0, extent, extent+1):
            points = [(k, -20, -20), (k, 20, -20), (k, 0, 20)]
            vertices = tuple(p[-axis:] + p[:-axis] for p in points)
            yield vertices
            yield vertices[::-1]


def check_parents(cpu):
    stack = 0x800F0000
    cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
    cpu.mem_write(0xCC22C, struct.pack(">5f", *LIMITS, LIMITS[1]/LIMITS[0], LIMITS[2]/LIMITS[0]))
    count = [0, 0]
    # At these two translations all three sign bits are suppressed by the
    # |cross product component| < 1 tests. Retail accepts both triangles.
    exceptions = {((1, 4, z), (4, 2, z+1), (0, 8, z-2)) for z in (-4, 2)}
    seen = set()
    masks_seen = []
    cpu.hook_add(UC_HOOK_CODE, lambda uc, pc, size, _: masks_seen.append(
        uc.reg_read(reg.UC_MIPS_REG_T8)), begin=0x150AA80C, end=0x150AA80C)
    for vertices in triangles():
        geometric, plane = reference(vertices)
        results = []
        values = sum(vertices, ())
        for entry in (0x150AAA20, 0x150AAD98):
            cpu.mem_write(0xCC210, b"\xAA"*16)
            if entry == 0x150AAA20:
                floats(cpu, 0, LIMITS)
                floats(cpu, 23, values)
            else:
                floats(cpu, 0, (99, 99, 99))
                floats(cpu, 20, range(20, 32))
                for j, value in enumerate(values[:4]):
                    bits = int.from_bytes(struct.pack(">f", value), "big")
                    cpu.reg_write(reg.UC_MIPS_REG_A0 + j, bits)
                cpu.mem_write(0xF0010, struct.pack(">5f", *values[4:]))
            masks_seen.clear()
            result = run(cpu, entry)
            results.append(result)
            if result != geometric:
                assert (result, geometric) == (0, 1), (hex(entry), vertices)
                assert masks_seen[-3:] == [3, 3, 0], (vertices, masks_seen)
                seen.add(vertices)
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
            assert cpu.reg_read(reg.UC_MIPS_REG_T7) == RETURN
            if entry == 0x150AAD98:
                for j in range(20, 32):
                    bits = cpu.reg_read(reg.UC_MIPS_REG_F0 + j) & 0xFFFFFFFF
                    assert bits == int.from_bytes(struct.pack(">f", j), "big")
            if not result:
                actual = struct.unpack(">4f", cpu.mem_read(0xCC210, 16))
                assert actual == plane, (vertices, actual, plane)
        assert results[0] == results[1], (vertices, results)
        count[results[0]] += 1
    assert seen == exceptions, seen ^ exceptions
    return count


if __name__ == "__main__":
    cpu = machine()
    covered = set()
    entries = {0x150AA470, 0x150AA4D0, 0x150AA5A8, 0x150AA644, 0x150AA678, 0x150AA778,
               0x150AA814, 0x150AA9A0, 0x150AAA20, 0x150AAD98}
    for target in entries:
        cpu.hook_add(UC_HOOK_CODE, lambda uc, pc, size, _: covered.add(pc), begin=target, end=target)
    print(check_masks(cpu), "point mask triples")
    print(check_edges(cpu), "caller edge comparisons")
    covered.clear()
    print(check_parents(cpu), "overlap and rejection pairs")
    assert covered == entries, entries - covered
