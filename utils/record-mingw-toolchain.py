#!/usr/bin/env python3
"""Record the actual MinGW compiler/ABI; reject mismatched package labels."""
import argparse
import json
import pathlib
import re
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument("--compiler", required=True)
parser.add_argument("--output", required=True, type=pathlib.Path)
parser.add_argument("--expected-version")
parser.add_argument("--expected-crt")
parser.add_argument("--expected-thread")
parser.add_argument("--archive-sha256")
args = parser.parse_args()


def run(*argv, input_text=None):
    return subprocess.run([args.compiler, *argv], input=input_text,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          check=True, text=True, encoding="utf-8",
                          errors="replace").stdout


version = run("-dumpfullversion", "-dumpversion").strip()
target = run("-dumpmachine").strip().lower()
verbose = run("-v")
thread_match = re.search(r"^Thread model:\s*(.+)$", verbose, re.M | re.I)
if not thread_match:
    parser.error("cannot identify compiler thread model")
thread = thread_match.group(1).strip().lower()
macros = dict(re.findall(r"^#define[ \t]+(\w+)(?:[ \t]+([^\r\n]*))?$",
                         run("-dM", "-E", "-x", "c++", "-",
                             input_text="#include <_mingw.h>\n"), re.M))
if "__MINGW64__" not in macros or "__x86_64__" not in macros or target != "x86_64-w64-mingw32":
    parser.error(f"expected x86_64 MinGW-w64, got {target}")
crt = "ucrt" if "_UCRT" in macros else "msvcrt"
if "__SEH__" in macros:
    exception = "seh"
elif "__USING_SJLJ_EXCEPTIONS__" in macros:
    exception = "sjlj"
else:
    parser.error("unknown exception model for 64-bit compiler")
if exception != "seh":
    parser.error(f"expected x64 SEH, got {exception}")
for expected, actual, name in [(args.expected_version, version, "version"),
                               (args.expected_crt, crt, "CRT"),
                               (args.expected_thread, thread, "thread model")]:
    if expected is not None and expected != actual:
        parser.error(f"expected {name} {expected}, got {actual}")
mingw_version = ".".join(macros.get(k, "?") for k in
                         ("__MINGW64_VERSION_MAJOR", "__MINGW64_VERSION_MINOR"))
metadata = {"compiler_version": version, "target": target, "thread_model": thread,
            "crt": crt, "exception_model": exception,
            "mingw_w64_version": mingw_version, "compiler_verbose": verbose,
            "source_archive_sha256": args.archive_sha256}
args.output.mkdir(parents=True, exist_ok=True)
for filename, value in [("compiler-version.txt", version), ("compiler-target.txt", target),
                        ("thread-model.txt", thread), ("crt.txt", crt),
                        ("exception-model.txt", exception)]:
    (args.output / filename).write_text(value + "\n", encoding="utf-8")
(args.output / "toolchain.json").write_text(json.dumps(metadata, indent=2) + "\n", encoding="utf-8")
print(json.dumps({k: v for k, v in metadata.items() if k != "compiler_verbose"}, indent=2))
