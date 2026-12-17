window.MathJax = {
  startup: { typeset: false },
  tex: { inlineMath: [["\\(", "\\)"]], displayMath: [["\\[", "\\]"]] },
  options: { ignoreHtmlClass: ".*|", processHtmlClass: "arithmatex" },
};

document$.subscribe(() => MathJax.startup.promise.then(() => MathJax.typesetPromise()));
