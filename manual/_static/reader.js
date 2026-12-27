// 优先在单词之间换行，复制函数名时不引入额外字符。
let apiName = select(".detail h1")?.firstChild;
while (apiName?.nodeType === Node.TEXT_NODE && apiName.data.includes("_")) {
  apiName = apiName.splitText(apiName.data.indexOf("_") + 1);
  apiName.before(document.createElement("wbr"));
}

for (const link of document.querySelectorAll("article .headerlink")) {
  link.title = "链接到此标题";
  link.setAttribute("aria-label", link.title);
  link.innerHTML = iconMarkup("link-icon");
}

for (const note of document.querySelectorAll(".admonition")) {
  note.insertAdjacentHTML("afterbegin", iconMarkup("info"));
}

// 无脚本时，下载链接留在源码上方。
for (const lessonSource of document.querySelectorAll("article p:has(+ .highlight-cpp) > a[download]:only-child")) {
  const row = lessonSource.parentElement;
  lessonSource.insertAdjacentHTML("afterbegin", iconMarkup("download"));
  row.nextElementSibling.querySelector(".toolbar button").before(lessonSource);
  if (!row.textContent.trim()) row.remove();
}

// 没有脚本时，Sphinx 生成的标题和代码仍逐段可读。
document.querySelectorAll(".code-group").forEach((group, index) => {
  const blocks = group.querySelectorAll(".literal-block-wrapper");
  const tabs = document.createElement("div");
  tabs.setAttribute("role", "group");
  tabs.setAttribute("aria-label", "选择代码");
  blocks.forEach((block, i) => {
    const label = document.createElement("label");
    const radio = document.createElement("input");
    radio.type = "radio";
    radio.name = "code-" + index;
    radio.checked = i === 0;
    block.hidden = !radio.checked;
    radio.setAttribute("aria-controls", block.id);
    radio.onchange = () => {
      for (const other of blocks) other.hidden = other !== block;
    };
    label.append(radio, block.querySelector(".caption-text").textContent);
    tabs.append(label);
  });
  group.querySelector(".toolbar").prepend(tabs);
});

const sections = [...document.querySelectorAll("aside ul a")].filter(link => link.hash);
function trackSection() {
  const visible = sections.filter(link => !link.hidden);
  const bottom = scrollY + innerHeight >= document.documentElement.scrollHeight - 1;
  const active = bottom ? visible.at(-1) : visible.findLast(link =>
    document.getElementById(decodeURIComponent(link.hash.slice(1))).getBoundingClientRect().top <= 112
  ) || visible[0];
  for (const link of sections) link.classList.toggle("active", link === active);
}
if (sections.length) {
  addEventListener("scroll", trackSection, { passive: true });
  trackSection();
  const toc = select(".mobile-toc");
  toc.onclick = event => {
    if (event.target.closest("a")) toc.open = false;
  };
}

function updateGroups(groups, selector) {
  for (const group of groups) {
    group.hidden = !group.querySelector(selector + ":not([hidden])");
    for (const link of document.querySelectorAll('aside a[href="#' + group.id + '"], .mobile-toc a[href="#' + group.id + '"]')) {
      link.hidden = group.hidden;
    }
  }
  trackSection();
}

const filter = select(":is(.module, .gallery) .filter-input");
if (filter) {
  const gallery = filter.closest(".gallery");
  const item = gallery ? "li" : "tbody tr";
  const rows = document.querySelectorAll("article " + item);
  const field = filter.querySelector("input");
  const empty = select(".empty");
  const groups = document.querySelectorAll("article section section:has(" + item + ")");
  if (gallery) {
    select("article h1").after(filter);
    select("article > section > p").after(empty);
  } else {
    select("article > section > :is(section,table)").before(filter, empty);
  }
  filter.hidden = false;
  field.oninput = () => {
    const term = field.value.trim().toLowerCase().replace(/\(\)$/, "");
    let total = 0;
    for (const row of rows) {
      const heading = gallery ? row.closest("section").querySelector("h2").textContent : "";
      row.hidden = !(heading + " " + row.textContent).toLowerCase().includes(term);
      if (!row.hidden) total++;
    }
    empty.hidden = total !== 0;
    updateGroups(groups, item);
  };
  empty.querySelector("button").onclick = () => {
    field.value = "";
    field.oninput();
    field.focus();
  };
}
