"""Compare the current solver.hpp to a Git revision using the same benchmark."""
import argparse
import os
from pathlib import Path
import shlex
from statistics import median
import subprocess
import tempfile


def measure(exe, *args):
    rows = {}
    for line in subprocess.check_output([exe, *args], text=True).splitlines():
        case, elapsed, checksum = line.split("  ")
        rows[case] = (float(elapsed.split()[0]), checksum)
    return rows


def compare(base, mode, tmp, spatial=False, lattice=False, directions=False, hulls=False, packing=False, overlap=False, circles=False,
            manhattan=False, clip=False, polygon=False, diameter=False, unions=False, crossings=False):
    root = Path(__file__).resolve().parents[1]
    revision = subprocess.check_output(
        ["git", "show", "--end-of-options", base + ":solver.hpp"], cwd=root
    )
    (tmp / "solver.hpp").write_bytes(revision)
    compiler = shlex.split(os.environ.get("CXX", "g++"))
    flags = shlex.split(os.environ.get("CPPFLAGS", ""))
    flags += shlex.split(os.environ.get("CXXFLAGS", "-std=c++17 -O2"))
    args = [name for name, enabled in (("--directions", directions), ("--hulls", hulls),
                                      ("--packing", packing), ("--overlap", overlap),
                                      ("--circles", circles), ("--manhattan", manhattan),
                                      ("--clip", clip), ("--polygon", polygon),
                                      ("--diameter", diameter), ("--unions", unions),
                                      ("--crossings", crossings)) if enabled]
    source = root / "tests" / ("spatial.cpp" if spatial or args else "benchmark.cpp")
    # Earlier revisions lack the KD counting APIs used only by --packing.
    if source.name == "spatial.cpp" and not packing:
        flags.append("-DGS_BENCH_SKIP_PACKING")
    if lattice:
        source = root / "tests/lattice_benchmark.cpp"
    programs = [tmp / "before", tmp / "after"]
    for exe, include in zip(programs, (tmp, root)):
        subprocess.run(
            [*compiler, "-I", include, *flags, f"-DGS_USE_CPP_INT={mode}",
             source, "-o", exe], check=True
        )
    samples = {}
    checksums = {}
    for trial in range(7):
        for i in ((0, 1) if trial % 2 == 0 else (1, 0)):
            for case, (time, checksum) in measure(programs[i], *args).items():
                if checksums.setdefault(case, checksum) != checksum:
                    raise ValueError(f"checksum mismatch for {case}")
                samples.setdefault(case, ([], []))[i].append(time)
    for case, pair in samples.items():
        old, new = map(median, pair)
        print(f"{case:26} {old:9.3f} -> {new:9.3f} us/case   {old/new:6.2f}x")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base", help="Git revision with the original solver.hpp")
    parser.add_argument("--mode", choices=("0", "1"), default="1", help="GS_USE_CPP_INT")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--lattice", action="store_true", help="time lattice counts and distance bounds")
    group.add_argument("--spatial", action="store_true", help="time point sets, range queries and convex geometry")
    group.add_argument("--directions", action="store_true", help="time angular queries and collinear groups")
    group.add_argument("--hulls", action="store_true", help="time integer hulls and convex layers")
    group.add_argument("--packing", action="store_true", help="time three-center packing and KD queries")
    group.add_argument("--overlap", action="store_true", help="time weighted disk feasibility and search")
    group.add_argument("--circles", action="store_true", help="time disk union areas")
    group.add_argument("--manhattan", action="store_true", help="time L1 diameters")
    group.add_argument("--clip", action="store_true", help="time disk-polygon intersections")
    group.add_argument("--polygon", action="store_true", help="time polygon measurements and predicates")
    group.add_argument("--diameter", action="store_true", help="time convex diameter and obstacle paths")
    group.add_argument("--unions", action="store_true", help="time axis-aligned rectangle unions")
    group.add_argument("--crossings", action="store_true", help="time orthogonal segment intersection counts and shared sweeps")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as directory:
        compare(args.base, args.mode, Path(directory), args.spatial, args.lattice, args.directions, args.hulls,
                args.packing, args.overlap, args.circles, args.manhattan, args.clip, args.polygon, args.diameter, args.unions,
                args.crossings)
