"""Compare the current solver.hpp to a Git revision using the same benchmark."""
import argparse
import os
from pathlib import Path
import shlex
from statistics import median
import subprocess
import tempfile


def measure(exe):
    rows = {}
    for line in subprocess.check_output([exe], text=True).splitlines():
        case, elapsed, checksum = line.split("  ")
        rows[case] = (float(elapsed.split()[0]), checksum)
    return rows


def compare(base, mode, tmp, spatial=False, lattice=False, extrema=False, bounds=False, minkowski=False, lines=False, packing=False, directions=False, pick=False, containment=False, cpu=False):
    root = Path(__file__).resolve().parents[1]
    revision = subprocess.check_output(
        ["git", "show", "--end-of-options", base + ":solver.hpp"], cwd=root
    )
    (tmp / "solver.hpp").write_bytes(revision)
    compiler = shlex.split(os.environ.get("CXX", "g++"))
    flags = shlex.split(os.environ.get("CPPFLAGS", ""))
    flags += shlex.split(os.environ.get("CXXFLAGS", "-std=c++17 -O2"))
    source = root / "tests" / ("spatial.cpp" if spatial else "benchmark.cpp")
    if lattice:
        source = root / "tests/lattice_benchmark.cpp"
    if extrema:
        source = root / "tests/extrema_benchmark.cpp"
    if bounds:
        source = root / "tests/bounds_benchmark.cpp"
    if minkowski:
        source = root / "tests/minkowski_benchmark.cpp"
    if lines:
        source = root / "tests" / "lines_benchmark.cpp"
    if packing:
        source = root / "tests" / "packing_benchmark.cpp"
    if directions:
        source = root / "tests" / "directions_benchmark.cpp"
    if pick:
        source = root / "tests" / "pick_benchmark.cpp"
    if containment:
        source = root / "tests" / "containment_benchmark.cpp"
        if cpu:
            flags.append("-DGS_BENCH_CPU")
    programs = [tmp / "before", tmp / "after"]
    for exe, include in zip(programs, (tmp, root)):
        subprocess.run(
            [*compiler, "-I", include, *flags, f"-DGS_USE_CPP_INT={mode}",
             source, "-o", exe], check=True
        )
    samples = {}
    checksums = {}
    for trial in range(21 if cpu else 7):
        for i in ((0, 1) if trial % 2 == 0 else (1, 0)):
            for case, (time, checksum) in measure(programs[i]).items():
                if checksums.setdefault(case, checksum) != checksum:
                    raise ValueError(f"checksum mismatch for {case}")
                samples.setdefault(case, ([], []))[i].append(time)
    for case, pair in samples.items():
        old, new = map(median, pair)
        speed = f"{old/new:6.2f}x" if old and new else "below timer resolution"
        print(f"{case:26} {old:9.3f} -> {new:9.3f} us/case   {speed}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base", help="Git revision with the original solver.hpp")
    parser.add_argument("--mode", choices=("0", "1"), default="1", help="GS_USE_CPP_INT")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--lattice", action="store_true", help="time lattice counts and distance bounds")
    group.add_argument("--spatial", action="store_true", help="time closest pairs and range counts")
    group.add_argument("--extrema", action="store_true", help="time L1 diameter and maximum areas")
    group.add_argument("--bounds", action="store_true", help="time width, bounding boxes and rectangle union")
    group.add_argument("--minkowski", action="store_true", help="time Minkowski sums and polygon separation")
    group.add_argument("--lines", action="store_true", help="time weighted lines, segment cover and angle ranges")
    group.add_argument("--packing", action="store_true", help="time three-center packing")
    group.add_argument("--directions", action="store_true", help="time angles, probabilities and clustered KD-tree searches")
    group.add_argument("--pick", action="store_true", help="time signed area and lattice polygon counts")
    group.add_argument("--containment", action="store_true", help="time polygon and translated-intersection tests")
    parser.add_argument("--cpu", action="store_true", help="use 21 CPU-time samples with --containment")
    args = parser.parse_args()
    if args.cpu and not args.containment:
        parser.error("--cpu requires --containment")
    with tempfile.TemporaryDirectory() as directory:
        compare(args.base, args.mode, Path(directory), args.spatial, args.lattice, args.extrema, args.bounds, args.minkowski, args.lines, args.packing, args.directions, args.pick, args.containment, args.cpu)
