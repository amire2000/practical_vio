const courseTocIcon = `<svg viewBox="0 0 24 24" width="24" height="24" aria-hidden="true">
    <rect x="2.5" y="2.5" width="19" height="19" rx="2.5" fill="none" stroke="currentColor" stroke-width="1.8"/>
    <path d="M10 8h8m-8 4h8m-8 4h8" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round"/>
    <circle cx="7" cy="8" r="1.1" fill="currentColor"/>
    <circle cx="7" cy="12" r="1.1" fill="currentColor"/>
    <circle cx="7" cy="16" r="1.1" fill="currentColor"/>
  </svg>`;
const courseNavigationIcon = `<svg viewBox="0 0 24 24" width="24" height="24" aria-hidden="true">
  <path d="M4 4h6l2 2h8v5H4z M6 11v8h5m-5-4h5m2-2h7v4h-7zm0 5h7v4h-7z"
    fill="none" stroke="currentColor" stroke-width="1.6" stroke-linejoin="round"/>
</svg>`;

function bindSidebarToggle(article, controls, type, label, breakpoint, icon) {
  const sidebar = document.querySelector(`.md-sidebar[data-md-type="${type}"]`);
  const nav = sidebar?.querySelector("nav");
  const id = `course-sidebar-${type}`;
  if (!nav?.querySelector(type === "toc" ? "[data-md-component='toc'] a" : "a") ||
      sidebar.hidden || document.getElementById(id)) return;

  sidebar.id = id;
  const desktop = window.matchMedia(`screen and (min-width: ${breakpoint})`);
  const button = document.createElement("button");
  button.type = "button";
  button.className = `course-sidebar-toggle course-sidebar-toggle--${type}`;
  button.setAttribute("aria-controls", id);
  button.innerHTML = icon;

  function setCollapsed(collapsed) {
    sidebar.hidden = collapsed;
    button.setAttribute("aria-expanded", String(!collapsed));
    const action = `${collapsed ? "Show" : "Hide"} ${label}`;
    button.setAttribute("aria-label", action);
    button.title = action;
    if (collapsed) {
      if (!controls.isConnected) article.prepend(controls);
      controls.append(button);
    } else {
      nav.before(button);
    }
  }

  button.addEventListener("click", () => {
    setCollapsed(!sidebar.hidden);
    button.focus();
  });
  desktop.addEventListener("change", () => {
    if (!desktop.matches && sidebar.hidden) setCollapsed(false);
  });
  setCollapsed(false);
}

function bindSidebarToggles() {
  const article = document.querySelector(".md-content__inner");
  if (!article) return;

  const controls = document.createElement("div");
  controls.className = "course-sidebar-controls";
  bindSidebarToggle(article, controls, "navigation", "course navigation", "76.25em", courseNavigationIcon);
  bindSidebarToggle(article, controls, "toc", "table of contents", "60em", courseTocIcon);
}

if (typeof document$ === "undefined") bindSidebarToggles();
else document$.subscribe(bindSidebarToggles);
