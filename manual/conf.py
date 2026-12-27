from base64 import b64encode
from pathlib import Path
import re
from urllib.parse import quote

from sphinx import addnodes

project = "EGE 开发文档"
language = "zh_CN"
header = (Path(__file__).resolve().parents[1] / "include/ege.h").read_text(encoding="utf-8")
version = release = re.search(r'^#define EGE_VERSION\s+"([^"]+)"', header, re.M)[1]

extensions = ["myst_parser"]
myst_enable_extensions = ["colon_fence"]
myst_heading_anchors = 2
source_suffix = {".md": "markdown"}
exclude_patterns = ["README.md"]
smartquotes = False
html_theme = "basic"
html_file_suffix = ".htm"
templates_path = ["_templates"]
html_static_path = ["_static"]
html_copy_source = False
html_use_index = False
html_permalinks_icon = "#"


def add_offline_sources(app, pagename, templatename, context, doctree):
    # Chrome 在 file: 下忽略跨文件的 download 属性，嵌入本页源码及配套的小附件。
    if doctree is None:
        return
    sources = {}
    for node in doctree.findall(addnodes.download_reference):
        filename = node.get("filename", "")
        if filename.endswith((".cpp", ".png", ".jpg", ".gif", ".7z")):
            _, path = app.env.relfn2path(node["reftarget"], pagename)
            href = context["pathto"]("_downloads/" + quote(filename), resource=True)
            sources[href] = b64encode(Path(path).read_bytes()).decode("ascii")
    context["attachments"] = sources


def setup(app):
    app.connect("html-page-context", add_offline_sources)
    # 使用随手册分发的中文检索索引，避免加载 Sphinx 的搜索页及分词器。
    app.connect("builder-inited", lambda app: setattr(app.builder, "search", False))
