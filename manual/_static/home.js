const comparison = document.querySelector(".comparison");
const split = document.querySelector(".model input");
split.oninput = () => {
  comparison.style.setProperty("--split", split.value + "%");
  split.setAttribute("aria-valuetext", split.value + "%");
};

const demo = document.querySelector("#circle-example");
if (demo) {
  const slider = demo.querySelector('input[type="range"]');
  const circle = demo.querySelector("circle");
  const line = demo.querySelector("#radius");
  const leader = demo.querySelector("#leader");
  const label = demo.querySelector("#radius-label");
  const output = demo.querySelector("output");
  const radius = [...demo.querySelectorAll("pre .mi")].find(el => el.textContent === slider.defaultValue);
  slider.oninput = () => {
    circle.setAttribute("r", slider.value);
    line.setAttribute("d", "M240 135h" + slider.value);
    leader.setAttribute("d", "M" + (240 + slider.valueAsNumber) + " 135 350 80H390");
    label.textContent = "R" + slider.value;
    output.value = slider.value;
    radius.textContent = slider.value;
  };
}

// 沿深度方向逐行铺设网格，近处的曲面遮住远处的线。
const amplitude = document.querySelector(".amplitude input");
const mesh = document.querySelector(".mesh");
const peak = document.querySelector("#peak");
function drawSurface() {
  const height = Number(amplitude.value);
  const projectY = (x, y) => {
    const r = Math.hypot(x, y);
    const z = r === 0 ? height : height * Math.sin(r) / r;
    return 197 + 5.3 * x + 6.2 * y - 1.5 * z;
  };
  const rows = [];
  let previous;
  for (let y = -10; y <= 10; y += .5) {
    const row = [];
    for (let x = -10; x <= 10; x += .25) {
      row.push((300 + 16.5 * x - 9.3 * y).toFixed(1) + "," + projectY(x, y).toFixed(1));
    }
    if (previous) {
      const strip = document.createElementNS(mesh.namespaceURI, "path");
      const lines = row.map((p, i) => i % 4 ? "" : "M" + p + "L" + previous[i]).join("");
      strip.setAttribute("d", "M" + previous.join("L") + "L" + row.slice().reverse().join("L") + "Z" + lines);
      rows.push(strip);
    }
    previous = row;
  }
  mesh.replaceChildren(...rows);
  const center = projectY(0, 0);
  peak.querySelector("circle").setAttribute("cy", center);
  peak.querySelector("path").setAttribute("d", "M0 " + center + "L44 40h76");
  peak.querySelector("text").textContent = "A = " + height;
}
amplitude.oninput = drawSurface;
drawSurface();
