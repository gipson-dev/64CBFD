# Conker's Bad Fur Day (N64) Decompilation

A work-in-progress decompilation of *Conker's Bad Fur Day* for Nintendo 64.
The project reconstructs the original game code and data in a form that can be
built, studied, and matched against the retail ROM.

> [!IMPORTANT]
> This repository does not contain game assets or ROM files. You must provide
> your own legally obtained copy of the game.

## A little look

<p align="center">
  <a href="DOCS/images/readme/conker-throne.png">
    <img src="DOCS/images/readme/conker-throne.png" width="760" alt="Conker seated on the throne in the PC port">
  </a>
</p>

<p align="center">
  <a href="DOCS/images/readme/chapters-its-war.png">
    <img src="DOCS/images/readme/chapters-its-war.png" width="250" alt="The It's War chapter selection in the PC port">
  </a>
  <a href="DOCS/images/readme/gregg-gameplay.png">
    <img src="DOCS/images/readme/gregg-gameplay.png" width="250" alt="Gregg gameplay in the PC port">
  </a>
  <a href="DOCS/images/readme/rare-engine-64-editor.png">
    <img src="DOCS/images/readme/rare-engine-64-editor.png" width="250" alt="Conker's Bad Fur Day Training area in Rare Engine 64">
  </a>
</p>

Current measurements, verified build state, and the active resume boundary are
maintained in [Current Decomp Status](DOCS/CURRENT_STATUS.md). PC-port progress
and cross-project boundaries are maintained separately in the
[PC Port Roadmap](DOCS/PC_PORT_ROADMAP.md).

## Status

Snapshot verified on 2026-12-30. "Converted" counts functions with C source.
"Byte-exact" counts linked matches, including guarded matches.
The first table shows each section's share of all guard rows, including check-only
entries. The second shows the percentage of converted functions in each section
that use at least one guard. See
[Current Decomp Status](DOCS/CURRENT_STATUS.md) for the detailed handoff.

| Section | Converted functions | Converted bytes | Guard rows (% of all rows) |
| --- | ---: | ---: | ---: |
| Total | 5,919 / 6,051 (97.82%) | 96.92% | `[################]` 70,715 (100.00%) |
| Init | 492 / 539 (91.28%) | 92.53% | `[#+--------------]` 6,886 (9.74%) |
| Game | 5,246 / 5,330 (98.42%) | 97.24% | `[##############+-]` 63,829 (90.26%) |
| Debugger | 181 / 182 (99.45%) | 99.19% | `[----------------]` 0 (0.00%) |

| Section | Byte-exact | Guarded / converted | Guard rows | Address drift | Still different |
| --- | ---: | ---: | ---: | ---: | ---: |
| Total | `[########################]` 5,919 / 5,919 (100.00%) | `[##+-------------]` 806 / 5,919 (13.62%) | 70,715 | 0 | 0 |
| Init | `[########################]` 492 / 492 (100.00%) | `[#+--------------]` 49 / 492 (9.96%) | 6,886 | 0 | 0 |
| Game | `[########################]` 5,246 / 5,246 (100.00%) | `[##+-------------]` 757 / 5,246 (14.43%) | 63,829 | 0 | 0 |
| Debugger | `[########################]` 181 / 181 (100.00%) | `[----------------]` 0 / 181 (0.00%) | 0 | 0 | 0 |

### Matching guards

The first bar shows how many converted functions match without guards.
The next two bars split each section's guard rows into those that modify compiler
output and those that only check it.
Each `#` in a guard bar represents 6.25 percentage points and `+` marks a partial segment.
The [US word patch table](conker/retail_word_patches.us.csv) can contain multiple rows per function.
Modifying rows replace a word or relocation, insert a word, or omit one.
Check-only rows validate the existing output. [Verify the counts](scripts/verify-guard-counts.py)
with `python scripts/verify-guard-counts.py` after generating US progress.

| Section | Guard-free matches | Modifying / guard rows | Check only |
| --- | ---: | ---: | ---: |
| Total | `[#############+--]` 5,113 (86.38%) | `[###############+]` 68,004 / 70,715 (96.17%) | `[+---------------]` 2,711 (3.83%) |
| Init | `[##############+-]` 443 (90.04%) | `[###############+]` 6,855 / 6,886 (99.55%) | `[+---------------]` 31 (0.45%) |
| Game | `[#############+--]` 4,489 (85.57%) | `[###############+]` 61,149 / 63,829 (95.80%) | `[+---------------]` 2,680 (4.20%) |
| Debugger | `[################]` 181 (100.00%) | `[----------------]` 0 / 0 (0.00%) | `[----------------]` 0 (0.00%) |

### Assembly retained in the US build

Required ASM counts the boot, SDK and machine entries, the device writer, the
handwritten 64-bit generator, the system call and the Debugger TLB reader. Other retained
slots have [individual retention decisions](DOCS/WORKING_NOTES/4107-assembly-decisions-20261224.tsv).
Both columns count assembly separately from converted C.

| Section | Required ASM | Other retained ASM | Total ASM | ASM bytes |
| --- | ---: | ---: | ---: | ---: |
| Total | 36 | 96 | 132 | 69,572 |
| Init | 31 | 16 | 47 | 12,252 |
| Game | 4 | 80 | 84 | 57,160 |
| Debugger | 1 | 0 | 1 | 160 |

Function-by-function recovery updates and their supporting working-note links
are maintained in the [Update Log](DOCS/UPDATE_LOG.md), not in this overview.

## Build overview

Docker is the easiest supported environment. Native Linux and WSL also work;
native Windows without WSL or Docker is not supported by the matching IDO
toolchain.

1. Clone the repository with its submodules.
2. Place a big-endian US ROM at the repository root as `baserom.us.z64`.
3. Verify and extract the ROM.
4. Build the `conker/` code project.
5. Replace the rebuilt code sections and rebuild the ROM.

```sh
git clone --recursive https://github.com/gipson-dev/64CBFD.git
cd 64CBFD

make check
make extract
make -C conker extract
make -C conker --jobs
make -C conker replace NON_MATCHING=1
make --jobs
```

Validate the repository-local MIPS object wrappers independently with
`make tools-check`; this does not require a ROM. See
[project tools](DOCS/TOOLS.md) for usage and compatibility notes.

The decomp tools now live in
[64CBFD-Tools](https://github.com/gipson-dev/64CBFD-Tools), pinned here as the
`tools/` submodule. After pulling the split, existing checkouts can run
`bash scripts/bootstrap-tools.sh` to preserve their nested dependencies and
initialize the new tools parent. See
[tools repository setup](DOCS/TOOLS_REPOSITORY.md) for the migration and
contribution workflow.

An unmatched development build may end with `build/conker.us.z64: FAILED`.
That means the rebuilt ROM differs from retail; it does not necessarily mean
the compiler or extraction setup is broken. Follow the
[complete build instructions](DOCS/PROJECT.md#normal-build-steps) for version,
ROM byte order, Docker, WSL, and troubleshooting details.

## Contributing

The most useful current work is byte matching game functions, finishing the
small raw-assembly remainder, documenting asset formats, and improving build
tools.

For function work, start with the
[contributor and byte-matching guide](DOCS/CONTRIBUTING.md). It covers the
normal edit/build/measure loop, retail-span constraints, generated slices,
compiler-sensitive patterns, and the checks expected before a change is
published.

## Documentation

Documentation is organized by purpose in the [documentation index](DOCS/README.md):

- **Current status:** [Decomp status](DOCS/CURRENT_STATUS.md) and
  [PC port roadmap](DOCS/PC_PORT_ROADMAP.md)
- **Start and build:** [Project overview](DOCS/PROJECT.md) and
  [code sub-project](DOCS/CODE_SUBPROJECT.md)
- **Contribute:** [Contributor and byte-matching guide](DOCS/CONTRIBUTING.md)
- **Formats and tooling:** [Asset formats](DOCS/ASSET_FORMATS.md),
  [compressed config sections](DOCS/CONFIG.md), and
  [IDO toolchain](DOCS/IDO_RECOMP.md)
- **History:** [Update log](DOCS/UPDATE_LOG.md) and
  [working notes](DOCS/WORKING_NOTES.md)
