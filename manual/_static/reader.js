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

const rows = document.querySelectorAll(".module article tbody tr");
if (rows.length) {
  const filter = select(".module .filter-input");
  const field = filter.querySelector("input");
  const empty = select(".empty");
  const groups = document.querySelectorAll("article section section:has(table)");
  select("article > section > :is(section,table)").before(filter, empty);
  filter.hidden = false;
  field.oninput = () => {
    const term = field.value.trim().toLowerCase().replace(/\(\)$/, "");
    let total = 0;
    for (const row of rows) {
      row.hidden = !row.textContent.toLowerCase().includes(term);
      if (!row.hidden) total++;
    }
    empty.hidden = total !== 0;
    for (const group of groups) {
      group.hidden = !group.querySelector("tbody tr:not([hidden])");
      for (const link of document.querySelectorAll('aside a[href="#' + group.id + '"], .mobile-toc a[href="#' + group.id + '"]')) {
        link.hidden = group.hidden;
      }
    }
    trackSection();
  };
  empty.querySelector("button").onclick = () => {
    field.value = "";
    field.oninput();
    field.focus();
  };
}
