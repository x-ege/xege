"""Measure Windows x64 XEGE implementation coverage with clang-cl and Ninja."""

import argparse
import json
import os
from pathlib import Path
import re
import stat
import subprocess
import sys
from xml.etree import ElementTree as ET

from check_ctest import REQUIRED_CASES, WINDOWS_GUI_CASES

ROOT = Path(__file__).resolve().parents[2]


def build(directory, windows):
    # Pass the compiler to nested CMake checks as well as the main build.
    resource = subprocess.check_output(["clang", "-print-resource-dir"], text=True).strip()
    runtime = Path(resource) / "lib" / "windows" / "clang_rt.profile-x86_64.lib"
    if not runtime.is_file():
        raise RuntimeError(f"Missing x64 profile runtime: {runtime}")
    env = dict(os.environ, CC="clang-cl", CXX="clang-cl")
    env["LIB"] = str(runtime.parent) + os.pathsep + env.get("LIB", "")
    subprocess.run([
        "cmake", "-S", ROOT, "-B", directory, "-G", "Ninja",
        "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_CXX_STANDARD=17",
        "-DCMAKE_CXX_STANDARD_REQUIRED=ON", "-DCMAKE_CXX_EXTENSIONS=OFF",
        "-DCMAKE_CXX_FLAGS=/EHsc /clang:-fprofile-instr-generate /clang:-fcoverage-mapping /utf-8",
        "-DCMAKE_CXX_FLAGS_RELEASE=/Od /DNDEBUG",
        "-DCMAKE_EXE_LINKER_FLAGS=clang_rt.profile-x86_64.lib /INCLUDE:__llvm_profile_runtime",
        "-DEGE_BUILD_TEST=ON", "-DEGE_BUILD_DEMO=OFF", "-DEGE_BUILD_TEMP=OFF",
        "-DEGE_ENABLE_CAMERA_CAPTURE=ON", "-DEGE_ENABLE_CAMERA_TESTS=OFF",
        "-DEGE_ENABLE_WINDOW_TESTS=" + ("ON" if windows else "OFF"),
    ], env=env, check=True)
    subprocess.run(["cmake", "--build", directory], env=env, check=True)
    return env


def check_run(suite, profiles, units, windows):
    if suite.tag != "testsuite":
        raise RuntimeError("Expected one CTest testsuite")
    required = REQUIRED_CASES
    if units:
        required = tuple(name for name in required if name.startswith(("unit.", "api.", "internal.")))
    elif windows:
        required += WINDOWS_GUI_CASES
    # A failed assertion still produces valid execution counts. Missing or skipped tests do not.
    cases = suite.findall("testcase")
    names = [case.get("name", "") for case in cases]
    if any(not name.strip() for name in names):
        raise RuntimeError("Test has no name")
    for name in required:
        if names.count(name) != 1:
            raise RuntimeError(f"Expected exactly one execution of {name}")
    for case in cases:
        if (case.get("status") not in ("run", "fail") or case.get("disabled") == "true" or
                case.find("skipped") is not None or case.find("error") is not None):
            raise RuntimeError(f"Test did not run: {case.get('name')}")
    # Each non-CMake case currently runs exactly one instrumented process.
    count = sum(not name.startswith("cmake.") for name in names)
    if not count or len(profiles) != count:
        raise RuntimeError(f"Incomplete run: {len(profiles)} profiles for {count} executable tests")
    for profile in profiles:
        try:
            metadata = Path(profile).lstat()
        except OSError as error:
            raise RuntimeError(f"Invalid profile (missing or unreadable): {profile}") from error
        if not stat.S_ISREG(metadata.st_mode) or metadata.st_size <= 0:
            raise RuntimeError(f"Invalid profile (not a non-empty regular file): {profile}")


def measure(directory, env, units, windows):
    raw = directory / "raw"
    raw.mkdir()
    env["LLVM_PROFILE_FILE"] = str(raw / "%m-%p.profraw")
    command = ["ctest", "-C", "Release", "-LE", "^performance$", "--no-tests=error",
               "--output-on-failure", "--output-junit", "tests.xml"]
    if units:
        command += ["-R", r"^(unit|api|internal)\."]
    result = subprocess.run(command, cwd=directory, env=env)
    suite = ET.parse(directory / "tests.xml").getroot()
    check_run(suite, list(raw.glob("*.profraw")), units, windows)
    subprocess.run(["llvm-profdata", "merge", "-sparse", "raw", "-o", "tests.profdata"],
                   cwd=directory, check=True)
    return result.returncode


def report(directory):
    # All library objects count, including modules not linked into any test executable.
    obj_root = Path("CMakeFiles/xege.dir/src")
    objects = sorted(p.relative_to(directory) for p in (directory / obj_root).rglob("*.cpp.obj"))
    if not objects:
        raise RuntimeError("No XEGE objects in the Ninja build")
    options = [str(objects[0])] + ["-object=" + str(p) for p in objects[1:]]
    options += [r"-ignore-filename-regex=[/\\]external[/\\]|[/\\]3rdparty[/\\]|[/\\]Program Files|\.h(pp)?$"]
    profile = "-instr-profile=tests.profdata"

    def summary(flag):
        data = subprocess.check_output(["llvm-cov", "export", *options, flag, "-summary-only"], cwd=directory)
        return json.loads(data)["data"][0]

    def counts(data):
        return {Path(f["filename"]): tuple(f["summary"][k]["count"] for k in ("lines", "functions", "branches"))
                for f in data["files"]}

    measured = summary(profile)
    sources = {ROOT / "src" / p.relative_to(obj_root).with_suffix("") for p in objects}
    files = counts(measured)
    if not files or not set(files).issubset(sources) or files != counts(summary("--empty-profile")):
        raise RuntimeError("Unexpected source list or coverage denominator")
    # clang-cl also emits zero-hash placeholders for unused header definitions.
    dump = subprocess.run(["llvm-cov", "report", *options, profile, "-dump", "--num-threads=1"], cwd=directory,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=True)
    (directory / "llvm-report.txt").write_bytes(dump.stdout)
    mismatches = [line for line in dump.stdout.splitlines() if b"hash-mismatch:" in line]
    reported = sum(map(int, re.findall(rb"(\d+) functions? (?:have|has) mismatched data", dump.stdout)))
    if reported != len(mismatches) or any(not line.rstrip().endswith(b"hash = 0x0") for line in mismatches):
        raise RuntimeError("Inconsistent profile data, see llvm-report.txt")
    (directory / "coverage.json").write_text(json.dumps(measured, indent=2), encoding="utf-8")
    subprocess.run(["llvm-cov", "show", *options, profile, "-format=html", "-show-branches=count",
                    "-output-dir=html"], cwd=directory, check=True)
    for name in ("lines", "functions", "branches"):
        stat = measured["totals"][name]
        print(f"{name}: {stat['covered']}/{stat['count']} ({stat['percent']:.2f}%)")
    print(directory / "html" / "index.html")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path, help="new build directory")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--windows", action="store_true", help="include interactive window tests")
    group.add_argument("--units", action="store_true", help="only the tests/unit modules")
    args = parser.parse_args()
    directory = args.directory.resolve()
    directory.mkdir(parents=True, exist_ok=False)
    env = build(directory, args.windows)
    status = measure(directory, env, args.units, args.windows)
    report(directory)
    return status


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, RuntimeError, subprocess.CalledProcessError, ET.ParseError) as error:
        sys.exit(f"Coverage error: {error}")
