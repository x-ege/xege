const demo = document.querySelector("#circle-example");
if (demo) {
  const slider = demo.querySelector('input[type="range"]');
  const circle = demo.querySelector("circle");
  const output = demo.querySelector("output");
  const radius = [...demo.querySelectorAll("pre .mi")].find(el => el.textContent === slider.defaultValue);
  slider.oninput = () => {
    circle.setAttribute("r", slider.value);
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
  const point = (u, v) => {
    const wave = Math.cos((u - .56) * 6.5) * Math.cos((v - .25) * 5.6);
    const z = 54 + height * (wave + .4);
    return [256 + 300 * u - 200 * v, 151 + 94 * u + 116 * v - z];
  };
  const guides = [[0, 1], [1, 1], [1, 0]].map(([u, v]) => "M" + point(u, v) + "V" + (151 + 94*u + 116*v));
  document.querySelector("#guides").setAttribute("d", guides.join(""));
  const rows = [];
  let previous;
  for (let j = 0; j <= 36; j++) {
    const row = Array.from({length: 45}, (_, i) => point(i / 44, j / 36).map(v => v.toFixed(1)).join(","));
    if (previous) {
      const strip = document.createElementNS(mesh.namespaceURI, "path");
      const lines = row.map((p, i) => "M" + p + "L" + previous[i]).join("");
      strip.setAttribute("d", "M" + previous.join("L") + "L" + row.slice().reverse().join("L") + "Z" + lines);
      rows.push(strip);
    }
    previous = row;
  }
  mesh.replaceChildren(...rows);
  peak.setAttribute("transform", "translate(" + point(.56, .25) + ")");
  peak.querySelector("text").textContent = "A = " + height;
}
amplitude.oninput = drawSurface;
drawSurface();
