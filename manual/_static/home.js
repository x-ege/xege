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
