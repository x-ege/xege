// 分组、标题和常用入口由 api/index.md 提供。未列在首页的函数从离线索引查找。
const groups = [...document.querySelectorAll("article > section > section")];
const filters = select(".filters");
const field = filters.querySelector("input");
const empty = select(".empty");
const categories = [];
let selected = null;

function addFilter(group, label) {
  const button = document.createElement("button");
  button.textContent = label;
  button.setAttribute("aria-pressed", String(!group));
  button.onclick = () => {
    filters.querySelector('[aria-pressed="true"]').setAttribute("aria-pressed", "false");
    button.setAttribute("aria-pressed", "true");
    selected = group;
    filterCategories();
  };
  filters.firstElementChild.append(button);
}

addFilter(null, "全部分类");
for (const group of groups) {
  addFilter(group, group.querySelector("h2").firstChild.textContent);
  for (const item of group.querySelectorAll("li")) {
    const heading = item.querySelector("a");
    const folder = heading.getAttribute("href").split("/")[0];
    const glyph = document.getElementById("cat-" + folder) ? "cat-" + folder : "grid";
    heading.insertAdjacentHTML("afterbegin", '<svg class="icon" aria-hidden="true" viewBox="0 0 24 24"><use href="#' + glyph + '"/></svg>');
    heading.insertAdjacentHTML("beforeend", '<svg class="icon" aria-hidden="true" viewBox="0 0 24 24"><use href="#diagonal"/></svg>');
    const pages = window.manualPages.filter(([path]) => path.startsWith("api/" + folder + "/") && !path.endsWith("/index.htm"));
    const featured = item.lastElementChild;
    const matches = document.createElement("p");
    matches.hidden = true;
    item.append(matches);
    categories.push({ group, item, pages, featured, matches, keywords: item.textContent.toLowerCase() });
  }
}
groups[0].before(filters);
filters.hidden = false;
select("article").classList.add("filterable");

function filterCategories() {
  const term = field.value.trim().toLowerCase().replace(/\(\)$/, "");
  let total = 0;
  for (const { group, item, pages, featured, matches, keywords } of categories) {
    const found = term ? pages.filter(([, title]) => title.toLowerCase().includes(term)) : [];
    item.hidden = (selected && selected !== group) || (!keywords.includes(term) && !found.length);
    if (item.hidden) continue;
    total++;
    matches.hidden = !found.length;
    featured.hidden = !!found.length;
    matches.replaceChildren();
    for (const [path, title] of found) {
      const a = document.createElement("a");
      a.href = new URL(path, base);
      a.textContent = title;
      matches.append(a);
    }
  }
  empty.hidden = total !== 0;
}

field.oninput = filterCategories;
empty.querySelector("button").onclick = () => {
  field.value = "";
  filters.querySelector("button").click();
  field.focus();
};
