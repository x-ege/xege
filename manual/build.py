"""Build the offline EGE manual and verify the published files."""

import json
from pathlib import Path
import posixpath
import shutil
from tempfile import TemporaryDirectory
from urllib.parse import unquote, urlsplit

from bs4 import BeautifulSoup
from sphinx.cmd.build import main as sphinx_build


SOURCE = Path(__file__).resolve().parent
OUTPUT = SOURCE.parent / "build" / "manual"


def check_and_index(site):
    files = {p.relative_to(site).as_posix() for p in site.rglob("*") if p.is_file()}
    anchors, links, pages = {}, {}, []
    for path in sorted(files):
        if not path.endswith(".htm"):
            continue
        doc = BeautifulSoup((site / path).read_bytes(), "html.parser", from_encoding="utf-8")
        anchors[path] = {tag["id"] for tag in doc.select("[id]")}
        links[path] = []
        references = [(tag, tag["href"]) for tag in doc.select("a[href], link[href]")]
        references.extend((tag, tag["src"]) for tag in doc.select("[src]"))
        references.extend((tag, tag["poster"]) for tag in doc.select("video[poster]"))
        for tag, href in references:
            url = urlsplit(href)
            if url.scheme in {"https", "http", "mailto"} and tag.name == "a":
                continue
            if url.scheme or url.netloc or url.path.startswith("/"):
                raise ValueError(f"{path}: 非离线资源 {url.geturl()}")
            target = posixpath.normpath(posixpath.join(posixpath.dirname(path), unquote(url.path))) if url.path else path
            links[path].append((target, unquote(url.fragment)))
        if doc.article:
            for tag in doc.article.select("a.headerlink"):
                tag.decompose()
            title = doc.article.h1.extract().get_text(strip=True)
            text = " ".join(doc.article.get_text().split())
            pages.append([path, title, text])

    index = "_static/pages.js"
    files.add(index)
    pending, visited = {"index.htm"}, set()
    while pending:
        page = pending.pop()
        visited.add(page)
        for target, fragment in links[page]:
            if target not in files or (fragment and fragment not in anchors.get(target, set())):
                raise ValueError(f"{page}: 无效链接 {target}#{fragment}")
            if target in links and target not in visited:
                pending.add(target)
    if missing := links.keys() - visited:
        raise ValueError(f"首页不可达的页面: {sorted(missing)}")
    (site / index).write_text("window.manualPages = " + json.dumps(pages, ensure_ascii=False) + ";\n", encoding="utf-8")
    return len(visited)


def main():
    OUTPUT.parent.mkdir(exist_ok=True)
    with TemporaryDirectory(dir=OUTPUT.parent) as temp:
        site = Path(temp) / "manual"
        args = ["-q", "-W", "-b", "html", "-d", f"{temp}/cache", str(SOURCE), str(site)]
        if sphinx_build(args):
            raise SystemExit(1)
        count = check_and_index(site)
        if OUTPUT.exists():
            shutil.rmtree(OUTPUT)
        site.rename(OUTPUT)
    print(f"已生成并检查 {count} 页：{OUTPUT / 'index.htm'}")


if __name__ == "__main__":
    main()
