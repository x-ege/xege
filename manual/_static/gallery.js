// 图片和录屏都是普通链接，禁用脚本时可直接查看原文件。
const preview = select("#preview");
for (const link of document.querySelectorAll(".samples a:has(img)")) {
  const clip = link.pathname.endsWith(".mp4");
  const poster = link.querySelector("img");
  const title = link.closest("li").querySelector("strong").textContent;
  if (clip) link.insertAdjacentHTML("beforeend", iconMarkup("play"));
  link.setAttribute("aria-label", (clip ? "播放录屏，" : "放大截图，") + title);
  link.onclick = event => {
    if (event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
    event.preventDefault();
    select("#preview-title").textContent = title;
    const media = clip ? document.createElement("video") : poster.cloneNode();
    if (clip) {
      media.controls = media.muted = media.playsInline = media.autoplay = true;
      media.poster = poster.src;
      media.src = link.href;
      media.setAttribute("aria-label", poster.alt);
    }
    preview.append(media);
    preview.showModal();
  };
}
preview.onclick = event => {
  if (event.target === preview) preview.close();
};
preview.onclose = () => {
  const media = preview.querySelector("video, img");
  if (media instanceof HTMLVideoElement) media.pause();
  media.remove();
};
preview.onkeydown = event => event.stopPropagation();

for (const link of document.querySelectorAll(".samples a[download]")) {
  link.insertAdjacentHTML("afterbegin", iconMarkup("download"));
}
