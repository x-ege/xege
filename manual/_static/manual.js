const base = new URL("../", document.currentScript.src);
const select = selector => document.querySelector(selector);
const sidebar = select("#sidebar");
const menu = select("#menu");
const finder = select("#finder");
const query = finder.querySelector("input");
const results = select("#results");
const search = select("#search");
const theme = select("#theme");

const options = theme.querySelectorAll("input");
for (const option of options) option.checked = option.value === preference;
theme.onchange = event => {
  preference = event.target.value;
  applyTheme();
  try { localStorage.setItem("ege-theme", preference); } catch {}
};
theme.onclick = event => {
  if (event.detail && event.target.closest("label")) {
    theme.open = false;
    theme.querySelector("summary").focus();
  }
};
function closeTheme(event) {
  if (!theme.contains(event.target)) theme.open = false;
}
document.addEventListener("pointerdown", closeTheme);
document.addEventListener("focusin", closeTheme);

function toggleMenu(open) {
  sidebar.classList.toggle("open", open);
  menu.setAttribute("aria-expanded", String(open));
  menu.setAttribute("aria-label", open ? "关闭导航" : "打开导航");
  if (open) sidebar.querySelector("a").focus();
}

menu.onclick = () => toggleMenu(!sidebar.classList.contains("open"));
document.addEventListener("focusin", event => {
  if (sidebar.classList.contains("open") && event.target !== menu && !sidebar.contains(event.target)) toggleMenu(false);
});
sidebar.onclick = event => {
  if (event.target.closest("a")) toggleMenu(false);
};
const current = sidebar.querySelector("a.current");
if (current) {
  current.setAttribute("aria-current", "page");
  if (current.offsetTop > sidebar.clientHeight - 80) sidebar.scrollTop = current.offsetTop - sidebar.clientHeight / 2;
}

const sources = select("#attachments");
if (location.protocol === "file:" && sources) {
  const files = JSON.parse(sources.textContent);
  for (const link of document.querySelectorAll("a[download]")) {
    const content = files[link.getAttribute("href")];
    if (content === undefined) continue;
    link.download = decodeURIComponent(link.pathname.split("/").pop());
    const type = link.download.endsWith(".cpp") ? "text/plain;charset=utf-8" : "application/octet-stream";
    link.href = "data:" + type + ";base64," + content;
  }
}

function iconMarkup(name) {
  return '<svg class="icon" aria-hidden="true" viewBox="0 0 24 24"><use href="#' + name + '"/></svg>';
}

for (const block of document.querySelectorAll(".code-group, .highlight:not(.code-group .highlight)")) {
  const toolbar = document.createElement("div");
  toolbar.className = "toolbar";
  const lang = block.closest('[class*="highlight-"]')?.className.match(/\bhighlight-([\w+-]+)/)?.[1] || "";
  const heading = block.parentElement.previousElementSibling;
  if (block.matches(".detail .highlight") && heading?.firstChild?.textContent === "函数签名") {
    block.classList.add("signature");
  } else {
    toolbar.textContent = lang === "cpp" ? "C++" : lang;
  }
  const copy = document.createElement("button");
  copy.title = "复制代码";
  copy.setAttribute("aria-label", copy.title);
  const icon = iconMarkup("copy");
  copy.innerHTML = icon;
  copy.onclick = async () => {
    const pre = block.querySelector("pre:not([hidden] pre)");
    try {
      await navigator.clipboard.writeText(pre.textContent);
      copy.textContent = "已复制";
    } catch {
      const range = document.createRange();
      range.selectNodeContents(pre);
      getSelection().removeAllRanges();
      getSelection().addRange(range);
      copy.textContent = "已选中，请手动复制";
    }
    setTimeout(() => { copy.innerHTML = icon; }, 1800);
  };
  toolbar.append(copy);
  block.prepend(toolbar);
}

if (navigator.platform.includes("Mac")) search.querySelector("kbd").textContent = "⌘ K";
let index = 0;
function highlight(i) {
  const links = results.children;
  if (!links.length) return;
  links[index]?.classList.remove("selected");
  index = (i + links.length) % links.length;
  links[index].classList.add("selected");
  links[index].scrollIntoView({ block: "nearest" });
}

function findPages() {
  const key = query.value.trim().toLowerCase();
  const hits = [];
  for (const [path, title, text] of window.manualPages) {
    const name = title.toLowerCase();
    const pos = text.toLowerCase().indexOf(key);
    const rank = name === key ? 0 : name.startsWith(key) ? 1 : name.includes(key) ? 2 : 3;
    if (rank === 3 && pos === -1) continue;
    if (!key && !["快速开始", "initgraph", "circle", "putimage_alphablend", "MUSIC"].includes(title)) continue;
    hits.push({ path, title, rank, pos, excerpt: text.slice(Math.max(0, pos - 16), pos + 80) });
  }
  hits.sort((a, b) => a.rank - b.rank || a.pos - b.pos);
  select("#status").textContent = !key ? "常用文档" : hits.length ? "找到 " + hits.length + " 篇文档" : "没有匹配的文档，请试试更短的关键词";
  results.replaceChildren();
  for (const hit of hits) {
    const a = document.createElement("a");
    a.href = new URL(hit.path, base);
    a.textContent = hit.title;
    const excerpt = document.createElement("small");
    excerpt.textContent = hit.excerpt;
    a.append(excerpt);
    results.append(a);
  }
  highlight(0);
}

search.onclick = () => {
  toggleMenu(false);
  theme.open = false;
  finder.showModal();
  query.select();
  findPages();
};
query.oninput = findPages;
finder.onclick = event => {
  if (event.target === finder) finder.close();
};
finder.onclose = () => search.focus();
document.addEventListener("keydown", event => {
  if (event.isComposing) return;
  if ((event.key.toLowerCase() === "k" && (event.ctrlKey || event.metaKey)) ||
      (event.key === "/" && !finder.open && event.target.tagName !== "INPUT")) {
    event.preventDefault();
    search.click();
  } else if (event.key === "Escape" && finder.open) {
    event.preventDefault();
    finder.close();
  } else if (event.key === "Escape" && theme.open) {
    theme.open = false;
    theme.querySelector("summary").focus();
  } else if (event.key === "Escape" && sidebar.classList.contains("open")) {
    toggleMenu(false);
    menu.focus();
  } else if (event.target === query) {
    if (event.key === "Enter") {
      event.preventDefault();
      results.children[index]?.click();
    } else if (event.key === "ArrowUp" || event.key === "ArrowDown") {
      event.preventDefault();
      highlight(index + (event.key === "ArrowUp" ? -1 : 1));
    }
  }
});
