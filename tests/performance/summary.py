"""Summarize one selection of XEGE Release measurements per machine."""

import argparse
import csv
import json
import re
import statistics
import sys
from pathlib import Path


FIELDS = (
    "run operation size input machine system cpu arch backend compiler flags revision library "
    "config warmup batch iterations elapsed_ns peak_bytes mode refresh_hz scale pixels wall_ns frame_ns"
).split()
MACHINE = "machine system cpu arch backend compiler flags revision".split()
DISPLAY = "mode refresh_hz scale pixels".split()
INPUTS = {"copy": "tile4x3-SRCCOPY", "alpha": "ARGB32-80ff0000-blue-128", "window": "manual-frame-id"}
SCENES = {f"performance.{op}.{size}" for op in INPUTS for size in ("1080p", "4k")}


def positive(text):
    if not re.fullmatch(r"[0-9]{1,19}", text) or int(text) <= 0:
        raise ValueError(f"invalid positive integer {text!r}")
    return int(text)


def observed_rate(path, run):
    """Match independent presentation observations to the submitted frame IDs."""
    evidence = path.with_suffix(".display.json")
    if not evidence.exists():
        return None, None
    data = json.loads(evidence.read_text(encoding="utf-8"))
    if (not isinstance(data, dict) or data.get("run") != run
            or not isinstance(data.get("tool"), str) or not data["tool"].strip()):
        raise ValueError("missing tool or mismatched display observation")
    duration = data.get("duration_ns")
    frames = data.get("frames")
    if (type(duration) is not int or not 0 < duration < 10**19
            or not isinstance(frames, list) or not frames):
        raise ValueError("invalid display interval")
    last_time, last_id = -1, 4
    seen = set()
    for sample in frames:
        if not isinstance(sample, list) or len(sample) != 2 or any(type(x) is not int for x in sample):
            raise ValueError("expected [offset_ns, frame_id]")
        offset, frame_id = sample
        if not last_time < offset < duration or not 5 <= frame_id <= 144 or frame_id < last_id:
            raise ValueError("invalid presentation order, time or frame ID")
        seen.add(frame_id)
        last_time, last_id = offset, frame_id
    return len(seen) * 1e9 / duration, f"tool={data['tool']} duration_ns={duration} frames={len(seen)}"


def read_scene(path):
    with path.open(encoding="utf-8", newline="") as stream:
        reader = csv.DictReader(stream, strict=True)
        if reader.fieldnames != FIELDS:
            raise ValueError("unexpected columns")
        rows = list(reader)
    if len(rows) != 7 or any(None in row or None in row.values() for row in rows):
        raise ValueError("expected seven complete batches")
    first = rows[0]
    scene = "performance.{operation}.{size}".format(**first)
    op = first["operation"]
    if scene not in SCENES or first["input"] != INPUTS[op]:
        raise ValueError("unknown scene or wrong input")
    if path.stem != first["run"] or path.parent.name != scene:
        raise ValueError("wrong run or scene path")
    if first["config"] != "Release" or first["warmup"] != "5" or first["iterations"] != "20":
        raise ValueError("expected Release, 5 warmups and 20 calls per batch")
    if not all(first[key].strip() for key in MACHINE) or first["arch"] not in ("arm64", "x86_64", "x86"):
        raise ValueError("incomplete machine details")
    backend = {"Windows": "GDI", "Darwin": "COREGRAPHICS", "Linux": "CAIRO"}
    if backend.get(first["system"].split()[0]) != first["backend"]:
        raise ValueError("unexpected platform and backend")
    if not re.fullmatch(r"[0-9a-f]{40}", first["revision"]):
        raise ValueError("expected a full benchmark revision")
    library = first["library"]
    if library != first["revision"] and not re.fullmatch(r"\d+\.\d+@[0-9a-f]{64}", library):
        raise ValueError("invalid library identity")
    if {row["batch"] for row in rows} != {str(i) for i in range(1, 8)}:
        raise ValueError("missing or duplicate batch")
    for field in FIELDS:
        if field not in ("batch", "elapsed_ns", "wall_ns", "frame_ns"):
            if any(row[field] != first[field] for row in rows):
                raise ValueError(f"{field} changed within run")
    metrics = {"peak_bytes": positive(first["peak_bytes"])}
    times = [positive(row["elapsed_ns"]) / 20 for row in rows]
    metrics["median_ns"] = statistics.median(times)
    metrics["range_ns"] = min(times), max(times)
    if op == "window":
        if not all(first[key].strip() for key in DISPLAY) or not first["mode"].startswith("INIT_ANIMATION;"):
            raise ValueError("missing display fields")
        for field in ("scale", "refresh_hz"):
            value = first[field]
            if value != "unmeasured" and (
                    not re.fullmatch(r"[0-9]{1,9}(\.[0-9]{1,9})?", value) or float(value) <= 0):
                raise ValueError(f"invalid {field}")
        if first["pixels"] != "unmeasured" and not re.fullmatch(r"[1-9]\d*x[1-9]\d*", first["pixels"]):
            raise ValueError("invalid pixel extent")
        rates = []
        for row in rows:
            frames = [positive(x) for x in row["frame_ns"].split()]
            wall = positive(row["wall_ns"])
            if len(frames) != 20 or sum(frames) != int(row["elapsed_ns"]) or sum(frames) > wall:
                raise ValueError("inconsistent frame durations")
            rates.append(20e9 / wall)
        metrics["submit_fps"] = statistics.median(rates)
        metrics["range_fps"] = min(rates), max(rates)
        metrics["display_fps"], metrics["evidence"] = observed_rate(path, first["run"])
    elif any(first[k] for k in DISPLAY) or any(row["wall_ns"] or row["frame_ns"] for row in rows):
        raise ValueError("unexpected window data")
    return scene, first, metrics


def read_selection(paths):
    scenes = {}
    for root in paths:
        files = sorted(root.rglob("*.csv")) if root.is_dir() else [root]
        for path in files:
            if path.suffix != ".csv":
                raise ValueError(f"{path}: expected a finished CSV file")
            try:
                scene, row, metrics = read_scene(path)
            except (ValueError, OSError, csv.Error) as error:
                raise ValueError(f"{path}: {error}") from error
            if scene in scenes:
                raise ValueError(f"{scene}: select exactly one run")
            if scenes:
                first, _ = next(iter(scenes.values()))
                for field in MACHINE + ["library"]:
                    if first[field] != row[field]:
                        raise ValueError(f"{scene}: mixed {field}")
            scenes[scene] = row, metrics
    if not scenes:
        raise ValueError(f"{paths}: no CSV records")
    return scenes


def check_pairs(candidate, baseline):
    new, _ = next(iter(candidate.values()))
    old, _ = next(iter(baseline.values()))
    for field in MACHINE:
        if new[field] != old[field]:
            raise ValueError(f"baseline mismatch in {field}")
    if new["backend"] != "GDI" or not new["system"].startswith("Windows "):
        raise ValueError("comparison requires Windows GDI SDK records")
    version, _, digest = new["library"].partition("@")
    if (not old["library"].startswith("25.11@") or not digest
            or tuple(map(int, version.split("."))) <= (25, 11)
            or digest == old["library"].split("@")[1]):
        raise ValueError("expected distinct candidate and v25.11 libraries")
    for scene in candidate.keys() & baseline.keys():
        for field in DISPLAY:
            if candidate[scene][0][field] != baseline[scene][0][field]:
                raise ValueError(f"{scene}: baseline mismatch in {field}")


def report(label, scenes):
    first, _ = next(iter(scenes.values()))
    print(label, *(f"{k}={first[k]}" for k in MACHINE + ["library"]))
    for scene in sorted(SCENES):
        if scene not in scenes:
            print(f"{scene} INCOMPLETE missing record")
            continue
        row, metrics = scenes[scene]
        low, high = metrics["range_ns"]
        print(scene, "run=" + row["run"], f"median_ns={metrics['median_ns']:.12g}",
              f"range_ns={low:.12g}..{high:.12g}", f"peak_bytes={metrics['peak_bytes']}")
        if "submit_fps" in metrics:
            low, high = metrics["range_fps"]
            print(" ", *(f"{k}={row[k]}" for k in DISPLAY),
                  f"submit_fps={metrics['submit_fps']:.12g}", f"range_fps={low:.12g}..{high:.12g}")
            if metrics["display_fps"] is None:
                print("  INCOMPLETE missing display observations")
            else:
                print(f"  display_fps={metrics['display_fps']:.12g}", metrics["evidence"])
            if any(row[k] == "unmeasured" for k in DISPLAY):
                print("  INCOMPLETE display environment")


def compare(candidate, baseline):
    for scene in sorted(candidate.keys() & baseline.keys()):
        row, new = candidate[scene]
        _, old = baseline[scene]
        if any(row[k] == "unmeasured" for k in DISPLAY):
            print(scene, "INCOMPLETE cannot confirm matching display environment")
            continue
        values = []
        low, high = new["range_ns"]
        old_low, old_high = old["range_ns"]
        recheck = high < old_low or low > old_high
        for key in ("median_ns", "peak_bytes", "submit_fps", "display_fps"):
            if new.get(key) is None or old.get(key) is None:
                continue
            change = (new[key] / old[key] - 1) * 100
            values.append(f"{key}={change:+.2f}%")
            worse = change < 0 if key.endswith("_fps") else change > 0
            recheck = recheck or worse
        print(scene, "change", *values, "RECHECK" if recheck else "")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("records", nargs="+", type=Path, help="selected CSV files or directories")
    parser.add_argument("--baseline", type=Path, help="matching Windows v25.11 directory")
    args = parser.parse_args()
    try:
        candidate = read_selection(args.records)
        if args.baseline:
            baseline = read_selection([args.baseline])
            check_pairs(candidate, baseline)
            report("baseline", baseline)
        report("candidate", candidate)
        if args.baseline:
            compare(candidate, baseline)
    except (ValueError, OSError, csv.Error) as error:
        print(error, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
