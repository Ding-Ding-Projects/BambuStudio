"use strict";

const api = "https://api.github.com/repos/Ding-Ding-Projects/BambuStudio/";
const runsPath = "actions/workflows/build_all.yml/runs?branch=main&event=push&per_page=8";
const element = id => document.getElementById(id);
let previousRun;
let attempts = 0;
let timer;

async function read(path, signal) {
    const response = await fetch(api + path, {credentials: "omit", cache: "no-store", signal});
    if (!response.ok) throw new Error("HTTP " + response.status);
    return response.json();
}

function duration(milliseconds) {
    return Math.max(0, Math.round(milliseconds / 60000)) + " min";
}

function setState(message) {
    if (element("state").textContent !== message) element("state").textContent = message;
}

async function refresh() {
    clearTimeout(timer);
    const button = element("refresh");
    if (button.disabled) return;
    button.disabled = true;
    const controller = new AbortController();
    const timeout = setTimeout(() => controller.abort(), 15000);
    try {
        const [history, release] = await Promise.all([
            read(runsPath, controller.signal), read("releases/latest", controller.signal)
        ]);
        const [run, ...older] = history.workflow_runs;
        element("details").hidden = true;
        element("offer").hidden = true;
        if (!run || run.head_sha === release.target_commitish ||
            (run.status === "completed" && Date.parse(run.updated_at) <= Date.parse(release.published_at))) {
            setState("No newer main-branch release build is in progress.");
            const offer = element("offer");
            offer.href = "https://github.com/Ding-Ding-Projects/BambuStudio/releases/latest";
            offer.textContent = "View published update " + release.tag_name;
            offer.hidden = false;
            return;
        }
        const jobs = await read("actions/runs/" + run.id + "/attempts/" + run.run_attempt + "/jobs?per_page=100", controller.signal);
        const started = Date.parse(run.run_started_at || run.created_at);
        const end = run.status === "completed" ? Date.parse(run.updated_at) : Date.now();
        const elapsed = end - started;
        const durations = older.filter(item => item.conclusion === "success")
            .map(item => Date.parse(item.updated_at) - Date.parse(item.run_started_at))
            .filter(value => Number.isFinite(value) && value > 0).sort((a,b) => a-b);
        const estimate = durations.length ? duration(durations[Math.floor(durations.length / 2)] - elapsed) : "unavailable";
        element("build").textContent = "Build #" + run.run_number + " · attempt " + run.run_attempt;
        element("timing").textContent = "Started " + new Date(started).toISOString().replace("T"," ").replace(".000Z"," UTC") +
            " · elapsed " + duration(elapsed) + (run.status === "completed" ? "" : " · estimated time left " + estimate);
        element("change").textContent = run.head_commit?.message || "Change description unavailable.";
        const rows = [];
        for (const job of jobs.jobs) {
            for (const stage of [job, ...(job.steps || [])]) {
                const row = document.createElement("li");
                row.textContent = (stage === job ? "" : job.name + " / ") + stage.name + " · " +
                    (stage.conclusion || stage.status || "unknown").replaceAll("_"," ");
                rows.push(row);
            }
        }
        element("stages").replaceChildren(...rows);
        element("details").hidden = false;
        const replaced = previousRun && previousRun !== run.id;
        previousRun = run.id;
        setState((replaced ? "A newer build replaced the previous build. " : "") +
            (run.status === "completed" ? "Build finished: " + run.conclusion + ". No subsequent release was found." :
            "Build " + run.status.replaceAll("_"," ") + ".") + " Updated " + new Date().toISOString().slice(11,19) + " UTC.");
    } catch (error) {
        element("details").hidden = true;
        element("offer").hidden = true;
        setState(navigator.onLine ? "Build progress unavailable. Refresh to retry." : "Offline. Build progress unavailable.");
    } finally {
        clearTimeout(timeout);
        button.disabled = false;
        if (++attempts < 12 && !document.hidden) timer = setTimeout(refresh, 60000);
    }
}

element("refresh").addEventListener("click", () => { attempts = 0; refresh(); });
refresh();
