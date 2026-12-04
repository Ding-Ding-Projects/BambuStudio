import "./styles/app.css";
import "./styles/json-editor.css";
import "./pages/generate";
import "./pages/jsonEditor";
import { pageById, pages } from "./pages/registry";
import { openTab, reconcileTabs } from "./ui/tabs";
import { openPalette } from "./ui/palette";
import { settings } from "./lib/store";
import { label, htmlLang } from "./lib/i18n";

const nav = document.querySelector("nav")!;
const main = document.querySelector("main")!;
const commands = document.querySelector<HTMLButtonElement>("#commands")!;
commands.onclick = openPalette;
document.addEventListener("keydown", event => {
    if ((event.ctrlKey || event.metaKey) && event.shiftKey && event.key.toLowerCase() === "f") {
        event.preventDefault();
        openPalette();
    }
});
const language = document.querySelector("select")!;
reconcileTabs();
function render() {
    const page = pageById(settings.get().activeTab) ?? pages[0];
    document.documentElement.lang = htmlLang();
    nav.replaceChildren(...pages.map(p => {
        const button = document.createElement("button");
        button.type = "button";
        button.append(label(p.labelKey));
        button.setAttribute("aria-current", String(p === page));
        button.onclick = () => openTab(p.id);
        return button;
    }));
    language.value = settings.get().language;
    main.replaceChildren(page.render({ rerender: render, go: openTab }));
}
language.onchange = () => settings.set({ language: language.value as "en" | "yue" | "both" });
settings.subscribe((s, keys) => {
    if (keys.includes("activeTab") || keys.includes("language")) render();
});
render();
