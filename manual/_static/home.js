for (const model of document.querySelectorAll(".model")) {
  const comparison = model.querySelector(".comparison");
  const split = model.querySelector("input");
  split.oninput = () => {
    comparison.style.setProperty("--split", split.value + "%");
    split.setAttribute("aria-valuetext", split.value + "%");
  };
}

const radius = document.querySelector("#radius-input");
radius.oninput = () => {
  document.querySelector("#sunset-example circle").setAttribute("r", radius.value);
  document.querySelector("#sunset-example output").value = radius.value;
};

const amplitude = document.querySelector("#amplitude");
const waves = document.querySelector("#show-waves");
const sine = document.querySelector(".curves polyline");
const mesh = document.querySelector(".mesh");
const peak = document.querySelector("#peak");
function drawPlot() {
  const height = Number(amplitude.value);
  document.querySelector(".amplitude output").value = height.toFixed(1);
  if (!waves.checked) {
    // 横纵坐标每单位 44 像素，屏幕的 y 轴向下。
    const points = [];
    for (let x = -300; x <= 300; x += 2) {
      points.push(x + "," + (-44 * height * Math.sin(x / 44)).toFixed(2));
    }
    sine.setAttribute("points", points.join(" "));
    return;
  }
  // 沿深度方向逐行铺设网格，近处的曲面遮住远处的线。
  const projectY = (x, y) => {
    const r = Math.hypot(x, y);
    const z = r === 0 ? height : height * Math.sin(r) / r;
    return 197 + 5.3 * x + 6.2 * y - 60 * z;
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
document.querySelector(".plot").oninput = drawPlot;
drawPlot();
