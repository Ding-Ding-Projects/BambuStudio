#include "RemotePackPlan.hpp"

#include "../VirtualDisks/DiskPlan.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <sstream>

namespace Slic3r { namespace GUI { namespace RemoteQuickPack {

namespace {

std::string lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    return s;
}

std::string trim(const std::string &s)
{
    const auto b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos) return std::string();
    const auto e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

void replace_all(std::string &text, const std::string &from, const std::string &to)
{
    for (std::size_t at = text.find(from); at != std::string::npos; at = text.find(from, at + to.size())) text.replace(at, from.size(), to);
}

std::uint64_t ceil_div(std::uint64_t a, std::uint64_t b) { return b == 0 ? 0 : (a + b - 1) / b; }

} // namespace

// ---------------------------------------------------------------- sizes and limits

std::uint64_t encrypted_size(std::uint64_t plain, std::uint32_t chunk)
{
    const std::uint64_t records = std::max<std::uint64_t>(1, ceil_div(plain, chunk));
    return kHeaderBytes + plain + records * kRecordExtra;
}

std::uint64_t zip_size(std::uint64_t bytes, std::uint64_t files)
{
    // Local header, central entry and Zip64 fields with a typical path, per file.
    return bytes + files * 200 + 64 * 1024;
}

int part_count(std::uint64_t bytes, std::uint64_t part_bytes) { return int(std::max<std::uint64_t>(1, ceil_div(bytes, part_bytes))); }

std::vector<std::pair<std::uint64_t, std::uint64_t>> part_ranges(std::uint64_t total, std::uint64_t part_bytes)
{
    std::vector<std::pair<std::uint64_t, std::uint64_t>> out;
    for (std::uint64_t at = 0; at < total; at += part_bytes) out.push_back({at, std::min(part_bytes, total - at)});
    if (out.empty()) out.push_back({0, 0});
    return out;
}

Need estimate(std::uint64_t source_bytes, std::uint64_t source_files, std::uint64_t vhdx_bytes)
{
    Need n;
    n.source_bytes = source_bytes;
    n.source_files = source_files;
    n.zip          = zip_size(source_bytes, source_files);
    n.input        = encrypted_size(n.zip);
    n.vhdx         = vhdx_bytes;
    n.output       = encrypted_size(vhdx_bytes);
    n.parts_in     = part_count(n.input);
    n.parts_out    = part_count(n.output);
    // On the runner: parts and the decrypted zip, then the zip and the files,
    // then the files and the disk, then the disk and its encrypted parts.
    n.runner_peak = std::max({n.input + n.zip, n.zip + source_bytes, source_bytes + n.vhdx, n.vhdx + n.output}) + kGiB;
    // Here: the zip and its encrypted parts, later the downloaded parts.
    n.local_peak = std::max(n.zip + n.input, n.output) + 256 * kMiB;
    // Rough rates on a hosted runner, in MB a second.
    const double mb      = 1000.0 * 1000.0;
    const double seconds = n.input / (150 * mb) + n.zip / (200 * mb) + source_bytes / (200 * mb) + source_bytes / (100 * mb) +
                           2.0 * source_bytes / (150 * mb) + n.vhdx / (200 * mb) + n.output / (60 * mb) + 120;
    n.minutes = int(seconds / 60.0 + 0.999);
    return n;
}

std::string gb(std::uint64_t bytes)
{
    char buf[64];
    if (bytes >= kGiB)
        std::snprintf(buf, sizeof buf, "%.1f GB", double(bytes) / double(kGiB));
    else
        std::snprintf(buf, sizeof buf, "%llu MB", (unsigned long long) ceil_div(bytes, kMiB));
    return buf;
}

std::vector<LimitCheck> check_limits(const Need &need, std::uint64_t work_free, std::uint64_t target_free, std::uint64_t part_bytes)
{
    std::vector<LimitCheck> out;
    out.push_back({"Free space on the runner's work drive", gb(kRunnerMinimumFree) + " guaranteed, measured again before it starts", gb(need.runner_peak),
                   need.runner_peak <= kRunnerMinimumFree});
    out.push_back({"Time on the runner", std::to_string(kJobMinutes / 60) + " hours a job", "about " + std::to_string(need.minutes) + " minutes",
                   need.minutes <= kPlanMinutes});
    out.push_back({"Largest release file", gb(kReleaseLimit), gb(part_bytes) + " parts", part_bytes < kReleaseLimit});
    out.push_back({"Free space for the work folder on this computer", gb(work_free), gb(need.local_peak), need.local_peak <= work_free});
    out.push_back({"Free space beside the folder for the new disk", gb(target_free), gb(need.vhdx), need.vhdx <= target_free});
    return out;
}

std::string refusal(const std::vector<LimitCheck> &checks)
{
    std::string out;
    for (const LimitCheck &c : checks)
        if (!c.ok) out += (out.empty() ? "" : "\n") + c.limit + ": this job needs " + c.need + ", and there is " + c.have + ".";
    return out;
}

// ---------------------------------------------------------------- names

std::string hex(const std::uint8_t *bytes, std::size_t count)
{
    static const char digits[] = "0123456789abcdef";
    std::string       out;
    for (std::size_t i = 0; i < count; ++i) {
        out += digits[bytes[i] >> 4];
        out += digits[bytes[i] & 15];
    }
    return out;
}

std::string job_id(const std::array<std::uint8_t, 16> &random) { return hex(random.data(), random.size()); }
std::string repo_name(const std::array<std::uint8_t, 6> &random) { return "pack-job-" + hex(random.data(), random.size()); }
std::string repo_description() { return "Temporary packing job. Holds encrypted data only and is deleted when the job ends."; }

std::string part_name(int index)
{
    char buf[32];
    std::snprintf(buf, sizeof buf, "part.%03d", index);
    return buf;
}

bool neutral(const std::string &text, const std::vector<std::string> &private_words)
{
    const std::string t = lower(text);
    for (const std::string &w : private_words) {
        const std::string l = lower(trim(w));
        if (l.size() >= 3 && t.find(l) != std::string::npos) return false;
    }
    return true;
}

// ---------------------------------------------------------------- parts

std::string manifest_json(const Manifest &m)
{
    nlohmann::json j;
    j["format"] = m.format;
    j["total"]  = m.total;
    j["sha256"] = m.sha256;
    j["parts"]  = nlohmann::json::array();
    for (const Part &p : m.parts) j["parts"].push_back({{"name", p.name}, {"size", p.size}, {"sha256", p.sha256}});
    return j.dump(1);
}

bool parse_manifest(const std::string &json, Manifest &m, std::string &error)
{
    const nlohmann::json j = nlohmann::json::parse(json, nullptr, false);
    if (j.is_discarded() || !j.is_object()) {
        error = "The manifest is not JSON.";
        return false;
    }
    Manifest out;
    out.format = j.value("format", std::string());
    out.total  = j.value("total", std::uint64_t(0));
    out.sha256 = lower(j.value("sha256", std::string()));
    if (out.format != "PKGCM01") {
        error = "The manifest is not for PKGCM01 data.";
        return false;
    }
    std::uint64_t sum = 0;
    for (const auto &p : j.value("parts", nlohmann::json::array())) {
        if (!p.is_object()) continue;
        Part part{p.value("name", std::string()), p.value("size", std::uint64_t(0)), lower(p.value("sha256", std::string()))};
        if (part.name != part_name(int(out.parts.size()) + 1) && part.name.rfind("result.", 0) != 0) {
            error = "The manifest lists a part with an unexpected name.";
            return false;
        }
        if (part.size > kReleaseLimit || part.sha256.size() != 64) {
            error = "The manifest lists a part that is too large or has no SHA-256.";
            return false;
        }
        sum += part.size;
        out.parts.push_back(part);
    }
    if (out.parts.empty() || sum != out.total) {
        error = "The manifest's parts do not add up to its total.";
        return false;
    }
    m = out;
    return true;
}

std::string check_parts(const Manifest &expected, const std::vector<Part> &found)
{
    const std::size_t n = expected.parts.size();
    for (std::size_t i = 0; i < found.size(); ++i) {
        const auto it = std::find_if(expected.parts.begin(), expected.parts.end(), [&](const Part &p) { return p.name == found[i].name; });
        if (it == expected.parts.end()) return found[i].name + " is not in the manifest.";
        if (std::size_t(it - expected.parts.begin()) != i) return "The parts are out of order at " + found[i].name + ".";
    }
    for (std::size_t i = 0; i < n; ++i) {
        const Part &e = expected.parts[i];
        if (i >= found.size()) return e.name + " is missing.";
        const Part &f = found[i];
        if (f.size < e.size) return e.name + " is short: " + std::to_string(f.size) + " of " + std::to_string(e.size) + " bytes.";
        if (f.size > e.size) return e.name + " is longer than the manifest says.";
        if (lower(f.sha256) != e.sha256) return e.name + " does not match its SHA-256.";
    }
    return std::string();
}

std::string check_sizes(const Manifest &expected, const std::vector<Part> &listed)
{
    for (const Part &e : expected.parts) {
        const auto it = std::find_if(listed.begin(), listed.end(), [&](const Part &p) { return p.name == e.name; });
        if (it == listed.end()) return e.name + " is missing.";
        if (it->size != e.size) return e.name + " is " + std::to_string(it->size) + " bytes, not " + std::to_string(e.size) + ".";
    }
    return std::string();
}

// ---------------------------------------------------------------- the job

namespace {
struct StageInfo
{
    Stage       stage;
    const char *id;
    const char *name;
};
const StageInfo kStages[] = {
    {Stage::Planned, "planned", "Planned"},          {Stage::Zip, "zip", "Zipping"},
    {Stage::Encrypt, "encrypt", "Encrypting"},       {Stage::CreateRepo, "create-repo", "Creating the temporary repository"},
    {Stage::Upload, "upload", "Uploading"},          {Stage::Run, "run", "Packing on the runner"},
    {Stage::Download, "download", "Downloading"},    {Stage::Decrypt, "decrypt", "Decrypting"},
    {Stage::Check, "check", "Checking the disk"},    {Stage::Place, "place", "Placing the disk"},
    {Stage::CleanUp, "clean-up", "Cleaning up"},     {Stage::Done, "done", "Done"},
    {Stage::Failed, "failed", "Stopped"},            {Stage::Cancelled, "cancelled", "Cancelled"},
};
} // namespace

const char *stage_id(Stage s)
{
    for (const StageInfo &i : kStages)
        if (i.stage == s) return i.id;
    return "planned";
}

Stage parse_stage(const std::string &id)
{
    for (const StageInfo &i : kStages)
        if (id == i.id) return i.stage;
    return Stage::Planned;
}

const char *stage_name(Stage s)
{
    for (const StageInfo &i : kStages)
        if (i.stage == s) return i.name;
    return "";
}

bool stage_ended(Stage s) { return s == Stage::Done || s == Stage::Failed || s == Stage::Cancelled; }

std::string jobs_json(const std::vector<Job> &jobs)
{
    nlohmann::json j;
    j["version"] = 1;
    j["jobs"]    = nlohmann::json::array();
    for (const Job &x : jobs)
        j["jobs"].push_back({{"id", x.id},
                             {"owner", x.owner},
                             {"repo", x.repo},
                             {"source", x.source},
                             {"target", x.target},
                             {"work", x.work},
                             {"source_bytes", x.source_bytes},
                             {"source_files", x.source_files},
                             {"vhdx_bytes", x.vhdx_bytes},
                             {"stage", stage_id(x.stage)},
                             {"reached", stage_id(x.reached)},
                             {"repo_created", x.repo_created},
                             {"repo_deleted", x.repo_deleted},
                             {"run_id", x.run_id},
                             {"message", x.message},
                             {"started", x.started}});
    return j.dump(1);
}

bool parse_jobs(const std::string &json, std::vector<Job> &jobs)
{
    const nlohmann::json j = nlohmann::json::parse(json, nullptr, false);
    if (j.is_discarded() || !j.is_object()) return false;
    std::vector<Job> out;
    for (const auto &x : j.value("jobs", nlohmann::json::array())) {
        if (!x.is_object()) continue;
        Job job;
        job.id           = x.value("id", std::string());
        job.owner        = x.value("owner", std::string());
        job.repo         = x.value("repo", std::string());
        job.source       = x.value("source", std::string());
        job.target       = x.value("target", std::string());
        job.work         = x.value("work", std::string());
        job.source_bytes = x.value("source_bytes", std::uint64_t(0));
        job.source_files = x.value("source_files", std::uint64_t(0));
        job.vhdx_bytes   = x.value("vhdx_bytes", std::uint64_t(0));
        job.stage        = parse_stage(x.value("stage", std::string()));
        job.reached      = parse_stage(x.value("reached", std::string()));
        job.repo_created = x.value("repo_created", false);
        job.repo_deleted = x.value("repo_deleted", false);
        job.run_id       = x.value("run_id", 0ll);
        job.message      = x.value("message", std::string());
        job.started      = x.value("started", 0ll);
        if (job.id.size() == 32) out.push_back(job);
    }
    jobs = std::move(out);
    return true;
}

std::vector<const Job *> open_jobs(const std::vector<Job> &jobs)
{
    std::vector<const Job *> out;
    for (const Job &j : jobs)
        if (!stage_ended(j.stage) || (j.repo_created && !j.repo_deleted)) out.push_back(&j);
    return out;
}

bool may_delete(const std::vector<Job> &jobs, const std::string &repo)
{
    return !repo.empty() && std::any_of(jobs.begin(), jobs.end(), [&](const Job &j) { return j.repo_created && lower(j.repo) == lower(repo); });
}

// ---------------------------------------------------------------- gh

const std::vector<std::string> &needed_scopes()
{
    static const std::vector<std::string> s = {"repo", "workflow", "delete_repo"};
    return s;
}

Argv gh_version() { return {"gh", "--version"}; }
Argv gh_user() { return {"gh", "api", "-i", "user"}; }
Argv gh_login() { return {"gh", "auth", "login", "--hostname", "github.com", "--git-protocol", "https", "--web", "--scopes", "repo,workflow,delete_repo"}; }
Argv gh_refresh(const std::vector<std::string> &missing)
{
    std::string scopes;
    for (const std::string &s : missing) scopes += (scopes.empty() ? "" : ",") + s;
    return {"gh", "auth", "refresh", "--hostname", "github.com", "--scopes", scopes};
}
Argv gh_logout() { return {"gh", "auth", "logout", "--hostname", "github.com"}; }
Argv gh_create_repo(const std::string &repo)
{
    return {"gh", "repo", "create", repo, "--public", "--description", repo_description(), "--disable-wiki", "--disable-issues"};
}
Argv gh_put_file(const std::string &repo, const std::string &path, const std::string &base64)
{
    return {"gh", "api", "-X", "PUT", "repos/" + repo + "/contents/" + path, "-f", "message=Add " + path, "-f", "content=" + base64};
}
Argv gh_set_secret(const std::string &repo) { return {"gh", "secret", "set", "PACK_PASSWORD", "--repo", repo}; }
Argv gh_create_release(const std::string &repo, const std::string &tag)
{
    return {"gh", "release", "create", tag, "--repo", repo, "--title", tag, "--notes", "Encrypted parts of a temporary packing job."};
}
Argv gh_upload(const std::string &repo, const std::string &tag, const std::string &file) { return {"gh", "release", "upload", tag, file, "--repo", repo, "--clobber"}; }
Argv gh_list_assets(const std::string &repo, const std::string &tag)
{
    return {"gh", "api", "repos/" + repo + "/releases/tags/" + tag, "--jq", ".assets[] | [.name, .size] | @tsv"};
}
Argv gh_download(const std::string &repo, const std::string &tag, const std::string &name, const std::string &folder)
{
    return {"gh", "release", "download", tag, "--repo", repo, "--pattern", name, "--dir", folder, "--clobber"};
}
Argv gh_dispatch(const std::string &repo) { return {"gh", "workflow", "run", "pack.yml", "--repo", repo}; }
Argv gh_runs(const std::string &repo) { return {"gh", "run", "list", "--repo", repo, "--workflow", "pack.yml", "--json", "databaseId,status,conclusion", "--limit", "1"}; }
Argv gh_run(const std::string &repo, long long run_id) { return {"gh", "run", "view", std::to_string(run_id), "--repo", repo, "--json", "status,conclusion,jobs"}; }
Argv gh_cancel_run(const std::string &repo, long long run_id) { return {"gh", "run", "cancel", std::to_string(run_id), "--repo", repo}; }
Argv gh_delete_repo(const std::string &repo) { return {"gh", "repo", "delete", repo, "--yes"}; }
Argv gh_repo_exists(const std::string &repo) { return {"gh", "api", "repos/" + repo, "--jq", ".full_name"}; }
std::string delete_page(const std::string &repo) { return "https://github.com/" + repo + "/settings#danger-zone"; }

std::string device_code(const std::string &output)
{
    const std::size_t at = output.find("one-time code:");
    if (at == std::string::npos) return std::string();
    std::size_t i = at + 14;
    while (i < output.size() && output[i] == ' ') ++i;
    std::string code;
    while (i < output.size() && (std::isalnum((unsigned char) output[i]) || output[i] == '-')) code += output[i++];
    return code.size() == 9 && code[4] == '-' ? code : std::string();
}

std::vector<std::string> scopes_from_headers(const std::string &headers)
{
    std::vector<std::string> out;
    std::istringstream       lines(headers);
    std::string              line;
    while (std::getline(lines, line)) {
        const std::string l = lower(line);
        if (l.rfind("x-oauth-scopes:", 0) != 0) continue;
        std::istringstream list(line.substr(15));
        std::string        s;
        while (std::getline(list, s, ','))
            if (!trim(s).empty()) out.push_back(trim(s));
        break;
    }
    return out;
}

std::vector<std::string> missing_scopes(const std::vector<std::string> &have)
{
    std::vector<std::string> out;
    for (const std::string &s : needed_scopes())
        if (std::find(have.begin(), have.end(), s) == have.end()) out.push_back(s);
    return out;
}

std::string login_from_user(const std::string &output)
{
    std::size_t body = output.find("\r\n\r\n");
    body             = body == std::string::npos ? output.find("\n\n") : body;
    const nlohmann::json j = nlohmann::json::parse(body == std::string::npos ? output : output.substr(body), nullptr, false);
    return j.is_object() ? j.value("login", std::string()) : std::string();
}

std::vector<Part> assets_from_list(const std::string &tsv)
{
    std::vector<Part>  out;
    std::istringstream lines(tsv);
    std::string        line;
    while (std::getline(lines, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const auto tab = line.find('\t');
        if (tab == std::string::npos) continue;
        Part p;
        p.name = line.substr(0, tab);
        try {
            p.size = std::stoull(line.substr(tab + 1));
        } catch (...) {
            continue;
        }
        out.push_back(p);
    }
    return out;
}

long long run_id_from_list(const std::string &json)
{
    const nlohmann::json j = nlohmann::json::parse(json, nullptr, false);
    if (!j.is_array() || j.empty() || !j[0].is_object()) return 0;
    return j[0].value("databaseId", 0ll);
}

bool parse_run(const std::string &json, RunState &state)
{
    const nlohmann::json j = nlohmann::json::parse(json, nullptr, false);
    if (j.is_discarded() || !j.is_object()) return false;
    RunState out;
    out.status     = j.value("status", std::string());
    out.conclusion = j.value("conclusion", std::string());
    for (const auto &job : j.value("jobs", nlohmann::json::array()))
        for (const auto &s : job.value("steps", nlohmann::json::array()))
            if (s.is_object()) out.steps.push_back({s.value("name", std::string()), s.value("status", std::string()), s.value("conclusion", std::string())});
    state = out;
    return !out.status.empty();
}

bool missing_repo(const std::string &output) { return output.find("Not Found") != std::string::npos || output.find("HTTP 404") != std::string::npos; }

// ---------------------------------------------------------------- the repository's files

std::string workflow_yaml()
{
    std::ostringstream y;
    y << "name: pack\n\n";
    y << "# A temporary packing job. It names no file, folder or computer, and prints\n";
    y << "# only counts, sizes, steps and timings. Everything it handles is encrypted.\n";
    y << "on:\n  workflow_dispatch:\n\n";
    y << "permissions:\n  contents: write\n\n";
    y << "jobs:\n  pack:\n    runs-on: windows-2025\n    timeout-minutes: " << (kJobMinutes - 10) << "\n";
    y << "    env:\n      GH_TOKEN: ${{ github.token }}\n      PACK_PASSWORD: ${{ secrets.PACK_PASSWORD }}\n";
    y << "    defaults:\n      run:\n        shell: pwsh\n";
    y << "    steps:\n";
    y << "      - uses: actions/checkout@df4cb1c069e1874edd31b4311f1884172cec0e10\n        with:\n          persist-credentials: false\n";
    const char *steps[][2] = {{"Measure free space", "measure"},  {"Download the encrypted parts", "download"}, {"Check and decrypt", "decrypt"},
                              {"Unpack", "unpack"},               {"Pack into a VHDX", "pack"}};
    for (const auto &s : steps) y << "      - name: " << s[0] << "\n        run: ./steps.ps1 " << s[1] << "\n";
    // The result goes back even when a stage stopped, so this computer can say why.
    y << "      - name: Encrypt the result\n        if: success() || failure()\n        run: ./steps.ps1 encrypt\n";
    y << "      - name: Upload the encrypted parts\n        if: success() || failure()\n        run: ./steps.ps1 upload\n";
    return y.str();
}

std::string job_json(const Need &need)
{
    nlohmann::json j;
    j["source_bytes"] = need.source_bytes;
    j["source_files"] = need.source_files;
    j["vhdx_bytes"]   = need.vhdx;
    j["input_bytes"]  = need.input;
    j["parts_in"]     = need.parts_in;
    j["runner_peak"]  = need.runner_peak;
    return j.dump(1);
}

std::string crypto_ps1()
{
    return R"PS(# PKGCM01: AES-256-GCM in chunks. See RemotePackPlan.hpp in the app for the format.
$script:PackMagic = [Text.Encoding]::ASCII.GetBytes("PKGCM01`n")

function ConvertTo-PackHex([byte[]]$Bytes) { [Convert]::ToHexString($Bytes).ToLowerInvariant() }

function Get-PackKey([string]$Password, [byte[]]$Salt, [int]$Iterations) {
  return ,([Security.Cryptography.Rfc2898DeriveBytes]::Pbkdf2([Text.Encoding]::UTF8.GetBytes($Password), $Salt, $Iterations, [Security.Cryptography.HashAlgorithmName]::SHA256, 32))
}

function Get-PackNonce([byte[]]$Prefix, [uint32]$Index) {
  $n = [byte[]]::new(12)
  [Array]::Copy($Prefix, 0, $n, 0, 8)
  $n[8] = [byte](($Index -shr 24) -band 0xFF); $n[9] = [byte](($Index -shr 16) -band 0xFF)
  $n[10] = [byte](($Index -shr 8) -band 0xFF); $n[11] = [byte]($Index -band 0xFF)
  return ,$n
}

function Get-PackAad([byte[]]$Header, [uint64]$Index, [bool]$Last) {
  $a = [byte[]]::new($Header.Length + 9)
  [Array]::Copy($Header, 0, $a, 0, $Header.Length)
  [Array]::Copy([BitConverter]::GetBytes([uint64]$Index), 0, $a, $Header.Length, 8)
  $a[$a.Length - 1] = [byte]$(if ($Last) { 1 } else { 0 })
  return ,$a
}

function Read-PackFull([IO.Stream]$Stream, [byte[]]$Buffer, [int]$Count) {
  $total = 0
  while ($total -lt $Count) {
    $n = $Stream.Read($Buffer, $total, $Count - $total)
    if ($n -le 0) { break }
    $total += $n
  }
  return $total
}

# Writes one stream across numbered files of at most $PartBytes each, hashing
# every part and the whole.
class PackPartWriter {
  [string]$Folder; [string]$Base; [uint64]$PartBytes; [int]$Index = 0; [uint64]$InPart = 0; [uint64]$Total = 0
  [IO.FileStream]$Stream; [Security.Cryptography.IncrementalHash]$PartHash; [Security.Cryptography.IncrementalHash]$Whole
  [System.Collections.Generic.List[object]]$Parts
  PackPartWriter([string]$folder, [string]$base, [uint64]$partBytes) {
    $this.Folder = $folder; $this.Base = $base; $this.PartBytes = $partBytes
    $this.Whole = [Security.Cryptography.IncrementalHash]::CreateHash([Security.Cryptography.HashAlgorithmName]::SHA256)
    $this.Parts = [System.Collections.Generic.List[object]]::new()
  }
  [void] Write([byte[]]$bytes, [int]$offset, [int]$count) {
    while ($count -gt 0) {
      if ($null -eq $this.Stream) {
        $this.Index++
        $name = '{0}.{1:D3}' -f $this.Base, $this.Index
        $this.Stream = [IO.File]::Create([IO.Path]::Combine($this.Folder, $name))
        $this.InPart = 0
        $this.PartHash = [Security.Cryptography.IncrementalHash]::CreateHash([Security.Cryptography.HashAlgorithmName]::SHA256)
        $this.Parts.Add([ordered]@{ name = $name; size = [uint64]0; sha256 = '' })
      }
      $room = $this.PartBytes - $this.InPart
      $n = [int][Math]::Min([uint64]$count, $room)
      $this.Stream.Write($bytes, $offset, $n)
      $this.PartHash.AppendData($bytes, $offset, $n)
      $this.Whole.AppendData($bytes, $offset, $n)
      $this.InPart += [uint64]$n; $this.Total += [uint64]$n; $offset += $n; $count -= $n
      if ($this.InPart -ge $this.PartBytes) { $this.ClosePart() }
    }
  }
  [void] ClosePart() {
    if ($null -eq $this.Stream) { return }
    $this.Stream.Dispose(); $this.Stream = $null
    $p = $this.Parts[$this.Parts.Count - 1]
    $p.size = $this.InPart
    $p.sha256 = [Convert]::ToHexString($this.PartHash.GetHashAndReset()).ToLowerInvariant()
  }
  [object] Finish() {
    $this.ClosePart()
    return [ordered]@{ format = 'PKGCM01'; total = $this.Total; sha256 = [Convert]::ToHexString($this.Whole.GetHashAndReset()).ToLowerInvariant(); parts = @($this.Parts) }
  }
}

# Reads numbered files one after another as one stream.
class PackPartReader {
  [string[]]$Files; [int]$Index = -1; [IO.FileStream]$Stream
  PackPartReader([string[]]$files) { $this.Files = $files }
  [int] Read([byte[]]$buffer, [int]$offset, [int]$count) {
    $total = 0
    while ($total -lt $count) {
      if ($null -eq $this.Stream) {
        $this.Index++
        if ($this.Index -ge $this.Files.Count) { break }
        $this.Stream = [IO.File]::OpenRead($this.Files[$this.Index])
      }
      $n = $this.Stream.Read($buffer, $offset + $total, $count - $total)
      if ($n -le 0) { $this.Stream.Dispose(); $this.Stream = $null; continue }
      $total += $n
    }
    return $total
  }
  [void] Close() { if ($null -ne $this.Stream) { $this.Stream.Dispose(); $this.Stream = $null } }
}

# Encrypts a file into $Folder as $Base.001, $Base.002, ... and returns the manifest.
function Protect-PackFile([string]$Path, [string]$Password, [string]$Folder, [string]$Base = 'part', [uint64]$PartBytes = 1610612736,
                         [byte[]]$Salt = $null, [byte[]]$Prefix = $null, [int]$Iterations = 200000, [int]$Chunk = 1048576) {
  if ($null -eq $Salt) { $Salt = [Security.Cryptography.RandomNumberGenerator]::GetBytes(16) }
  if ($null -eq $Prefix) { $Prefix = [Security.Cryptography.RandomNumberGenerator]::GetBytes(8) }
  $header = [byte[]]::new(40)
  [Array]::Copy($script:PackMagic, 0, $header, 0, 8)
  [Array]::Copy($Salt, 0, $header, 8, 16)
  [Array]::Copy([BitConverter]::GetBytes([uint32]$Iterations), 0, $header, 24, 4)
  [Array]::Copy([BitConverter]::GetBytes([uint32]$Chunk), 0, $header, 28, 4)
  [Array]::Copy($Prefix, 0, $header, 32, 8)
  $gcm = [Security.Cryptography.AesGcm]::new((Get-PackKey $Password $Salt $Iterations), 16)
  $writer = [PackPartWriter]::new($Folder, $Base, $PartBytes)
  $in = [IO.File]::OpenRead($Path)
  try {
    $writer.Write($header, 0, 40)
    $buf = [byte[]]::new($Chunk); $next = [byte[]]::new($Chunk)
    $n = Read-PackFull $in $buf $Chunk
    $index = [uint32]0
    while ($true) {
      $m = Read-PackFull $in $next $Chunk
      $last = $m -eq 0
      $plain = [byte[]]::new($n); [Array]::Copy($buf, 0, $plain, 0, $n)
      $cipher = [byte[]]::new($n); $tag = [byte[]]::new(16)
      $gcm.Encrypt((Get-PackNonce $Prefix $index), $plain, $cipher, $tag, (Get-PackAad $header $index $last))
      $writer.Write([BitConverter]::GetBytes([uint32]$n), 0, 4)
      $writer.Write($cipher, 0, $n)
      $writer.Write($tag, 0, 16)
      if ($last) { break }
      $swap = $buf; $buf = $next; $next = $swap; $n = $m; $index++
    }
  } finally { $in.Dispose(); $gcm.Dispose() }
  return $writer.Finish()
}

# Checks the parts in $Folder against the manifest and returns their paths in order.
function Test-PackParts([string]$Folder, $Manifest) {
  if ($Manifest.format -ne 'PKGCM01') { throw 'The manifest is not for PKGCM01 data.' }
  $listed = @($Manifest.parts)
  $present = @(Get-ChildItem -LiteralPath $Folder -File -Filter 'part.*')
  if ($present.Count -ne $listed.Count) { throw "Found $($present.Count) parts; the manifest lists $($listed.Count)." }
  $paths = @()
  for ($i = 0; $i -lt $listed.Count; $i++) {
    $p = $listed[$i]
    $expected = 'part.{0:D3}' -f ($i + 1)
    if ($p.name -ne $expected) { throw "The manifest lists the parts out of order at $($i + 1)." }
    $path = [IO.Path]::Combine($Folder, $p.name)
    if (-not (Test-Path -LiteralPath $path)) { throw "$($p.name) is missing." }
    $size = (Get-Item -LiteralPath $path).Length
    if ([uint64]$size -ne [uint64]$p.size) { throw "$($p.name) is $size bytes, not $($p.size)." }
    if ((Get-FileHash -Algorithm SHA256 -LiteralPath $path).Hash.ToLowerInvariant() -ne $p.sha256) { throw "$($p.name) does not match its SHA-256." }
    $paths += $path
  }
  return ,$paths
}

# Decrypts parts, in order, into $Output. Nothing is left behind when it fails.
function Unprotect-PackParts([string[]]$Files, [string]$Password, [string]$Output) {
  $reader = [PackPartReader]::new($Files)
  $out = $null; $gcm = $null; $ok = $false
  try {
    $header = [byte[]]::new(40)
    if ($reader.Read($header, 0, 40) -ne 40) { throw 'The encrypted data is cut short.' }
    for ($i = 0; $i -lt 8; $i++) { if ($header[$i] -ne $script:PackMagic[$i]) { throw 'This is not PKGCM01 data.' } }
    $salt = [byte[]]::new(16); [Array]::Copy($header, 8, $salt, 0, 16)
    $iterations = [BitConverter]::ToUInt32($header, 24)
    $chunk = [BitConverter]::ToUInt32($header, 28)
    $prefix = [byte[]]::new(8); [Array]::Copy($header, 32, $prefix, 0, 8)
    if ($chunk -lt 1 -or $chunk -gt 16777216 -or $iterations -lt 1000 -or $iterations -gt 10000000) { throw 'The encrypted data has an impossible header.' }
    $gcm = [Security.Cryptography.AesGcm]::new((Get-PackKey $Password $salt ([int]$iterations)), 16)
    $lengthBytes = [byte[]]::new(4)
    if ($reader.Read($lengthBytes, 0, 4) -ne 4) { throw 'The encrypted data is cut short.' }
    $length = [BitConverter]::ToUInt32($lengthBytes, 0)
    $out = [IO.File]::Create($Output)
    $index = [uint32]0
    while ($true) {
      if ($length -gt $chunk) { throw 'A record is longer than its chunk.' }
      $cipher = [byte[]]::new($length); $tag = [byte[]]::new(16)
      if ($reader.Read($cipher, 0, [int]$length) -ne $length -or $reader.Read($tag, 0, 16) -ne 16) { throw 'The encrypted data is cut short.' }
      $got = $reader.Read($lengthBytes, 0, 4)
      if ($got -ne 0 -and $got -ne 4) { throw 'The encrypted data is cut short.' }
      $last = $got -eq 0
      $plain = [byte[]]::new($length)
      try { $gcm.Decrypt((Get-PackNonce $prefix $index), $cipher, $tag, $plain, (Get-PackAad $header $index $last)) }
      catch { throw 'A part was changed, reordered or cut short, or the password is wrong.' }
      $out.Write($plain, 0, [int]$length)
      if ($last) { break }
      $length = [BitConverter]::ToUInt32($lengthBytes, 0); $index++
    }
    $ok = $true
  } finally {
    $reader.Close()
    if ($null -ne $gcm) { $gcm.Dispose() }
    if ($null -ne $out) { $out.Dispose() }
    if (-not $ok -and (Test-Path -LiteralPath $Output)) { Remove-Item -LiteralPath $Output -Force }
  }
}
)PS";
}

std::string steps_ps1()
{
    return R"PS(# The runner's stages. Each prints only counts, sizes, steps and timings.
param([Parameter(Mandatory)][string]$Stage)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'crypto.ps1')
$job = Get-Content -Raw -LiteralPath (Join-Path $PSScriptRoot 'job.json') | ConvertFrom-Json
$repo = $env:GITHUB_REPOSITORY
$W = if ($env:PACK_WORK) { $env:PACK_WORK } else { Join-Path $env:RUNNER_TEMP 'pk' }
New-Item -ItemType Directory -Force -Path $W | Out-Null
$clock = [Diagnostics.Stopwatch]::StartNew()
function Gb([double]$Bytes) { '{0:N1} GB' -f ($Bytes / 1GB) }
function Took { "$([int]$clock.Elapsed.TotalSeconds) s" }
function Say([string]$Text) { Write-Output $Text }
function Fail([string]$Text) {
  Say $Text
  Set-Content -LiteralPath (Join-Path $W 'why.txt') -Value $Text -Encoding utf8NoBOM
  exit 1
}
# The last packing stage that started, for the result when one stops.
if ($Stage -notin 'encrypt', 'upload') { Set-Content -LiteralPath (Join-Path $W 'stage.txt') -Value $Stage -Encoding utf8NoBOM }

# An unexpected error can name a file, so its text goes only into the
# encrypted result and the public log says which stage stopped.
trap {
  Set-Content -LiteralPath (Join-Path $W 'why.txt') -Value $_.Exception.Message -Encoding utf8NoBOM
  Say "The $Stage stage stopped. The reason is in the encrypted result."
  exit 1
}

switch ($Stage) {
  'measure' {
    $best = Get-PSDrive -PSProvider FileSystem | Where-Object { $_.Free -gt 0 } | Sort-Object Free -Descending | Select-Object -First 1
    $root = Join-Path $best.Root 'pk'
    New-Item -ItemType Directory -Force -Path $root | Out-Null
    Add-Content -LiteralPath $env:GITHUB_ENV -Value "PACK_WORK=$root"
    Say "Free on the work drive: $(Gb $best.Free). This job needs up to $(Gb $job.runner_peak)."
    if ([double]$best.Free -lt [double]$job.runner_peak) {
      $W = $root
      Fail "Not enough room on the runner: $(Gb $best.Free) free, $(Gb $job.runner_peak) needed."
    }
  }
  'download' {
    $in = Join-Path $W 'in'
    New-Item -ItemType Directory -Force -Path $in | Out-Null
    gh release download input --repo $repo --dir $in --pattern 'part.*' --pattern 'manifest.json' 2>&1 | Out-Null
    if ($LASTEXITCODE -ne 0) { Fail 'The encrypted parts could not be downloaded.' }
    $parts = @(Get-ChildItem -LiteralPath $in -File -Filter 'part.*')
    Say "Downloaded $($parts.Count) parts, $(Gb ($parts | Measure-Object Length -Sum).Sum), in $(Took)."
  }
  'decrypt' {
    $in = Join-Path $W 'in'
    $manifest = Get-Content -Raw -LiteralPath (Join-Path $in 'manifest.json') | ConvertFrom-Json
    try { $files = Test-PackParts -Folder $in -Manifest $manifest } catch { Fail $_.Exception.Message }
    $zip = Join-Path $W 'payload.zip'
    try { Unprotect-PackParts -Files $files -Password $env:PACK_PASSWORD -Output $zip } catch { Fail $_.Exception.Message }
    Remove-Item -LiteralPath $in -Recurse -Force
    Say "Checked $($files.Count) parts and decrypted $(Gb (Get-Item -LiteralPath $zip).Length) in $(Took)."
  }
  'unpack' {
    $zip = Join-Path $W 'payload.zip'
    $src = Join-Path $W 'src'
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    try { [IO.Compression.ZipFile]::ExtractToDirectory($zip, $src) } catch { Fail 'The archive could not be unpacked.' }
    Remove-Item -LiteralPath $zip -Force
    $top = @(Get-ChildItem -LiteralPath $src -Force)
    if ($top.Count -ne 1 -or -not $top[0].PSIsContainer) { Fail 'The archive should hold exactly one folder.' }
    $count = @(Get-ChildItem -LiteralPath $top[0].FullName -Recurse -File -Force).Count
    Say "Unpacked $count files in $(Took)."
    if ([uint64]$count -ne [uint64]$job.source_files) { Fail "Unpacked $count files; the job has $($job.source_files)." }
  }
  'pack' {
    $top = @(Get-ChildItem -LiteralPath (Join-Path $W 'src') -Force)[0]
    $env:PACK_WORK = $W
    $env:PACK_SOURCE = $top.FullName
    $env:PACK_LABEL = $top.Name
    $env:PACK_TARGET = Join-Path $W 'disk.vhdx'
    & powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'pack.ps1') *> $null
    if ($LASTEXITCODE -ne 0) { Fail 'Packing stopped. The reason is in the encrypted result.' }
    Remove-Item -LiteralPath (Join-Path $W 'src') -Recurse -Force
    Say "Packed into a $(Gb (Get-Item -LiteralPath $env:PACK_TARGET).Length) disk in $(Took)."
  }
  'encrypt' {
    $out = Join-Path $W 'out'
    New-Item -ItemType Directory -Force -Path $out | Out-Null
    $resultPath = Join-Path $W 'result.json'
    $result = if (Test-Path -LiteralPath $resultPath) { Get-Content -Raw -LiteralPath $resultPath | ConvertFrom-Json } else { [pscustomobject]@{ ok = $false; message = ''; extra = $null } }
    $why = Join-Path $W 'why.txt'
    if (-not $result.message -and (Test-Path -LiteralPath $why)) { $result.message = (Get-Content -Raw -LiteralPath $why).Trim() }
    $stageFile = Join-Path $W 'stage.txt'
    if (-not $result.message -and -not $result.ok -and (Test-Path -LiteralPath $stageFile)) { $result.message = 'The runner stopped at: ' + (Get-Content -Raw -LiteralPath $stageFile).Trim() }
    $disk = Join-Path $W 'disk.vhdx'
    if ($result.ok -and (Test-Path -LiteralPath $disk)) {
      $hash = (Get-FileHash -Algorithm SHA256 -LiteralPath $disk).Hash.ToLowerInvariant()
      $result | Add-Member -NotePropertyName disk_sha256 -NotePropertyValue $hash -Force
      $result | Add-Member -NotePropertyName disk_bytes -NotePropertyValue (Get-Item -LiteralPath $disk).Length -Force
      $manifest = Protect-PackFile -Path $disk -Password $env:PACK_PASSWORD -Folder $out
      $manifest | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath (Join-Path $out 'manifest.json') -Encoding utf8NoBOM
      Remove-Item -LiteralPath $disk -Force
      Say "Encrypted the disk into $($manifest.parts.Count) parts in $(Took)."
    }
    $plain = Join-Path $W 'result.plain'
    ($result | ConvertTo-Json -Compress -Depth 6) | Set-Content -LiteralPath $plain -Encoding utf8NoBOM -NoNewline
    Protect-PackFile -Path $plain -Password $env:PACK_PASSWORD -Folder $out -Base 'result' | Out-Null
    Remove-Item -LiteralPath $plain -Force
  }
  'upload' {
    $out = Join-Path $W 'out'
    $files = @(Get-ChildItem -LiteralPath $out -File | Sort-Object Name | ForEach-Object { $_.FullName })
    if ($files.Count -eq 0) { Fail 'Nothing to upload.' }
    gh release create output @files --repo $repo --title output --notes 'Encrypted output of a temporary packing job.' 2>&1 | Out-Null
    if ($LASTEXITCODE -ne 0) { Fail 'The encrypted output could not be uploaded.' }
    Say "Uploaded $($files.Count) files in $(Took)."
  }
  default { Fail 'Unknown stage.' }
}
)PS";
}

std::string pack_ps1(std::uint64_t source_bytes, std::uint64_t source_files)
{
    using namespace VirtualDisks;
    PackRequest r;
    r.source       = "__PACK_SOURCE__";
    r.target       = "__PACK_TARGET__";
    r.label        = "__PACK_LABEL__";
    r.source_bytes = source_bytes;
    r.source_files = source_files;
    std::string text = runner_script(pack_script(r), "__PACK_RESULT__", "__PACK_PROGRESS__", "__PACK_CANCEL__");
    replace_all(text, "'__PACK_SOURCE__'", "$env:PACK_SOURCE");
    replace_all(text, "'__PACK_TARGET__'", "$env:PACK_TARGET");
    replace_all(text, "'__PACK_LABEL__'", "$PackLabel");
    replace_all(text, "'__PACK_RESULT__'", "(Join-Path $env:PACK_WORK 'result.json')");
    replace_all(text, "'__PACK_PROGRESS__'", "(Join-Path $env:PACK_WORK 'progress.txt')");
    replace_all(text, "'__PACK_CANCEL__'", "(Join-Path $env:PACK_WORK 'cancel')");
    replace_all(text, "__PACK_TARGET__", "disk.vhdx"); // in step text
    return "# Quick pack's own steps, reading the folder, the disk and the label from the environment.\n"
           "$PackLabel = $env:PACK_LABEL; if ($PackLabel.Length -gt 32) { $PackLabel = $PackLabel.Substring(0, 32) }\n" +
           text;
}

std::string zip_script(const std::string &folder, const std::string &zip)
{
    std::ostringstream ps;
    ps << "$ErrorActionPreference = 'Stop'\n";
    ps << "Add-Type -AssemblyName System.IO.Compression.FileSystem\n";
    ps << "$folder = " << VirtualDisks::ps_quote(folder) << "\n$zip = " << VirtualDisks::ps_quote(zip) << "\n";
    ps << "if (Test-Path -LiteralPath $zip) { Remove-Item -LiteralPath $zip -Force }\n";
    // Stored, not compressed: the runner unpacks it at disk speed. The top folder travels so the disk holds it by name.
    ps << "[IO.Compression.ZipFile]::CreateFromDirectory($folder, $zip, [IO.Compression.CompressionLevel]::NoCompression, $true)\n";
    ps << "Write-Output (@{ zip = $zip; bytes = (Get-Item -LiteralPath $zip).Length } | ConvertTo-Json -Compress)\n";
    return ps.str();
}

std::string base64(const std::string &bytes)
{
    static const char table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string       out;
    std::size_t       i = 0;
    for (; i + 2 < bytes.size(); i += 3) {
        const unsigned v = (unsigned char) bytes[i] << 16 | (unsigned char) bytes[i + 1] << 8 | (unsigned char) bytes[i + 2];
        out += table[v >> 18];
        out += table[(v >> 12) & 63];
        out += table[(v >> 6) & 63];
        out += table[v & 63];
    }
    if (i + 1 == bytes.size()) {
        const unsigned v = (unsigned char) bytes[i] << 16;
        out += table[v >> 18];
        out += table[(v >> 12) & 63];
        out += "==";
    } else if (i + 2 == bytes.size()) {
        const unsigned v = (unsigned char) bytes[i] << 16 | (unsigned char) bytes[i + 1] << 8;
        out += table[v >> 18];
        out += table[(v >> 12) & 63];
        out += table[(v >> 6) & 63];
        out += '=';
    }
    return out;
}

}}} // namespace Slic3r::GUI::RemoteQuickPack
