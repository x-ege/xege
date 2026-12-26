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
    if demo := doc.select_one("#circle-example"):
        radius = demo.select_one('input[type="range"]')["value"]
        assert radius == demo.circle["r"] == demo.output.text
        assert [token.text for token in demo.select("pre .mi")].count(radius) == 1, path

    embedded = doc.select_one("#cpp-sources")
    sources = json.loads(embedded.string) if embedded else {}
    snippets = [pre.text for pre in doc.select(".highlight-cpp pre")]
    for link in doc.select('a[download][href$=".cpp"]'):
        href = link["href"]
        source = page.parent / unquote(href)
        assert b64decode(sources[href], validate=True) == source.read_bytes(), (path, href)
        if path.startswith(("intro/", "tutorial/")):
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
