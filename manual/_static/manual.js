const root = document.documentElement;
const base = new URL("../", document.currentScript.src);
const select = selector => document.querySelector(selector);
const sidebar = select("#sidebar");
const menu = select("#menu");
const finder = select("#finder");
const query = finder.querySelector("input");
const results = select("#results");
const search = select("#search");
const theme = select("#theme");

function setTheme(dark) {
  root.dataset.theme = dark ? "dark" : "light";
  theme.title = dark ? "切换到浅色" : "切换到深色";
  theme.setAttribute("aria-label", theme.title);
}

setTheme(root.dataset.theme === "dark");
theme.onclick = () => {
  setTheme(root.dataset.theme !== "dark");
  try { localStorage.setItem("ege-theme", root.dataset.theme); } catch {}
};

function toggleMenu(open) {
  sidebar.classList.toggle("open", open);
  menu.setAttribute("aria-expanded", String(open));
  menu.setAttribute("aria-label", open ? "关闭导航" : "打开导航");
  if (open) sidebar.querySelector("a").focus();
}

menu.onclick = () => toggleMenu(!sidebar.classList.contains("open"));
sidebar.onclick = () => toggleMenu(false);
const current = sidebar.querySelector("a.current");
if (current) {
  current.setAttribute("aria-current", "page");
  if (current.offsetTop > sidebar.clientHeight - 80) sidebar.scrollTop = current.offsetTop - sidebar.clientHeight / 2;
}

const sections = [...document.querySelectorAll("aside a[href^='#']")].filter(a => a.hash);
if (sections.length) {
  function trackSection() {
    const visible = sections.filter(a => document.getElementById(decodeURIComponent(a.hash.slice(1))).getBoundingClientRect().top <= 120);
    const active = visible.at(-1) || sections[0];
    for (const link of sections) link.classList.toggle("active", link === active);
  }
  addEventListener("scroll", trackSection, { passive: true });
  trackSection();
}

const sources = select("#cpp-sources");
if (location.protocol === "file:" && sources) {
  const files = JSON.parse(sources.textContent);
  for (const link of document.querySelectorAll("a[download]")) {
    const content = files[link.getAttribute("href")];
    if (content === undefined) continue;
    link.download = decodeURIComponent(link.pathname.split("/").pop());
    link.href = "data:text/plain;charset=utf-8;base64," + content;
  }
}

for (const pre of document.querySelectorAll(".highlight pre")) {
  const toolbar = document.createElement("div");
  toolbar.className = "toolbar";
  const lang = pre.closest('[class*="highlight-"]')?.className.match(/\bhighlight-([\w+-]+)/)?.[1] || "";
  toolbar.textContent = lang === "cpp" ? "C++" : lang;
  const copy = document.createElement("button");
  copy.title = "复制代码";
  copy.setAttribute("aria-label", copy.title);
  const icon = '<svg class="icon" aria-hidden="true" viewBox="0 0 24 24"><use href="#copy"/></svg>';
  copy.innerHTML = icon;
  copy.onclick = async () => {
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
  pre.before(toolbar);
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
