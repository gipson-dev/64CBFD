"""Split US code without replacing maintained assembly or C sources."""
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

GAME = Path(__file__).resolve().parents[1] / "conker"
DIRECTORY = Path("asm/nonmatchings/generated_D86A0")


def fragments(master, owner):
    names = re.findall(
        r'^#pragma GLOBAL_ASM\("asm/nonmatchings/generated_D86A0/(\w+)\.s"\)',
        owner, re.M,
    )
    if not names or len(names) != len(set(names)):
        raise ValueError("Missing or duplicate collision entries")
    # Only split at entries named by the C owner. In particular the eight
    # interior ray-tracing labels share the frame of func_150AC9C0.
    offsets = [master.index("glabel " + name + "\n") for name in names]
    if offsets != sorted(offsets):
        raise ValueError("Collision entries are out of ROM order")
    for name, start, end in zip(names, offsets, offsets[1:] + [len(master)]):
        body = master[start:end]
        padding = ""
        if name == "func_150AD750":
            # The final three zero words are section alignment.
            body, tail = body.split("endlabel func_150AD364\n")
            if re.findall(r" ([0-9A-F]{8}) \*/", tail) != ["00000000"] * 3:
                raise ValueError("Unexpected collision alignment")
            padding = "    .space 12\n"
        body = re.sub(r"^endlabel \w+$", "", body, flags=re.M)
        body = re.sub(r"\n{3,}", "\n\n", body).rstrip()
        yield name, f"{body}\nendlabel {name}\n{padding}"


# These maintained files deliberately differ from splat's default boundaries.
OVERRIDES = (
    "asm/DAFA0.s",
    "asm/nonmatchings/init_38E0/func_100038E0.s",
    "asm/nonmatchings/libultra/gu/guMtxF2L/guMtxF2L.s",
)


def extract(stage):
    for name in ("conker.us.yaml", "symbol_addrs.us.txt", "conker.us.bin"):
        shutil.copyfile(GAME / name, stage / name)
    shutil.copytree(GAME / "src", stage / "src")
    splitter = GAME.parent / "tools/n64splat/split.py"
    subprocess.run([sys.executable, splitter, "conker.us.yaml"], cwd=stage, check=True)

    master = (stage / "asm/D86A0.s").read_text()
    owner = (stage / "src/game/generated_D86A0.c").read_text()
    (stage / DIRECTORY).mkdir(parents=True, exist_ok=True)
    for name, body in fragments(master, owner):
        (stage / DIRECTORY / (name + ".s")).write_text(body)

    # Never overwrite a maintained split. Older working trees can have
    # hand-labelled versions of otherwise generated files.
    for name in OVERRIDES:
        if not (GAME / name).is_file():
            raise FileNotFoundError(GAME / name)
    missing = []
    for path in (stage / "asm").rglob("*.s"):
        relative = path.relative_to(stage)
        dest = GAME / relative
        if relative.as_posix() in OVERRIDES:
            continue
        if not dest.exists():
            missing.append((path, dest))
        elif path.read_text().strip() != dest.read_text().strip():
            if relative.parent == DIRECTORY:
                raise ValueError(f"Conflicting collision fragment: {dest}")
            print(f"Preserving existing assembly that differs from splat: {relative}")
    for path, dest in missing:
        dest.parent.mkdir(parents=True, exist_ok=True)
        with dest.open("xb") as out:
            out.write(path.read_bytes())
    for name in ("conker.ld", "undefined_syms_auto.txt", "undefined_funcs_auto.txt"):
        shutil.copyfile(stage / name, GAME / name)
    shutil.copytree(stage / "assets", GAME / "assets", dirs_exist_ok=True)
    print(f"Installed {len(missing)} missing US assembly files")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(prefix="cbfd-split-", dir="/tmp") as tmp:
        extract(Path(tmp))
