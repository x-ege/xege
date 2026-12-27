"""Render one CTest JUnit XML as a self-contained, offline Chinese report."""

import argparse
import base64
from collections import Counter
from datetime import datetime
from html import escape
import json
import math
import os
from pathlib import Path
import re
from string import Template
import subprocess
import sys
from xml.etree import ElementTree as ET


STATUSES = {
    "passed": "通过", "failed": "失败", "error": "错误", "skipped": "跳过",
    "disabled": "禁用", "notrun": "未运行",
}
BACKENDS = {"coregraphics": "Core Graphics", "cairo": "Cairo", "gdi": "GDI"}
SCENES = {
    "visual.alpha": "透明混合", "visual.clip": "视口四边裁剪", "visual.rotate": "旋转与缩放",
    "visual.path": "路径变换", "visual.text": "中英文排版",
    "api.pixel": "单点写入与裁剪", "api.image": "调整尺寸后的视口", "api.primitives": "实心圆与轮廓",
    "api.putimage": "顺时针旋转 90° 并放大两倍", "api.codec": "奇数宽 BMP 解码",
    "api.path": "视口平移与路径填充", "api.text": "文字半幅裁剪",
    "api.brush": "教程顺序的四点渐变三角带", "api.gradient_square": "边界顺序的四点渐变方形诊断",
}


def duration(value):
    number = float(value)
    if not math.isfinite(number) or number < 0:
        raise ValueError("耗时必须为非负有限数")
    return number


def status(case):
    if case.find("error") is not None:
        return "error"
    if case.find("failure") is not None or case.get("status") == "fail":
        return "failed"
    if case.get("status") == "disabled" or case.get("disabled") == "true":
        return "disabled"
    skipped = case.find("skipped")
    if skipped is not None:
        reason = skipped.get("message", "").lower()
        if reason == "disabled":
            return "disabled"
        if "unable to find executable" in reason:
            return "notrun"
        return "skipped"
    return "passed" if case.get("status") == "run" else "notrun"


def png(path, root):
    """Only embed regular PNG files contained in the expected image root."""
    try:
        path.resolve().relative_to(root.resolve())
        if not path.is_file():
            return None
        data = path.read_bytes()
        if data.startswith(b"\x89PNG\r\n\x1a\n"):
            return "data:image/png;base64," + base64.b64encode(data).decode("ascii")
    except (OSError, ValueError):
        pass
    return None


def pictures(case, xml, config, timestamp, backend):
    name = case.get("name")
    kind, scene = name.split(".")
    log = case.findtext("system-out", "")
    directories = [line.split("=", 1)[1] for line in log.splitlines() if line.startswith("artifact_directory=")]
    expected = f"test-artifacts/{config}/{name}"
    if directories and any(directory != expected for directory in directories):
        return ""

    def artifact(suffix):
        filename = f"{scene}.{suffix}.png"
        path = xml.parent / "test-artifacts" / config / name / filename
        if timestamp is None or not re.search(r"(?m)^artifact=" + re.escape(filename) + r" size=\d+x\d+\s*$", log):
            return None
        # Only the start time is rounded. A PNG written after JUnit belongs to a later run.
        try:
            if timestamp - 2 <= path.stat().st_mtime <= xml.stat().st_mtime:
                return png(path, xml.parent)
        except OSError:
            return None

    actual = artifact("actual")
    if not actual:
        return ""
    if kind == "visual":
        root = Path(__file__).resolve().parents[1] / "visual" / "reference"
        reference = png(root / backend / (scene + ".png"), root) if backend else None
        source = BACKENDS.get(backend, "未知后端")
    else:
        reference = artifact("reference")
        source = "理想圆轮廓" if name == "api.primitives" else "用例期望"
    expected = f'<img alt="参考图" src="{reference}">' if reference else '<span>缺少参考图</span>'
    diff = '<canvas role="img" aria-label="RGB 差异图"></canvas>' if reference else '<span>无法比较</span>'
    return (
        f'<div class="pictures"><figure><figcaption>实际图</figcaption><img alt="实际图" src="{actual}"></figure>'
        f'<figure><figcaption>参考图 <span>{source}</span></figcaption>{expected}</figure>'
        f'<figure><figcaption>差异图</figcaption>{diff}</figure></div>'
    )


def case_row(case, state, tags, index, link):
    log = []
    for child in case:
        if child.tag in ("failure", "error", "skipped", "system-out", "system-err"):
            log.extend(filter(None, (child.get("message"), child.text)))
    text = "\n".join(log).strip() or "无输出日志。"
    root = Path(__file__).resolve().parents[2]
    for prefix in (str(root), root.as_posix()):
        text = text.replace(prefix + "/", "").replace(prefix + "\\", "")
    name = escape(case.get("name"))
    seconds = duration(case.get("time", "0"))
    return (
        f'<tbody class="{state}" id="case-{index}" data-labels="{escape(";".join(tags))}">'
        f'<tr><td><span class="badge">{STATUSES[state]}</span></td><th scope="row"><code>{name}</code></th>'
        f'<td class="tags">{escape(" · ".join(tags))}</td><td class="time">{seconds:.3f} s</td><td>{link}</td>'
        f'<td><button aria-label="查看 {name} 日志" aria-expanded="false" aria-controls="log-{index}">日志</button></td></tr>'
        f'<tr id="log-{index}"><td colspan="6"><pre>{escape(text)}</pre></td></tr></tbody>'
    )


def registered_labels(directory, config):
    """Older JUnit writers omit labels. Query the same build, without running tests."""
    result = subprocess.run(["ctest", "-C", config, "--show-only=json-v1"], cwd=directory,
                            stdout=subprocess.PIPE, check=True)
    return {test["name"]: prop["value"] for test in json.loads(result.stdout)["tests"]
            for prop in test.get("properties", []) if prop["name"] == "LABELS"}


def render(xml, config="Release", ctest_exit_code=0, read_labels=False, ci_status=None):
    if not re.fullmatch(r"[A-Za-z0-9_-]+", config):
        raise ValueError("配置名称只能包含字母、数字、下划线和连字符")
    suite = ET.parse(xml).getroot()
    if suite.tag != "testsuite":
        raise ValueError("需要单份 CTest testsuite XML")
    cases = suite.findall("testcase")
    if not cases:
        raise ValueError("XML 没有测试用例")
    registered = {}
    if read_labels and suite.find("testcase/properties/property[@name='cmake_labels']") is None:
        registered = registered_labels(xml.parent, config)
    total_time = duration(suite.get("time", "0"))
    timestamp = None
    try:
        timestamp = datetime.fromisoformat(suite.get("timestamp", "")).timestamp()
    except ValueError:
        pass
    backend = ""
    try:
        cache = (xml.parent / "CMakeCache.txt").read_text(encoding="utf-8", errors="replace")
        found = re.search(r"(?m)^EGE_RESOLVED_BACKEND:[^=]+=(\w+)$", cache)
        if found and found[1].lower() in BACKENDS:
            backend = found[1].lower()
    except FileNotFoundError:
        pass
    counts = Counter()
    labels = set()
    rows = []
    gallery = []
    for index, case in enumerate(cases, 1):
        name = case.get("name")
        if not name:
            raise ValueError("用例缺少名称")
        state = status(case)
        counts[state] += 1
        tags = registered.get(name, [])
        for prop in case.findall("properties/property"):
            if prop.get("name") == "cmake_labels":
                tags.extend(filter(None, prop.get("value", "").split(";")))
        labels.update(tags)
        link = "—"
        if state in ("passed", "failed", "error") and (name in SCENES or re.fullmatch(r"visual\.[a-z0-9_-]+", name)):
            images = pictures(case, xml, config, timestamp, backend)
            if images:
                link = f'<a href="#render-{index}" title="查看 {name} 渲染对照">查看图</a>'
                title = SCENES.get(name, "渲染场景")
                article = (
                    f'<article id="render-{index}" class="{state}"><div class="scene">'
                    f'<span class="badge">{STATUSES[state]}</span><h3>{title}</h3><code>{name}</code>'
                    f'<span class="stats"></span><a href="#case-{index}">查看日志</a></div>{images}</article>'
                )
                gallery.append((state == "passed", name.startswith("api."), index, article))
            else:
                link = '<span title="无本次运行可确认的实际图">无本轮图</span>'
        rows.append(case_row(case, state, tags, index, link))
    for attribute, observed in (("tests", len(cases)), ("failures", counts["failed"]),
                                ("errors", counts["error"])):
        if attribute in suite.attrib and int(suite.get(attribute)) != observed:
            raise ValueError("XML 摘要与用例不一致：" + attribute)
    declared_inactive = sum(int(suite.get(key, "0")) for key in ("disabled", "skipped"))
    if declared_inactive > counts["disabled"] + counts["skipped"] + counts["notrun"]:
        raise ValueError("XML 摘要中的未完成项缺少对应用例")
    metrics = [f'<div>用例总数<b class="num">{len(cases)}</b></div>']
    options = []
    for key, title in STATUSES.items():
        emphasis = key if counts[key] else "zero"
        metrics.append(f'<div>{title}<b class="num {emphasis}">{counts[key]}</b></div>')
        if counts[key]:
            options.append(f'<option value="{key}">{title}</option>')
    complete = counts["passed"] == len(cases) and not ctest_exit_code and ci_status != "failure"
    meta = [BACKENDS.get(backend), config, suite.get("timestamp", "").replace("T", " "), xml.name]
    if ci_status:
        meta.extend([os.environ.get("GITHUB_JOB"), os.environ.get("GITHUB_SHA")])
    message = f"CTest 退出码 {ctest_exit_code}" if ctest_exit_code else ""
    if ci_status == "failure":
        message = "CI 测试或必测检查未通过，详见作业日志"
    template = Template(Path(__file__).with_suffix(".html").read_text(encoding="utf-8"))
    return template.substitute(
        meta=escape(" · ".join(filter(None, meta))),
        result="本次所选用例全部通过" if complete else "存在失败或未完成项",
        duration=f"CTest 耗时 {total_time:.3f} s",
        process=f'<span class="process">{message}</span>' if message else "",
        metrics="".join(metrics),
        options="".join(options),
        labels="".join(f"<option>{escape(tag)}</option>" for tag in sorted(labels)),
        cases="\n".join(rows),
        gallery_count=len(gallery),
        gallery="\n".join(entry[-1] for entry in sorted(gallery)),
        gallery_hidden="" if gallery else "hidden",
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("xml", type=Path)
    parser.add_argument("--config", default="Release")
    parser.add_argument("--ctest-exit-code", type=int, default=0)
    parser.add_argument("--read-labels", action="store_true",
                        help="Use the current CTest build for labels omitted from JUnit")
    parser.add_argument("--ci-status", choices=("success", "failure"),
                        help="Combined result of the CTest step and required-case check")
    args = parser.parse_args()
    if args.xml.suffix.lower() != ".xml":
        parser.error("输入必须为 .xml 文件")
    output = args.xml.with_suffix(".html")
    temporary = output.with_suffix(".html.tmp")
    try:
        document = render(args.xml, args.config, args.ctest_exit_code, args.read_labels, args.ci_status)
        temporary.write_text(document, encoding="utf-8")
        temporary.replace(output)
    except (OSError, ET.ParseError, ValueError, subprocess.CalledProcessError) as error:
        for path in (temporary, output):
            try:
                path.unlink(missing_ok=True)
            except OSError:
                pass
        print("CTest HTML report error: " + str(error), file=sys.stderr)
        return 1
    print(f"HTML report: {output}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
