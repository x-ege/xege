"""Check the generated manual against the legacy paths and public C++ headers."""

from base64 import b64decode
import json
import os
from pathlib import Path
import re
import subprocess
from urllib.parse import unquote

from bs4 import BeautifulSoup


root = Path(__file__).resolve().parents[1]
site = root / "build/manual"
old = root / "man"
pages = {p.relative_to(site).as_posix() for p in site.rglob("*.htm")}
legacy = {p.relative_to(old).as_posix() for p in old.rglob("*.htm")}
assert "index.htm" in legacy and legacy <= pages, sorted(legacy - pages)
assert not any(p.suffix in {".md", ".py", ".rst"} for p in site.rglob("*"))

examples = {}
for path in sorted(pages):
    page = site / path
    doc = BeautifulSoup(page.read_text(encoding="utf-8"), "html.parser")
    if path == "index.htm":
        ids = [el["id"] for el in doc.select("[id]")]
        assert len(ids) == len(set(ids)), "首页存在重复的 HTML 或 SVG 标识"
        lessons = [
            ("drawing", "sunset"), ("game", None), ("image", "filters"),
            ("rendering", "cornell"), ("function", "functions"),
        ]
        for lesson, (category, name) in zip(doc.select(".lesson"), lessons, strict=True):
            links = lesson.select(".actions a")
            assert links[0]["href"] == f"demo/index.htm#{category}-examples", lesson.h2.text
            if name is None:
                assert len(links) == 1 and lesson.select_one(".games + figcaption")
                assert not lesson.select_one("figcaption a")
                continue
            assert len(links) == 2 and links[1].text == "示例代码", lesson.h2.text
            code_page = links[1]["href"]
            assert code_page == f"demo/{name}.htm", code_page
            example = BeautifulSoup((site / code_page).read_text(encoding="utf-8"), "html.parser")
            assert example.select_one(f'article a[download][href$="/{name}.cpp"]'), code_page
            assert example.select_one(f'article .illustrated img[src$="/{name}.webp"]'), code_page
            if name == "filters":
                assert example.select_one('article a[download][href$="/lorikeet.jpg"]'), code_page
            if name == "sunset":
                assert lesson.select_one(".call").text in example.pre.text, code_page
        demo = doc.select_one("#sunset-example")
        assert demo, "首页缺少落日与山示例"
        radius = demo.select_one('input[type="range"]')["value"]
        assert radius == demo.circle["r"] == demo.output.text
        assert not demo.select_one("details, pre"), "首页的完整代码应在示例页展示"
        screenshots = doc.select(".games img")
        assert len(screenshots) == 4 and all(img.get("width") and img.get("height") for img in screenshots), (
            "游戏拼图的四张截图都需标注尺寸，避免裁切区域内的图片加载前高度为零"
        )
    for video in doc.select("video"):
        assert video.has_attr("controls") and video.get("aria-label"), path
        assert video.get("src") and video.get("poster"), path
    gallery = path in ("demo/index.htm", "netfriendsdemo/index.htm")
    if gallery:
        samples = doc.select(".samples li")
        assert samples, path
        for sample in samples:
            parts = sample.find_all("p", recursive=False)
            assert len(parts) == 4 and parts[1].strong, (path, sample.text)
            link, source = parts[0].a, parts[-1].select_one('a[download][href$=".cpp"]')
            assert link and link.img and link.img.get("alt", "").strip() and source, (path, sample.text)
            poster = Path(link.img["src"])
            assert Path(link["href"]) in (poster, poster.with_suffix(".mp4")), (path, poster)
            assert poster.stem == Path(source["href"]).stem, (path, poster)
    for panel in doc.select("article .example-output"):
        media = panel.find(["img", "video"])
        source = panel.find_next_sibling().select_one('a[download][href$=".cpp"]')
        assert media and panel.strong and source, (path, "示例需要运行画面、标题和源码")
        assert media.get("alt") or media.get("aria-label"), path
        assert Path(media["src"]).stem == Path(source["href"]).stem, path
        if media.name == "video":
            assert Path(media["poster"]) == Path(media["src"]).with_suffix(".webp"), path
    for panel in doc.select("article .illustrated"):
        parts = panel.find_all(recursive=False)
        assert [part.name for part in parts] == ["p", "p", "p"], (path, "按说明、配图、补充段落排列")
        image = parts[1].find("img", recursive=False)
        assert image and image.get("alt", "").strip(), (path, "插图需要替代文字")
    if path == "tutorial/index.htm":
        lessons = [a["href"] for a in doc.select("article .toctree-wrapper a")]
        assert lessons and lessons == [a["href"] for a in doc.select("#sidebar .toctree-l2 > a")], path
    if re.fullmatch(r"tutorial/\d+\.htm", path):
        assert doc.select_one(".illustrated") and doc.select_one("article a[download]"), path

    if path == "api/index.htm":
        cards = doc.select("article section section li")
        for card in cards:
            parts = card.find_all("p", recursive=False)
            assert len(parts) == 3 and parts[0].a and parts[2].a, (path, card.text)
        assert cards and sorted(card.a["href"] for card in cards) == sorted(
            a["href"] for a in doc.select("#sidebar .toctree-l2 > a")
        ), "API 分类入口与 toctree 不一致"
    groups = doc.select(".code-group")
    for group in groups:
        blocks = group.find_all(recursive=False)
        assert len(blocks) >= 2, (path, "代码组至少需要两段代码")
        for block in blocks:
            assert "literal-block-wrapper" in block.get("class", []) and block.get("id"), path
            assert block.select_one(".caption-text") and block.pre, (path, "代码组中每段代码都需要标题")

    embedded = doc.select_one("#attachments")
    sources = json.loads(embedded.string) if embedded else {}
    snippets = [pre.text for pre in doc.select(".highlight-cpp pre")]
    for link in doc.select("a[download]"):
        href = link["href"]
        source = page.parent / unquote(href)
        assert b64decode(sources[href], validate=True) == source.read_bytes(), (path, href)
        if source.suffix == ".cpp" and not gallery:
            assert source.read_text(encoding="utf-8") in snippets, (path, href)
    for code in snippets:
        if re.search(r"\bint\s+main\s*\(", code):
            examples[code] = path
for source in site.rglob("*.cpp"):
    examples[source.read_text(encoding="utf-8")] = source.name

assert examples
for code, name in examples.items():
    subprocess.run(
        [os.getenv("CXX", "c++"), "-std=c++17", "-fsyntax-only", "-I", root / "include", "-x", "c++", "-"],
        input=f'#line 1 "{name}"\n{code}', text=True, encoding="utf-8", check=True,
    )
print(f"已核对 {len(legacy)} 个旧页面路径，{len(examples)} 个完整示例通过 C++ 语法检查。")
