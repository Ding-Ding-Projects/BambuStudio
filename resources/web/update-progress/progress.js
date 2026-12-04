"use strict";

const api = "https://api.github.com/repos/Ding-Ding-Projects/BambuStudio/";
const runsPath = "actions/workflows/build_all.yml/runs?branch=main&event=push&per_page=8";
const element = id => document.getElementById(id);
let previousRun;
let attempts = 0;
let timer;
const language = new URLSearchParams(globalThis.location?.search || "").get("language");
const bilingual = language === "bilingual_en_yue_HK";
function tr(en, yue) {
    return bilingual ? en + " / " + yue : language === "yue_HK" ? yue : en;
}

function describeState(value) {
    const names = {
        queued: ["Waiting", "等候中"], pending: ["Waiting", "等候中"], waiting: ["Waiting", "等候中"],
        in_progress: ["Running", "進行中"], success: ["Done", "完成"], failure: ["Failed", "失敗"],
        skipped: ["Skipped", "已略過"], cancelled: ["Cancelled", "已取消"], completed: ["Finished", "已結束"],
        timed_out: ["Timed out", "已逾時"], unknown: ["Unknown", "未能確定"]
    };
    return names[value] ? tr(...names[value]) : value;
}

for (const item of document.querySelectorAll("[data-yue]"))
    item.textContent = tr(item.textContent, item.dataset.yue);
if (language === "yue_HK") document.documentElement.lang = "yue-HK";

async function read(path, signal) {
    const response = await fetch(api + path, {credentials: "omit", cache: "no-store", signal});
    if (!response.ok) throw new Error("HTTP " + response.status);
    return response.json();
}

function duration(milliseconds) {
    return Math.max(0, Math.round(milliseconds / 60000)) + tr(" min", " 分鐘");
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
        if (!/^md3-v[0-9]+$/.test(release.tag_name)) throw new Error("Unknown release");
        let relation;
        if (run) {
            if (!/^[0-9a-f]{40}$/.test(run.head_sha)) throw new Error("Unknown source");
            relation = run.head_sha === release.target_commitish ? "identical" :
                (await read("compare/" + release.tag_name + "..." + run.head_sha + "?per_page=1", controller.signal)).status;
        }
        if (!run || relation === "identical" || relation === "behind") {
            setState(tr("No newer main-branch release build is in progress.", "目前冇更新嘅主分支發佈版本喺度建置。"));
            const offer = element("offer");
            offer.href = "https://github.com/Ding-Ding-Projects/BambuStudio/releases/latest";
            offer.textContent = tr("View published update", "查看已發佈更新") + " " + release.tag_name;
            offer.hidden = false;
            return;
        }
        if (relation !== "ahead") throw new Error("Unconfirmed build history");
        const jobs = await read("actions/runs/" + run.id + "/attempts/" + run.run_attempt + "/jobs?per_page=100", controller.signal);
        const started = Date.parse(run.run_started_at || run.created_at);
        const end = run.status === "completed" ? Date.parse(run.updated_at) : Date.now();
        const elapsed = end - started;
        const durations = older.filter(item => item.conclusion === "success")
            .map(item => Date.parse(item.updated_at) - Date.parse(item.run_started_at))
            .filter(value => Number.isFinite(value) && value > 0).sort((a,b) => a-b);
        const estimate = durations.length ? duration(durations[Math.floor(durations.length / 2)] - elapsed) : tr("unavailable", "暫時未有");
        element("build").textContent = tr("Build", "建置") + " #" + run.run_number + " · " + tr("attempt", "嘗試") + " " + run.run_attempt;
        element("timing").textContent = tr("Started", "開始時間") + " " + new Date(started).toISOString().replace("T"," ").replace(".000Z"," UTC") +
            " · " + tr("elapsed", "已用時間") + " " + duration(elapsed) + (run.status === "completed" ? "" : " · " + tr("estimated time left", "預計剩餘時間") + " " + estimate);
        element("change").textContent = run.head_commit?.message || tr("Change description unavailable.", "暫時未有變更說明。");
        const rows = [];
        let lastTransition = started;
        for (const job of jobs.jobs) {
            for (const stage of [job, ...(job.steps || [])]) {
                for (const stamp of [stage.started_at, stage.completed_at]) {
                    const timestamp = Date.parse(stamp);
                    if (Number.isFinite(timestamp)) lastTransition = Math.max(lastTransition, timestamp);
                }
                const row = document.createElement("li");
                row.textContent = (stage === job ? "" : job.name + " / ") + stage.name + " · " +
                    describeState(stage.conclusion || stage.status || "unknown");
                rows.push(row);
            }
        }
        element("stages").replaceChildren(...rows);
        element("details").hidden = false;
        const replaced = previousRun && previousRun !== run.id;
        previousRun = run.id;
        const summary = run.status === "completed" ? tr("Build finished", "建置已結束") + " · " +
            describeState(run.conclusion || "unknown") : describeState(run.status);
        const stalled = run.status !== "completed" && Date.now() - lastTransition >= 30 * 60000;
        const status = [replaced ? tr("A newer build replaced the previous build.", "較新建置取代咗上一次建置。") : "",
            summary, stalled ? tr("No stage change reported for", "未有階段更新，已經過咗") +
                " " + duration(Date.now() - lastTransition) : ""].filter(Boolean).join(" · ");
        setState(status);
    } catch (error) {
        element("details").hidden = true;
        element("offer").hidden = true;
        setState(navigator.onLine ? tr("Build progress unavailable. Refresh to retry.", "暫時未能取得建置進度，可重新整理。") : tr("Offline. Build progress unavailable.", "目前離線，未能取得建置進度。"));
    } finally {
        clearTimeout(timeout);
        button.disabled = false;
        if (++attempts < 12 && !document.hidden) timer = setTimeout(refresh, 60000);
    }
}

element("refresh").addEventListener("click", () => { attempts = 0; refresh(); });
refresh();
