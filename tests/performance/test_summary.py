import csv
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


FIELDS = (
    "run operation size input machine system cpu arch backend compiler flags revision library "
    "config warmup batch iterations elapsed_ns peak_bytes mode refresh_hz scale pixels wall_ns frame_ns"
).split()
SUMMARY = Path(__file__).with_name("summary.py")


class SummaryTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory(prefix="xege-summary-")
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.candidate = self.root / "candidate"
        self.baseline = self.root / "baseline"
        self.candidate.mkdir()
        self.baseline.mkdir()

    def rows(self, operation="copy", size="1080p", run="run-1", factor=1, old=False):
        rows = []
        for batch in (7, 2, 5, 1, 6, 3, 4):
            mean = int(batch * 10 * factor)
            row = dict.fromkeys(FIELDS, "")
            row.update(
                run=run, operation=operation, size=size,
                input={"copy": "tile4x3-SRCCOPY", "alpha": "ARGB32-80ff0000-blue-128",
                       "window": "manual-frame-id"}[operation],
                machine="test, machine", system="Windows 22631", cpu="test CPU",
                arch="x86_64", backend="GDI", compiler="GNU-16.2.0", flags="-O3 -DNDEBUG",
                revision="a" * 40, library=("25.11@" + "d" * 64 if old else "26.12@" + "b" * 64),
                config="Release", warmup=5, batch=batch, iterations=20,
                elapsed_ns=mean * 20, peak_bytes=1048576,
            )
            if operation == "window":
                row.update(
                    mode="INIT_ANIMATION;display_fps=unmeasured", refresh_hz="60", scale="1",
                    pixels="1920x1080" if size == "1080p" else "3840x2160",
                    wall_ns=mean * 40, frame_ns=" ".join([str(mean)] * 20),
                )
            rows.append(row)
        return rows

    def write(self, rows, directory=None):
        first = rows[0]
        path = (directory or self.candidate) / (
            f"performance.{first['operation']}.{first['size']}/{first['run']}.csv"
        )
        path.parent.mkdir(parents=True, exist_ok=True)
        with path.open("w", newline="", encoding="utf-8") as output:
            writer = csv.DictWriter(output, fieldnames=FIELDS)
            writer.writeheader()
            writer.writerows(rows)
        return path

    def run_summary(self, baseline=False, expected=0):
        command = [sys.executable, "-B", str(SUMMARY), str(self.candidate)]
        if baseline:
            command += ["--baseline", str(self.baseline)]
        result = subprocess.run(command, cwd=self.root, capture_output=True, text=True, timeout=15)
        self.assertEqual(result.returncode, expected, result.stderr + result.stdout)
        if expected:
            self.assertTrue(result.stderr.strip())
        return result.stdout

    def test_partial_summary_and_shuffled_batches(self):
        self.write(self.rows())
        output = self.run_summary()
        for value in ("performance.copy.1080p", "median_ns=40", "range_ns=10..70",
                      "peak_bytes=1048576", "INCOMPLETE"):
            self.assertIn(value, output)

    def test_scenes_have_independent_runs_and_window_submit_rate(self):
        for operation in ("copy", "alpha", "window"):
            for size in ("1080p", "4k"):
                self.write(self.rows(operation, size, run=f"{operation}-{size}"))
        output = self.run_summary()
        for operation in ("copy", "alpha", "window"):
            for size in ("1080p", "4k"):
                self.assertIn(f"performance.{operation}.{size}", output)
        self.assertIn("submit_fps=", output)
        self.assertIn("INCOMPLETE", output)
        for size in ("1080p", "4k"):
            name = "window-" + size
            evidence = self.candidate / ("performance.window." + size) / (name + ".display.json")
            data = dict(run=name, tool="fixture", duration_ns=10**9, frames=[[0, 5], [500000000, 6]])
            evidence.write_text(json.dumps(data), encoding="utf-8")
        self.assertNotIn("INCOMPLETE", self.run_summary())

    def test_baseline_change_and_zero_change(self):
        self.write(self.rows(old=True), self.baseline)
        for factor, change in ((1.25, "+25.00%"), (1, "+0.00%")):
            with self.subTest(factor=factor):
                self.write(self.rows(factor=factor))
                output = self.run_summary(baseline=True)
                self.assertIn("median_ns=" + change, output)
                self.assertEqual("RECHECK" in output, factor > 1)

    def test_disjoint_faster_times_and_larger_peak_need_review(self):
        self.write(self.rows(old=True), self.baseline)
        for factor, memory in ((0.1, 1048576), (1, 2097152)):
            rows = self.rows(factor=factor)
            for row in rows:
                row["peak_bytes"] = memory
            self.write(rows)
            self.assertIn("RECHECK", self.run_summary(baseline=True))

    def test_submissions_and_observed_frames_have_separate_rates(self):
        old = self.write(self.rows("window", old=True), self.baseline)
        rows = self.rows("window")
        for row in rows:
            row["wall_ns"] *= 2
        new = self.write(rows)
        output = self.run_summary(baseline=True)
        self.assertIn("submit_fps=6250000", output)
        self.assertIn("submit_fps=-50.00% RECHECK", output)
        self.assertIn("INCOMPLETE missing display observations", output)
        for path, ids in ((old, [5, 6, 7]), (new, [5, 5, 7])):
            data = dict(run="run-1", tool="fixture", duration_ns=10**9,
                        frames=[[i * 100000000, n] for i, n in enumerate(ids)])
            path.with_suffix(".display.json").write_text(json.dumps(data), encoding="utf-8")
        output = self.run_summary(baseline=True)
        self.assertIn("display_fps=2 tool=fixture duration_ns=1000000000 frames=2", output)
        self.assertIn("display_fps=-33.33% RECHECK", output)

    def test_invalid_observations(self):
        path = self.write(self.rows("window")).with_suffix(".display.json")
        for change in (dict(run="other"), dict(tool=None), dict(duration_ns=0),
                       dict(frames=[]), dict(frames=[[0, 4]]), dict(frames=[[50, 145]]),
                       dict(frames=[[10, 5], [10, 6]]), dict(frames=[[10, 7], [20, 6]]),
                       dict(frames=[[100, 5]]), dict(frames=[[0, True]])):
            with self.subTest(change=change):
                data = dict(run="run-1", tool="fixture", duration_ns=100, frames=[[0, 5]])
                data.update(change)
                path.write_text(json.dumps(data), encoding="utf-8")
                self.run_summary(expected=1)

    def test_reject_unrelated_or_inverted_versions_and_invalid_baselines(self):
        self.write(self.rows())
        for field, value in (("library", "26.12@" + "d" * 64), ("library", "25.11@" + "b" * 64),
                             ("library", "a" * 40), ("peak_bytes", 0), ("elapsed_ns", 0)):
            with self.subTest(field=field, value=value):
                rows = self.rows(old=True)
                for row in rows:
                    row[field] = value
                self.write(rows, self.baseline)
                self.assertFalse(self.run_summary(baseline=True, expected=1))
        self.write(self.rows(old=True))
        self.write(self.rows(), self.baseline)
        self.run_summary(baseline=True, expected=1)

    def test_incompatible_or_invalid_display(self):
        self.write(self.rows("window"))
        for field, value in (("refresh_hz", "75"), ("refresh_hz", "nan"), ("scale", "0"),
                             ("scale", "2"), ("mode", "other"), ("pixels", "1280x720")):
            rows = self.rows("window", old=True)
            for row in rows:
                row[field] = value
            self.write(rows, self.baseline)
            self.run_summary(baseline=True, expected=1)
        for field, value in (("scale", "0"), ("refresh_hz", "nan"), ("pixels", "0x0")):
            rows = self.rows("window")
            for row in rows:
                row[field] = value
            self.write(rows)
            self.run_summary(expected=1)

    def test_missing_display_environment_prevents_window_comparison(self):
        for directory in (self.candidate, self.baseline):
            rows = self.rows("window", old=directory == self.baseline)
            for row in rows:
                row["scale"] = "unmeasured"
            self.write(rows, directory)
        output = self.run_summary(baseline=True)
        self.assertIn("INCOMPLETE cannot confirm matching display environment", output)
        self.assertNotIn(" change ", output)

    def test_ignore_unpublished_files_and_reject_misfiled_runs(self):
        path = self.write(self.rows())
        path.with_suffix(".csv.1.part").write_text("partial", encoding="utf-8")
        self.run_summary()
        path.rename(path.with_name("wrong.csv"))
        self.run_summary(expected=1)

    def test_missing_or_malformed_csv(self):
        self.run_summary(expected=1)
        path = self.write(self.rows())
        for content in ("", "run,operation\nrun-1,copy\n", path.read_text() + "extra,column\n"):
            with self.subTest(content=content[:30]):
                path.write_text(content, encoding="utf-8")
                self.run_summary(expected=1)

    def test_invalid_values_and_missing_or_duplicate_batches(self):
        changes = (
            ("elapsed_ns", 0), ("elapsed_ns", -20), ("elapsed_ns", "nan"),
            ("elapsed_ns", "inf"), ("peak_bytes", 0), ("batch", 0),
            ("iterations", 0), ("warmup", -1), ("revision", "unknown"),
            ("library", "26.12@bad"), ("config", "Debug"), ("input", "wrong-input"),
        )
        for field, value in changes:
            with self.subTest(field=field, value=value):
                rows = self.rows()
                rows[0][field] = value
                self.write(rows)
                self.run_summary(expected=1)
        for mutation in ("missing", "duplicate"):
            with self.subTest(mutation=mutation):
                rows = self.rows()
                if mutation == "missing":
                    rows.pop()
                else:
                    rows[0]["batch"] = rows[1]["batch"]
                self.write(rows)
                self.run_summary(expected=1)

    def test_duplicate_scene(self):
        self.write(self.rows(run="first"))
        self.write(self.rows(run="second"))
        self.run_summary(expected=1)

    def test_environment_or_library_mixed_across_scenes(self):
        self.write(self.rows())
        changes = (
            ("machine", "other machine"), ("system", "Windows 19045"),
            ("cpu", "other CPU"), ("arch", "arm64"), ("backend", "CAIRO"),
            ("compiler", "GNU-12.2.0"), ("flags", "-O2"),
            ("revision", "c" * 40), ("library", "26.12@" + "d" * 64),
            ("library", "25.11@" + "b" * 64),
        )
        for field, value in changes:
            with self.subTest(field=field):
                rows = self.rows("alpha", run="alpha-run")
                for row in rows:
                    row[field] = value
                self.write(rows)
                self.run_summary(expected=1)

    def test_baseline_environment_or_benchmark_mismatch(self):
        self.write(self.rows())
        for field, value in (("machine", "other machine"), ("flags", "-O2"),
                             ("revision", "c" * 40)):
            with self.subTest(field=field):
                rows = self.rows(old=True)
                for row in rows:
                    row[field] = value
                self.write(rows, self.baseline)
                self.run_summary(baseline=True, expected=1)

    def test_window_frame_totals_and_wall_time(self):
        for field, value in (("frame_ns", "10 " * 19), ("frame_ns", "1 " * 20),
                             ("frame_ns", "0 " * 20), ("wall_ns", 1)):
            with self.subTest(field=field, value=value):
                rows = self.rows("window")
                rows[0][field] = value
                self.write(rows)
                self.run_summary(expected=1)


if __name__ == "__main__":
    unittest.main()
