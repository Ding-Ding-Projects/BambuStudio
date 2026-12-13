#include "RemoteQuickPackPanel.hpp"

#include "RemotePackCrypto.hpp"

#include "../Extensions/ExtensionProcess.hpp"
#include "../FeatureFinder/LocalToolsActivity.hpp"
#include "../GUI.hpp"
#include "../GUI_App.hpp"
#include "../GUI_Utils.hpp"
#include "../I18N.hpp"
#include "../MainFrame.hpp"
#include "../MsgDialog.hpp"
#include "../VirtualDisks/DiskImage.hpp"
#include "../VirtualDisks/DiskPlan.hpp"
#include "../VirtualDisks/DiskSystem.hpp"
#include "../Widgets/Button.hpp"
#include "../Widgets/CheckBox.hpp"
#include "../Widgets/Label.hpp"
#include "../Widgets/MD3DataView.hpp"
#include "../Widgets/MD3DialogChrome.hpp"
#include "../Widgets/MD3ScrolledWindow.hpp"
#include "../Widgets/MD3Tokens.hpp"
#include "../Widgets/StateColor.hpp"
#include "../Widgets/TextInput.hpp"

#include "libslic3r/Utils.hpp"

#include <nlohmann/json.hpp>

#include <wx/clipbrd.h>
#include <wx/dirdlg.h>
#include <wx/sizer.h>
#include <wx/timer.h>
#include <wx/utils.h>
#include <wx/wrapsizer.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <thread>

namespace Slic3r { namespace GUI { namespace RemoteQuickPack {

namespace fs = std::filesystem;

namespace {

enum : std::uint32_t {
    GlyphLogin   = 0xEA77,
    GlyphLogout  = 0xE9BA,
    GlyphRefresh = 0xE5D5,
    GlyphFolder  = 0xE2C8,
    GlyphMeasure = 0xE8B6,
    GlyphStart   = 0xE2C3,
    GlyphResume  = 0xE037,
    GlyphStop    = 0xE047,
    GlyphDelete  = 0xE872,
    GlyphOpen    = 0xE89E,
    GlyphCopy    = 0xE14D,
    GlyphCancel  = 0xE5C9,
};

const char *kDevicePage = "https://github.com/login/device";

wxColour role(MD3::Role r) { return StateColor::semantic(r); }
wxString u8(const std::string &s) { return wxString::FromUTF8(s); }

Button *button(wxWindow *parent, const wxString &text, std::uint32_t glyph, Button::Variant variant = Button::Variant::Outlined)
{
    auto *b = new Button(parent, text);
    b->SetVariant(variant);
    b->SetButtonSize(Button::Size::Small);
    if (glyph) b->SetGlyph(glyph);
    return b;
}

Label *text(wxWindow *parent, const wxFont &font, const wxString &t, bool muted = false)
{
    auto *l = new Label(parent, font, t);
    l->SetForegroundColour(role(muted ? MD3::Role::OnSurfaceVariant : MD3::Role::OnSurface));
    return l;
}

bool write_text(const fs::path &path, const std::string &content)
{
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) return false;
    out << content;
    return bool(out);
}

bool read_text(const fs::path &path, std::string &content)
{
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    std::ostringstream s;
    s << in.rdbuf();
    content = s.str();
    if (content.rfind("\xEF\xBB\xBF", 0) == 0) content.erase(0, 3);
    return true;
}

std::string first_lines(const std::string &text, int count)
{
    std::istringstream lines(text);
    std::string        line, out;
    while (count > 0 && std::getline(lines, line)) {
        while (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        out += (out.empty() ? "" : "\n") + line;
        --count;
    }
    return out;
}

wxString stage_label(Stage s)
{
    switch (s) {
    case Stage::Planned: return _L("Planned");
    case Stage::Zip: return _L("Zipping the folder");
    case Stage::Encrypt: return _L("Encrypting");
    case Stage::CreateRepo: return _L("Creating the temporary repository");
    case Stage::Upload: return _L("Uploading");
    case Stage::Run: return _L("Packing on the runner");
    case Stage::Download: return _L("Downloading");
    case Stage::Decrypt: return _L("Decrypting");
    case Stage::Check: return _L("Checking the disk");
    case Stage::Place: return _L("Placing the disk");
    case Stage::CleanUp: return _L("Deleting the temporary repository");
    case Stage::Done: return _L("Done");
    case Stage::Failed: return _L("Stopped");
    case Stage::Cancelled: return _L("Cancelled");
    }
    return wxString();
}

Stage next_stage(Stage s) { return s == Stage::Done ? Stage::Done : Stage(int(s) + 1); }

// ---------------------------------------------------------------- running gh

struct Ran
{
    bool        ok = false, cancelled = false;
    std::string output, errors, why;
};

Ran run(const fs::path &folder, const Argv &argv, const std::atomic<bool> *cancel, int minutes = 5, const std::string &input = std::string())
{
    Extensions::ProcessRequest r;
    r.folder     = folder;
    r.argv       = argv;
    r.input      = input;
    r.timeout_ms = minutes * 60 * 1000;
    r.max_output = 8 * 1024 * 1024;
    r.cancel     = cancel;
    const Extensions::ProcessResult out = Extensions::run_process(r);
    Ran                             ran;
    ran.output    = out.output;
    ran.errors    = out.errors;
    ran.cancelled = out.status == Extensions::ProcessResult::Status::Cancelled;
    ran.ok        = out.status == Extensions::ProcessResult::Status::Exited && out.exit_code == 0;
    if (!ran.ok)
        ran.why = ran.cancelled ? "Cancelled." :
                  !out.start_error.empty() ? out.start_error :
                  out.status == Extensions::ProcessResult::Status::TimedOut ? "It took too long." :
                                                                          first_lines(out.errors.empty() ? out.output : out.errors, 4);
    return ran;
}

Ran powershell(const fs::path &folder, const std::string &name, const std::string &script, const std::atomic<bool> *cancel, int minutes)
{
    const fs::path file = folder / name;
    // PowerShell 5 reads a script without a byte order mark as the local code page.
    if (!write_text(file, "\xEF\xBB\xBF" + script)) {
        Ran r;
        r.why = "The script could not be written.";
        return r;
    }
    return run(folder, {"powershell.exe", "-NoProfile", "-NonInteractive", "-ExecutionPolicy", "Bypass", "-File", file.u8string()}, cancel, minutes);
}

// ---------------------------------------------------------------- the job, off the main thread

struct Note
{
    Stage         stage = Stage::Planned;
    int           part = 0, parts = 0;
    std::uint64_t done = 0, total = 0;
    std::string   step; // the runner's current step
};

struct Context
{
    std::string                        password;
    std::vector<std::string>           private_words;
    std::shared_ptr<std::atomic<bool>> cancel;
    std::function<void(const Job &)>   save;
    std::function<void(const Note &)>  note;
};

// A tick that reports progress at most every 64 MB and stops on Cancel.
Tick ticker(const Context &c, Stage stage, std::uint64_t total)
{
    auto last = std::make_shared<std::uint64_t>(0);
    return [&c, stage, total, last](std::uint64_t done) {
        if (done - *last >= 64 * kMiB || done == total) {
            *last = done;
            Note n;
            n.stage = stage;
            n.done  = done;
            n.total = total;
            c.note(n);
        }
        return !c.cancel->load();
    };
}

std::vector<Part> list_assets(const fs::path &work, const std::string &repo, const std::string &tag, const Context &c, bool &ok)
{
    const Ran r = run(work, gh_list_assets(repo, tag), c.cancel.get());
    ok          = r.ok;
    return r.ok ? assets_from_list(r.output) : std::vector<Part>();
}

std::uint64_t file_size_or_zero(const fs::path &p)
{
    std::error_code ec;
    const auto      s = fs::file_size(p, ec);
    return ec ? 0 : std::uint64_t(s);
}

// Deletes the job's repository and reads back that it is gone.
bool delete_repository(Job &job, const fs::path &work, const Context &c, std::string &why)
{
    if (!job.repo_created || job.repo_deleted) return true;
    const Ran del = run(work, gh_delete_repo(job.repo), nullptr, 2);
    const Ran get = run(work, gh_repo_exists(job.repo), nullptr, 2);
    if (!get.ok && missing_repo(get.output + get.errors)) {
        job.repo_deleted = true;
        c.save(job);
        return true;
    }
    why = (del.ok ? std::string() : del.why + " ") + "The temporary repository " + job.repo + " still exists. Delete it at " + delete_page(job.repo);
    return false;
}

void work_job(Job job, Context c)
{
    const fs::path  work = fs::u8path(job.work);
    std::error_code ec;
    fs::create_directories(work, ec);
    const fs::path in = work / "in", out = work / "out", zip = work / "payload.zip";
    const fs::path partial = fs::u8path(job.target + ".partial");
    const std::atomic<bool> *cancel = c.cancel.get();

    const auto finished = [&](Stage s) {
        job.stage = s;
        if (s != Stage::Done) job.reached = s;
        job.message.clear();
        c.save(job);
    };
    const auto note = [&](Stage s, int part = 0, int parts = 0) {
        Note n;
        n.stage = s;
        n.part  = part;
        n.parts = parts;
        c.note(n);
    };
    // Stops the job. A cancel, or a run that came back with nothing to
    // resume, also deletes the temporary repository.
    const auto stop = [&](std::string why, bool clean_up) {
        const bool cancelled = cancel->load();
        if (cancelled) {
            why = "Cancelled.";
            if (job.run_id) run(work, gh_cancel_run(job.repo, job.run_id), nullptr, 1);
        }
        if (cancelled || clean_up) {
            std::string left;
            if (!delete_repository(job, work, c, left)) why += " " + left;
            fs::remove(partial, ec);
        }
        if (cancelled) fs::remove_all(work, ec); // nothing is left to resume
        job.stage   = cancelled ? Stage::Cancelled : Stage::Failed;
        job.message = why;
        c.save(job);
    };
    const auto needed = [&](Stage s) { return int(job.stage) < int(s); };

    // Zip the folder with its top folder.
    if (needed(Stage::Zip)) {
        note(Stage::Zip);
        const Ran r = powershell(work, "zip.ps1", zip_script(job.source, zip.u8string()), cancel, kJobMinutes);
        if (!r.ok || !fs::exists(zip)) return stop(r.why.empty() ? "The folder could not be zipped." : r.why, false);
        finished(Stage::Zip);
    }

    // Encrypt it into parts.
    if (needed(Stage::Encrypt)) {
        fs::remove_all(in, ec);
        fs::create_directories(in, ec);
        const std::uint64_t size = file_size_or_zero(zip);
        Manifest            m;
        std::string         why;
        if (!encrypt_to_parts(zip.u8string(), c.password, in.u8string(), "part", kPartBytes, new_header(), m, ticker(c, Stage::Encrypt, size), why))
            return stop(why, false);
        if (!write_text(in / "manifest.json", manifest_json(m))) return stop("The manifest could not be written.", false);
        fs::remove(zip, ec);
        finished(Stage::Encrypt);
    }

    Manifest    input;
    std::string why;
    {
        std::string json;
        if (!read_text(in / "manifest.json", json) || !parse_manifest(json, input, why)) return stop("The encrypted parts are missing here: " + why, false);
    }

    // The temporary repository: workflow, scripts, the password as a secret
    // and a release for the parts.
    if (needed(Stage::CreateRepo)) {
        note(Stage::CreateRepo);
        const Need need = estimate(job.source_bytes, job.source_files, job.vhdx_bytes);
        const std::vector<std::pair<std::string, std::string>> files = {{".github/workflows/pack.yml", workflow_yaml()},
                                                                        {"job.json", job_json(need)},
                                                                        {"crypto.ps1", crypto_ps1()},
                                                                        {"steps.ps1", steps_ps1()},
                                                                        {"pack.ps1", pack_ps1(job.source_bytes, job.source_files)}};
        // Everything else in the repository is the same for every job; the
        // name and job.json are this job's own.
        std::vector<std::string> words;
        for (const std::string &w : c.private_words)
            if (std::string("pack-job").find(w) == std::string::npos) words.push_back(w);
        if (!neutral(job.repo.substr(job.repo.find('/') + 1) + " " + job_json(need), words))
            return stop("The repository's name or job file would name this folder or computer, so nothing was created.", false);
        if (!job.repo_created) {
            const Ran r = run(work, gh_create_repo(job.repo), cancel, 2);
            if (!r.ok) return stop("The temporary repository could not be created: " + r.why, false);
            job.repo_created = true;
            c.save(job);
        }
        for (const auto &f : files) {
            if (run(work, {"gh", "api", "repos/" + job.repo + "/contents/" + f.first, "--jq", ".sha"}, cancel, 1).ok) continue; // already there
            const Ran r = run(work, gh_put_file(job.repo, f.first, base64(f.second)), cancel, 2);
            if (!r.ok) return stop("The workflow could not be added: " + r.why, false);
        }
        const Ran secret = run(work, gh_set_secret(job.repo), cancel, 2, c.password);
        if (!secret.ok) return stop("The password could not be stored as a repository secret: " + secret.why, false);
        if (!run(work, {"gh", "api", "repos/" + job.repo + "/releases/tags/input", "--jq", ".id"}, cancel, 1).ok) {
            const Ran r = run(work, gh_create_release(job.repo, "input"), cancel, 2);
            if (!r.ok) return stop("The release for the parts could not be created: " + r.why, false);
        }
        finished(Stage::CreateRepo);
    }

    // Upload what is not there yet, then read every size back.
    if (needed(Stage::Upload)) {
        bool              listed_ok = false;
        std::vector<Part> listed    = list_assets(work, job.repo, "input", c, listed_ok);
        const auto        have      = [&](const std::string &name, std::uint64_t size) {
            return std::any_of(listed.begin(), listed.end(), [&](const Part &p) { return p.name == name && p.size == size; });
        };
        const int n = int(input.parts.size());
        for (int i = 0; i < n; ++i) {
            const Part &p = input.parts[std::size_t(i)];
            if (have(p.name, p.size)) continue;
            note(Stage::Upload, i + 1, n);
            const Ran r = run(work, gh_upload(job.repo, "input", (in / p.name).u8string()), cancel, 4 * 60);
            if (!r.ok) return stop("Uploading " + p.name + " stopped: " + r.why, false);
        }
        const fs::path manifest = in / "manifest.json";
        if (!have("manifest.json", file_size_or_zero(manifest))) {
            const Ran r = run(work, gh_upload(job.repo, "input", manifest.u8string()), cancel, 5);
            if (!r.ok) return stop("Uploading the manifest stopped: " + r.why, false);
        }
        listed = list_assets(work, job.repo, "input", c, listed_ok);
        if (!listed_ok) return stop("The uploaded parts could not be listed.", false);
        const std::string wrong = check_sizes(input, listed);
        if (!wrong.empty()) return stop("An uploaded part did not arrive whole: " + wrong, false);
        finished(Stage::Upload);
    }

    // Start the workflow and follow it.
    if (needed(Stage::Run)) {
        note(Stage::Run);
        if (job.run_id == 0) {
            bool dispatched = false;
            for (int i = 0; i < 6 && !dispatched && !cancel->load(); ++i) {
                dispatched = run(work, gh_dispatch(job.repo), cancel, 1).ok;
                if (!dispatched) std::this_thread::sleep_for(std::chrono::seconds(10)); // a new workflow takes a moment to appear
            }
            if (!dispatched) return stop("The packing workflow could not be started.", false);
            for (int i = 0; i < 24 && job.run_id == 0 && !cancel->load(); ++i) {
                std::this_thread::sleep_for(std::chrono::seconds(5));
                const Ran r = run(work, gh_runs(job.repo), cancel, 1);
                if (r.ok) job.run_id = run_id_from_list(r.output);
            }
            if (job.run_id == 0) return stop("The packing run did not appear.", false);
            c.save(job);
        }
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::minutes(kJobMinutes + 30);
        for (;;) {
            if (cancel->load()) return stop("", true);
            const Ran r = run(work, gh_run(job.repo, job.run_id), cancel, 1);
            RunState  state;
            if (r.ok && parse_run(r.output, state)) {
                if (state.status == "completed") break;
                Note n;
                n.stage = Stage::Run;
                for (const RunStep &s : state.steps)
                    if (s.status == "in_progress") n.step = s.name;
                c.note(n);
            }
            if (std::chrono::steady_clock::now() > deadline) return stop("The runner took longer than a hosted job may run.", false);
            for (int i = 0; i < 15 && !cancel->load(); ++i) std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        finished(Stage::Run);
    }

    // What the runner says, then the disk's parts.
    nlohmann::json result;
    if (needed(Stage::Download) || needed(Stage::Check)) {
        note(Stage::Download);
        fs::create_directories(out, ec);
        bool              listed_ok = false;
        std::vector<Part> listed    = list_assets(work, job.repo, "output", c, listed_ok);
        if (!listed_ok || listed.empty()) return stop("The runner returned nothing. Its log on GitHub shows which step stopped.", true);
        std::vector<std::string> result_files;
        for (const Part &p : listed)
            if (p.name.rfind("result.", 0) == 0) {
                const Ran r = run(work, gh_download(job.repo, "output", p.name, out.u8string()), cancel, 5);
                if (!r.ok) return stop("The runner's result could not be downloaded: " + r.why, false);
                result_files.push_back((out / p.name).u8string());
            }
        std::sort(result_files.begin(), result_files.end());
        const fs::path result_path = work / "result.json";
        if (result_files.empty() || !decrypt_parts(result_files, c.password, result_path.u8string(), Tick(), why)) return stop("The runner's result could not be read. " + why, true);
        std::string json;
        read_text(result_path, json);
        result = nlohmann::json::parse(json, nullptr, false);
        if (!result.is_object()) return stop("The runner's result could not be read.", true);
        if (!result.value("ok", false)) {
            const std::string message = result.value("message", std::string());
            return stop(message.empty() ? "The runner stopped without saying why." : "The runner stopped: " + message, true);
        }
    }
    if (needed(Stage::Download)) {
        const Ran r = run(work, gh_download(job.repo, "output", "manifest.json", out.u8string()), cancel, 5);
        std::string json;
        Manifest    output;
        if (!r.ok || !read_text(out / "manifest.json", json) || !parse_manifest(json, output, why)) return stop("The disk's manifest could not be read. " + why, false);
        bool              listed_ok = false;
        std::vector<Part> listed    = list_assets(work, job.repo, "output", c, listed_ok);
        std::string       wrong     = check_sizes(output, listed);
        if (!wrong.empty()) return stop("The runner's parts are not whole: " + wrong, false);
        const int n = int(output.parts.size());
        std::vector<Part> found;
        for (int i = 0; i < n; ++i) {
            const Part &p = output.parts[std::size_t(i)];
            if (file_size_or_zero(out / p.name) != p.size) {
                note(Stage::Download, i + 1, n);
                const Ran d = run(work, gh_download(job.repo, "output", p.name, out.u8string()), cancel, 4 * 60);
                if (!d.ok) return stop("Downloading " + p.name + " stopped: " + d.why, false);
            }
            const std::string sha = sha256_file((out / p.name).u8string(), [&](std::uint64_t) { return !cancel->load(); }, why);
            if (sha.empty()) return stop(why, false);
            found.push_back({p.name, file_size_or_zero(out / p.name), sha});
        }
        wrong = check_parts(output, found);
        if (!wrong.empty()) {
            for (const Part &p : output.parts) fs::remove(out / p.name, ec); // fetched again on Resume
            return stop("A downloaded part does not match the runner's: " + wrong, false);
        }
        finished(Stage::Download);
    }

    // Decrypt beside the folder, check against the runner's SHA-256, then
    // give the disk its name.
    if (needed(Stage::Decrypt)) {
        std::string json;
        Manifest    output;
        read_text(out / "manifest.json", json);
        if (!parse_manifest(json, output, why)) return stop(why, false);
        std::vector<std::string> files;
        for (const Part &p : output.parts) files.push_back((out / p.name).u8string());
        if (!decrypt_parts(files, c.password, partial.u8string(), ticker(c, Stage::Decrypt, result.value("disk_bytes", std::uint64_t(0))), why)) return stop(why, false);
        for (const Part &p : output.parts) fs::remove(out / p.name, ec);
        finished(Stage::Decrypt);
    }
    if (needed(Stage::Check)) {
        note(Stage::Check);
        const std::string sha = sha256_file(partial.u8string(), ticker(c, Stage::Check, file_size_or_zero(partial)), why);
        if (sha.empty()) return stop(why, false);
        if (sha != result.value("disk_sha256", std::string()) || file_size_or_zero(partial) != result.value("disk_bytes", std::uint64_t(0))) {
            fs::remove(partial, ec);
            return stop("The disk does not match the SHA-256 the runner recorded, so it was not kept.", false);
        }
        finished(Stage::Check);
    }
    if (needed(Stage::Place)) {
        note(Stage::Place);
        fs::path target = fs::u8path(job.target);
        if (fs::exists(target)) { // something took the name meanwhile: never overwrite
            std::vector<std::string> taken;
            for (const auto &e : fs::directory_iterator(target.parent_path(), ec)) taken.push_back(e.path().u8string());
            target     = fs::u8path(VirtualDisks::unique_target(target.parent_path().u8string(), fs::u8path(job.source).filename().u8string(), taken));
            job.target = target.u8string();
        }
        fs::rename(partial, target, ec);
        if (ec) return stop("The disk could not be named " + target.filename().u8string() + ".", false);
        finished(Stage::Place);
    }

    // Delete the repository and read back that it is gone.
    if (needed(Stage::CleanUp)) {
        note(Stage::CleanUp);
        std::string left;
        if (!delete_repository(job, work, c, left)) {
            job.stage   = Stage::Done;
            job.message = "The disk is ready. " + left;
            c.save(job);
            return;
        }
        fs::remove_all(work, ec);
        finished(Stage::CleanUp);
    }
    finished(Stage::Done);
}

// ---------------------------------------------------------------- dialogs

class Dialog : public DPIDialog
{
public:
    Dialog(wxWindow *parent, const wxString &title) : DPIDialog(parent, wxID_ANY, title, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE | wxRESIZE_BORDER)
    {
        SetBackgroundColour(role(MD3::Role::Surface));
        root = new wxBoxSizer(wxVERTICAL);
        root->Add(new MD3DialogCaption(this, title), 0, wxEXPAND);
        body = new wxBoxSizer(wxVERTICAL);
        root->Add(body, 1, wxEXPAND | wxALL, FromDIP(18));
        SetSizer(root);
    }
    Button *finish(const wxString &ok_label, bool with_cancel = true)
    {
        auto *row = new wxBoxSizer(wxHORIZONTAL);
        row->AddStretchSpacer(1);
        if (with_cancel) {
            auto *cancel = button(this, _L("Cancel"), 0);
            cancel->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { EndModal(wxID_CANCEL); });
            row->Add(cancel, 0, wxRIGHT, FromDIP(8));
        }
        auto *ok = button(this, ok_label, 0, Button::Variant::Filled);
        ok->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { EndModal(wxID_OK); });
        row->Add(ok, 0);
        root->Add(row, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(18));
        Fit();
        MD3DialogCaption::FinishChrome(this);
        CenterOnParent();
        wxGetApp().UpdateDlgDarkUI(this);
        return ok;
    }
    wxBoxSizer *root = nullptr, *body = nullptr;

protected:
    void on_dpi_changed(const wxRect &) override { Layout(); }
};

// GitHub's device sign-in through the GitHub CLI: the code to copy, the page
// to enter it on, the permissions asked for and why. The CLI keeps the token.
class SignInDialog : public Dialog
{
public:
    SignInDialog(wxWindow *parent, const Argv &argv) : Dialog(parent, _L("Sign in to GitHub")), m_cancel(std::make_shared<std::atomic<bool>>(false))
    {
        const int w = FromDIP(460);
        auto     *intro = text(this, Label::Body_13,
                               _L("GitHub shows a page asking for a one-time code. Copy the code below, enter it there and approve. The GitHub CLI keeps the sign-in; this app never reads it."));
        intro->Wrap(w);
        body->Add(intro, 0, wxBOTTOM, FromDIP(12));
        auto *line = new wxBoxSizer(wxHORIZONTAL);
        m_code     = new TextInput(this, _L("Waiting for the code..."), wxEmptyString, wxEmptyString, wxDefaultPosition, wxSize(FromDIP(200), -1), wxTE_READONLY);
        m_code->GetTextCtrl()->SetFont(Label::Head_16);
        line->Add(m_code, 0, wxRIGHT, FromDIP(8));
        m_copy = button(this, _L("Copy"), GlyphCopy);
        m_copy->Enable(false);
        m_copy->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
            if (wxTheClipboard->Open()) {
                wxTheClipboard->SetData(new wxTextDataObject(u8(m_found)));
                wxTheClipboard->Close();
            }
        });
        line->Add(m_copy, 0, wxRIGHT, FromDIP(8));
        auto *page = button(this, _L("Open the GitHub page"), GlyphOpen);
        page->Bind(wxEVT_BUTTON, [](wxCommandEvent &) { wxLaunchDefaultBrowser(kDevicePage); });
        line->Add(page, 0);
        body->Add(line, 0, wxBOTTOM, FromDIP(6));
        body->Add(text(this, Label::Body_12, u8(kDevicePage), true), 0, wxBOTTOM, FromDIP(12));

        body->Add(text(this, Label::Head_14, _L("Permissions asked for")), 0, wxBOTTOM, FromDIP(4));
        const wxString reasons[] = {_L("repo: to create the temporary public repository and its releases"),
                                    _L("workflow: to add the packing workflow to it"),
                                    _L("delete_repo: to delete it when the job ends")};
        for (const wxString &r : reasons) {
            auto *l = text(this, Label::Body_13, wxString(wxUniChar(0x2022)) + " " + r);
            l->Wrap(w);
            body->Add(l, 0, wxBOTTOM, FromDIP(2));
        }
        m_state = text(this, Label::Body_13, _L("Starting the GitHub CLI..."), true);
        m_state->Wrap(w);
        body->Add(m_state, 0, wxTOP, FromDIP(12));

        auto *row    = new wxBoxSizer(wxHORIZONTAL);
        row->AddStretchSpacer(1);
        auto *cancel = button(this, _L("Cancel"), GlyphCancel);
        cancel->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
            m_cancel->store(true);
            EndModal(wxID_CANCEL);
        });
        row->Add(cancel, 0);
        root->Add(row, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(18));
        Fit();
        MD3DialogCaption::FinishChrome(this);
        CenterOnParent();
        wxGetApp().UpdateDlgDarkUI(this);

        // The CLI's lines go to a log file as they come, so the code shows
        // while it waits for the approval.
        const fs::path folder = fs::u8path(data_dir()) / "remote-quick-pack";
        std::error_code ec;
        fs::create_directories(folder, ec);
        m_log = folder / "sign-in.log";
        fs::remove(m_log, ec);
        std::string args;
        for (std::size_t i = 1; i < argv.size(); ++i) args += " " + VirtualDisks::ps_quote(argv[i]);
        const std::string script = "$ErrorActionPreference = 'Continue'\n$log = " + VirtualDisks::ps_quote(m_log.u8string()) + "\n" + "'' | & gh" + args +
                                   " 2>&1 | ForEach-Object { Add-Content -LiteralPath $log -Value \"$_\" -Encoding UTF8 }\nexit $LASTEXITCODE\n";
        auto cancel_flag = m_cancel;
        auto done        = m_done;
        auto ok          = m_ok;
        std::thread([folder, script, cancel_flag, done, ok]() {
            const Ran r = powershell(folder, "sign-in.ps1", script, cancel_flag.get(), 15);
            *ok         = r.ok;
            done->store(true);
        }).detach();
        m_timer.Bind(wxEVT_TIMER, [this](wxTimerEvent &) { poll(); });
        m_timer.Start(500);
    }
    ~SignInDialog() override
    {
        m_timer.Stop();
        m_cancel->store(true);
    }

private:
    void poll()
    {
        std::string log;
        read_text(m_log, log);
        const std::string code = device_code(log);
        if (!code.empty() && code != m_found) {
            m_found = code;
            m_code->GetTextCtrl()->SetValue(u8(code));
            m_copy->Enable(true);
            m_state->SetLabel(_L("Waiting for you to approve on GitHub..."));
        }
        if (m_done->load()) {
            m_timer.Stop();
            EndModal(*m_ok ? wxID_OK : wxID_ABORT);
        }
    }

    std::shared_ptr<std::atomic<bool>> m_cancel;
    std::shared_ptr<std::atomic<bool>> m_done = std::make_shared<std::atomic<bool>>(false);
    std::shared_ptr<bool>              m_ok   = std::make_shared<bool>(false);
    fs::path                           m_log;
    std::string                        m_found;
    wxTimer                            m_timer;
    TextInput                         *m_code  = nullptr;
    Button                            *m_copy  = nullptr;
    Label                             *m_state = nullptr;
};

} // namespace

// ---------------------------------------------------------------- the panel

void RemoteQuickPackPanel::open()
{
    if (MainFrame *frame = wxGetApp().mainframe)
        frame->open_service("remote-quick-pack", _L("Remote Quick pack"), [](wxWindow *parent) { return new RemoteQuickPackPanel(parent); });
}

void RemoteQuickPackPanel::open_with(const std::string &folder)
{
    if (MainFrame *frame = wxGetApp().mainframe)
        if (auto *panel = dynamic_cast<RemoteQuickPackPanel *>(
                frame->open_service("remote-quick-pack", _L("Remote Quick pack"), [](wxWindow *parent) { return new RemoteQuickPackPanel(parent); })))
            panel->set_folder(folder);
}

RemoteQuickPackPanel::RemoteQuickPackPanel(wxWindow *parent)
    : wxPanel(parent, wxID_ANY), m_cancel(std::make_shared<std::atomic<bool>>(false)), m_alive(std::make_shared<bool>(true))
{
    SetName("remote-quick-pack");
    SetBackgroundColour(role(MD3::Role::Surface));
    m_windows = VirtualDisks::find_routes().windows;
    load_jobs();
    build();
    refresh_jobs();
    update();
    if (m_windows) check_account();
}

RemoteQuickPackPanel::~RemoteQuickPackPanel()
{
    *m_alive = false;
    m_cancel->store(true);
}

std::string RemoteQuickPackPanel::jobs_path() const { return (fs::u8path(data_dir()) / "remote-quick-pack" / "jobs.json").u8string(); }

void RemoteQuickPackPanel::load_jobs()
{
    std::string json;
    if (read_text(fs::u8path(jobs_path()), json)) parse_jobs(json, m_jobs);
    // A job that was running when the app closed stopped where it was.
    for (Job &j : m_jobs)
        if (!stage_ended(j.stage) && j.message.empty()) j.message = "The app closed while this job ran. Resume continues it.";
}

void RemoteQuickPackPanel::save_jobs() const { write_text(fs::u8path(jobs_path()), jobs_json(m_jobs)); }

void RemoteQuickPackPanel::store(const Job &job)
{
    auto it = std::find_if(m_jobs.begin(), m_jobs.end(), [&](const Job &j) { return j.id == job.id; });
    if (it == m_jobs.end())
        m_jobs.insert(m_jobs.begin(), job);
    else
        *it = job;
    save_jobs();
    refresh_jobs();
}

int RemoteQuickPackPanel::job_index() const
{
    const int row = m_job_list->GetSelectedRow();
    return row >= 0 && row < int(m_jobs.size()) ? row : -1;
}

void RemoteQuickPackPanel::build()
{
    const int pad  = FromDIP(MD3::Metrics::active().padding);
    auto     *root = new wxBoxSizer(wxVERTICAL);
    auto     *page = new MD3ScrolledWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL | wxBORDER_NONE);
    page->SetBackgroundColour(GetBackgroundColour());
    page->SetScrollRate(0, FromDIP(12));
    auto     *col  = new wxBoxSizer(wxVERTICAL);
    const int wrap = FromDIP(720);

    col->Add(text(page, Label::Head_20, _L("Remote Quick pack")), 0);
    auto *sub = text(page, Label::Body_13,
                     _L("Quick pack on a GitHub-hosted Windows runner: the folder goes there encrypted, is packed into a VHDX and comes back encrypted, checked by SHA-256 and placed beside the folder. Your files are never moved or changed."),
                     true);
    sub->Wrap(wrap);
    col->Add(sub, 0, wxTOP | wxBOTTOM, FromDIP(4));

    // Account.
    col->Add(text(page, Label::Head_14, _L("GitHub account")), 0, wxTOP, FromDIP(12));
    m_account = text(page, Label::Body_13, wxString(), true);
    col->Add(m_account, 0, wxTOP | wxBOTTOM, FromDIP(4));
    auto *account_ops = new wxWrapSizer(wxHORIZONTAL);
    m_sign_in         = button(page, _L("Sign in..."), GlyphLogin, Button::Variant::Tonal);
    m_sign_in->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { sign_in(); });
    m_sign_out = button(page, _L("Sign out..."), GlyphLogout);
    m_sign_out->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { sign_out(); });
    auto *again = button(page, _L("Check again"), GlyphRefresh, Button::Variant::Text);
    again->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { check_account(); });
    for (Button *b : {m_sign_in, m_sign_out, again}) account_ops->Add(b, 0, wxRIGHT | wxTOP, FromDIP(6));
    col->Add(account_ops, 0, wxEXPAND);

    // Folder and limits.
    col->Add(text(page, Label::Head_14, _L("Folder")), 0, wxTOP, FromDIP(16));
    auto *line = new wxBoxSizer(wxHORIZONTAL);
    m_path     = new TextInput(page, wxEmptyString, wxEmptyString, wxEmptyString, wxDefaultPosition, wxSize(FromDIP(420), -1), wxTE_READONLY);
    line->Add(m_path, 1, wxRIGHT | wxALIGN_CENTER_VERTICAL, FromDIP(8));
    auto *pick = button(page, _L("Browse..."), GlyphFolder);
    pick->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { browse(); });
    line->Add(pick, 0, wxALIGN_CENTER_VERTICAL);
    col->Add(line, 0, wxEXPAND | wxTOP, FromDIP(4));
    m_limits = new MD3DataViewListCtrl(page, wxID_ANY, wxDefaultPosition, wxSize(-1, FromDIP(170)), wxDV_ROW_LINES | wxDV_SINGLE);
    m_limits->SetName(_L("Limits"));
    m_limits->AppendTextColumn(_L("Limit"), wxDATAVIEW_CELL_INERT, FromDIP(300), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_limits->AppendTextColumn(_L("Available"), wxDATAVIEW_CELL_INERT, FromDIP(200), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_limits->AppendTextColumn(_L("This job needs"), wxDATAVIEW_CELL_INERT, FromDIP(150), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_limits->AppendTextColumn(_L("Fits"), wxDATAVIEW_CELL_INERT, FromDIP(60), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    col->Add(m_limits, 0, wxEXPAND | wxTOP, FromDIP(8));
    m_summary = text(page, Label::Body_13, wxString());
    col->Add(m_summary, 0, wxTOP, FromDIP(6));
    m_public = text(page, Label::Body_13,
                    _L("While the job runs, its repository is public. It holds only encrypted parts, the workflow and its scripts, and its log shows only counts, sizes, steps and timings. It is deleted when the job ends."),
                    true);
    m_public->Wrap(wrap);
    col->Add(m_public, 0, wxTOP, FromDIP(6));
    m_start = button(page, _L("Start..."), GlyphStart, Button::Variant::Filled);
    m_start->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { start(); });
    col->Add(m_start, 0, wxTOP, FromDIP(8));

    // Jobs.
    col->Add(text(page, Label::Head_14, _L("Jobs")), 0, wxTOP, FromDIP(16));
    m_job_list = new MD3DataViewListCtrl(page, wxID_ANY, wxDefaultPosition, wxSize(-1, FromDIP(150)), wxDV_ROW_LINES | wxDV_SINGLE);
    m_job_list->SetName(_L("Jobs"));
    m_job_list->AppendTextColumn(_L("Folder"), wxDATAVIEW_CELL_INERT, FromDIP(220), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_job_list->AppendTextColumn(_L("Stage"), wxDATAVIEW_CELL_INERT, FromDIP(200), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_job_list->AppendTextColumn(_L("Repository"), wxDATAVIEW_CELL_INERT, FromDIP(240), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_job_list->Bind(wxEVT_DATAVIEW_SELECTION_CHANGED, [this](wxDataViewEvent &) { update(); });
    col->Add(m_job_list, 0, wxEXPAND | wxTOP, FromDIP(4));
    auto *job_ops   = new wxWrapSizer(wxHORIZONTAL);
    const auto add  = [&](const wxString &label, std::uint32_t glyph, std::function<void()> fn) {
        auto *b = button(page, label, glyph);
        b->Bind(wxEVT_BUTTON, [fn](wxCommandEvent &) { fn(); });
        job_ops->Add(b, 0, wxRIGHT | wxTOP, FromDIP(6));
        m_job_buttons.push_back(b);
    };
    add(_L("Resume"), GlyphResume, [this]() { resume(); });
    add(_L("Delete the repository..."), GlyphDelete, [this]() { delete_repo(); });
    add(_L("Open the repository page"), GlyphOpen, [this]() {
        const int i = job_index();
        if (i >= 0 && !m_jobs[std::size_t(i)].repo.empty()) wxLaunchDefaultBrowser(u8("https://github.com/" + m_jobs[std::size_t(i)].repo));
    });
    add(_L("Show the disk"), GlyphFolder, [this]() {
        const int i = job_index();
        if (i >= 0) desktop_open_any_folder(fs::u8path(m_jobs[std::size_t(i)].target).parent_path().u8string());
    });
    col->Add(job_ops, 0, wxEXPAND);
    m_status_label = text(page, Label::Body_13, wxString(), true);
    col->Add(m_status_label, 0, wxTOP, FromDIP(8));

    page->SetSizer(col);
    root->Add(page, 1, wxEXPAND | wxALL, pad);

    m_running_bar = new wxPanel(this);
    m_running_bar->SetBackgroundColour(role(MD3::Role::SecondaryContainer));
    auto *bar       = new wxBoxSizer(wxHORIZONTAL);
    m_running_what  = new Label(m_running_bar, Label::Head_14, wxString());
    m_cancel_button = button(m_running_bar, _L("Cancel"), GlyphCancel);
    m_cancel_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { cancel_job(); });
    bar->Add(m_running_what, 1, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(10));
    bar->Add(m_cancel_button, 0, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(8));
    m_running_bar->SetSizer(bar);
    m_running_bar->Hide();
    root->Add(m_running_bar, 0, wxEXPAND);
    SetSizer(root);
}

void RemoteQuickPackPanel::refresh_jobs()
{
    const int selected = m_job_list->GetSelectedRow();
    m_job_list->DeleteAllItems();
    for (const Job &j : m_jobs) {
        wxVector<wxVariant> cells;
        cells.push_back(u8(fs::u8path(j.source).filename().u8string()));
        wxString stage = stage_label(j.stage);
        if (j.stage != Stage::Done && j.stage != Stage::Failed && j.stage != Stage::Cancelled && j.stage != Stage::Planned)
            stage = wxString::Format(_L("Stopped after: %s"), stage);
        cells.push_back(stage);
        wxString repo = u8(j.repo);
        if (j.repo_created) repo += j.repo_deleted ? " (" + _L("deleted") + ")" : " (" + _L("still there") + ")";
        cells.push_back(repo);
        m_job_list->AppendItem(cells);
    }
    if (selected >= 0 && selected < int(m_jobs.size())) m_job_list->SelectRow(unsigned(selected));
}

void RemoteQuickPackPanel::update()
{
    if (!m_windows)
        m_account->SetLabel(_L("Remote Quick pack needs Windows."));
    else if (!m_checked)
        m_account->SetLabel(_L("Checking the GitHub CLI..."));
    else if (!m_have_gh)
        m_account->SetLabel(_L("The GitHub CLI (gh) was not found. Install it from cli.github.com, then choose Check again."));
    else if (m_login.empty())
        m_account->SetLabel(_L("Not signed in. Signing in uses a one-time code on GitHub's own page."));
    else if (!m_missing_scopes.empty()) {
        std::string scopes;
        for (const std::string &s : m_missing_scopes) scopes += (scopes.empty() ? "" : ", ") + s;
        m_account->SetLabel(wxString::Format(_L("Signed in as %s, without the permissions %s. Sign in again to add them."), u8(m_login), u8(scopes)));
    } else
        m_account->SetLabel(wxString::Format(_L("Signed in as %s. Jobs run under this account."), u8(m_login)));
    m_account->Wrap(FromDIP(720));
    const bool signed_in = m_have_gh && !m_login.empty();
    m_sign_in->Enable(m_windows && m_have_gh && !m_running && (m_login.empty() || !m_missing_scopes.empty()));
    m_sign_out->Enable(m_windows && signed_in && !m_running);

    m_path->GetTextCtrl()->SetValue(u8(m_folder));
    m_limits->DeleteAllItems();
    bool fits = false;
    if (m_measured) {
        const Need need = estimate(m_bytes, m_files, VirtualDisks::pack_size(m_bytes, m_files));
        const std::vector<LimitCheck> checks = check_limits(need, VirtualDisks::free_space(data_dir()), VirtualDisks::free_space(m_folder));
        const wxString                names[] = {_L("Free space on the runner's work drive"), _L("Time on the runner"), _L("Largest release file"),
                                  _L("Free space for the work folder on this computer"), _L("Free space beside the folder for the new disk")};
        fits = true;
        for (std::size_t i = 0; i < checks.size(); ++i) {
            wxVector<wxVariant> cells;
            cells.push_back(i < 5 ? names[i] : u8(checks[i].limit));
            cells.push_back(u8(checks[i].have));
            cells.push_back(u8(checks[i].need));
            cells.push_back(checks[i].ok ? _L("Yes") : _L("No"));
            m_limits->AppendItem(cells);
            fits = fits && checks[i].ok;
        }
        m_summary->SetLabel(wxString::Format(_L("%d files, %s. %d parts up, %d parts back, about %d minutes on the runner."), int(m_files),
                                             u8(VirtualDisks::size_text(m_bytes)), need.parts_in, need.parts_out, need.minutes) +
                            (fits ? wxString() : "\n" + _L("This folder does not fit these limits, so the job cannot start.")));
        m_summary->SetForegroundColour(fits ? role(MD3::Role::OnSurface) : role(MD3::Role::Error));
    } else
        m_summary->SetLabel(m_folder.empty() ? _L("Choose a folder to see the limits it is checked against.") : _L("Measuring the folder..."));
    m_summary->Wrap(FromDIP(720));
    m_start->Enable(m_windows && signed_in && m_missing_scopes.empty() && m_measured && fits && !m_running);

    const int  i        = job_index();
    const Job *job      = i >= 0 ? &m_jobs[std::size_t(i)] : nullptr;
    const bool resumable = job && !stage_ended(job->stage);
    const bool failed_with_repo = job && job->stage == Stage::Failed && job->repo_created && !job->repo_deleted;
    m_job_buttons[0]->Enable(m_windows && signed_in && !m_running && (resumable || failed_with_repo));
    m_job_buttons[1]->Enable(m_windows && m_have_gh && !m_running && job && job->repo_created && !job->repo_deleted && may_delete(m_jobs, job->repo));
    m_job_buttons[2]->Enable(job && job->repo_created && !job->repo_deleted);
    m_job_buttons[3]->Enable(job && job->stage == Stage::Done);
    wxString status = u8(m_status);
    if (job && !job->message.empty()) status = u8(job->message);
    m_status_label->SetLabel(status);
    m_status_label->Wrap(FromDIP(720));
    Layout();
}

void RemoteQuickPackPanel::set_running(bool running, const wxString &what)
{
    m_running = running;
    m_running_what->SetLabel(what);
    m_cancel_button->Enable(running);
    m_running_bar->Show(running);
    update();
}

// ---------------------------------------------------------------- the account

void RemoteQuickPackPanel::check_account()
{
    std::shared_ptr<bool> alive  = m_alive;
    const fs::path        folder = fs::u8path(data_dir()) / "remote-quick-pack";
    std::error_code       ec;
    fs::create_directories(folder, ec);
    std::thread([this, alive, folder]() {
        const bool        have = run(folder, gh_version(), nullptr, 1).ok;
        const Ran         user = have ? run(folder, gh_user(), nullptr, 1) : Ran();
        const std::string login = user.ok ? login_from_user(user.output) : std::string();
        const std::vector<std::string> missing = user.ok ? missing_scopes(scopes_from_headers(user.output)) : std::vector<std::string>();
        wxTheApp->CallAfter([this, alive, have, login, missing]() {
            if (!*alive) return;
            m_checked        = true;
            m_have_gh        = have;
            m_login          = login;
            m_missing_scopes = missing;
            update();
        });
    }).detach();
}

void RemoteQuickPackPanel::sign_in()
{
    const Argv   argv = m_login.empty() ? gh_login() : gh_refresh(m_missing_scopes);
    SignInDialog d(this, argv);
    const int    answer = d.ShowModal();
    if (answer == wxID_ABORT) m_status = into_u8(_L("Signing in did not finish. Try again, or sign in with gh auth login in a terminal."));
    if (answer == wxID_OK) m_status.clear();
    check_account();
}

void RemoteQuickPackPanel::sign_out()
{
    MessageDialog ask(this,
                      wxString::Format(_L("Sign %s out of the GitHub CLI on this computer? Anything else that uses the GitHub CLI here is signed out too."), u8(m_login)),
                      _L("Sign out"), wxYES_NO | wxNO_DEFAULT);
    if (ask.ShowModal() != wxID_YES) return;
    const fs::path folder = fs::u8path(data_dir()) / "remote-quick-pack";
    std::shared_ptr<bool> alive = m_alive;
    std::thread([this, alive, folder]() {
        run(folder, gh_logout(), nullptr, 1);
        wxTheApp->CallAfter([this, alive]() {
            if (*alive) check_account();
        });
    }).detach();
}

// ---------------------------------------------------------------- the folder

void RemoteQuickPackPanel::browse()
{
    wxDirDialog d(this, _L("Choose the folder to pack"));
    if (d.ShowModal() == wxID_OK) set_folder(into_u8(d.GetPath()));
}

void RemoteQuickPackPanel::set_folder(const std::string &folder)
{
    m_folder   = folder;
    m_measured = false;
    update();
    measure();
}

void RemoteQuickPackPanel::measure()
{
    if (m_folder.empty()) return;
    std::shared_ptr<bool> alive  = m_alive;
    const std::string     folder = m_folder;
    std::thread([this, alive, folder]() {
        const VirtualDisks::FolderStats s = VirtualDisks::folder_stats(folder);
        wxTheApp->CallAfter([this, alive, folder, s]() {
            if (!*alive || folder != m_folder) return;
            m_bytes    = s.bytes;
            m_files    = s.files;
            m_measured = true;
            m_status   = s.complete ? std::string() : into_u8(_L("Some folders could not be read and are left out."));
            update();
        });
    }).detach();
}

// ---------------------------------------------------------------- jobs

void RemoteQuickPackPanel::start()
{
    if (m_running || !m_measured) return;
    const fs::path      src  = fs::u8path(m_folder);
    const std::uint64_t vhdx = VirtualDisks::pack_size(m_bytes, m_files);

    std::array<std::uint8_t, 16> id{};
    std::array<std::uint8_t, 6>  name{};
    if (!random_bytes(id.data(), id.size()) || !random_bytes(name.data(), name.size())) return;
    std::vector<std::string> taken;
    std::error_code          ec;
    for (const auto &e : fs::directory_iterator(src.parent_path(), ec)) taken.push_back(e.path().u8string());

    Job job;
    job.id           = job_id(id);
    job.owner        = m_login;
    job.repo         = m_login + "/" + repo_name(name);
    job.source       = m_folder;
    job.target       = VirtualDisks::unique_target(src.parent_path().u8string(), src.filename().u8string(), taken);
    job.work         = (fs::u8path(data_dir()) / "remote-quick-pack" / job.id).u8string();
    job.source_bytes = m_bytes;
    job.source_files = m_files;
    job.vhdx_bytes   = vhdx;
    job.started      = (long long) std::time(nullptr);

    // What goes public, and on whose account, before anything is made.
    Dialog d(this, _L("Start Remote Quick pack?"));
    const int w     = FromDIP(480);
    const auto line = [&](const wxString &t) {
        auto *l = text(&d, Label::Body_13, wxString(wxUniChar(0x2022)) + " " + t);
        l->Wrap(w);
        d.body->Add(l, 0, wxBOTTOM, FromDIP(6));
    };
    line(wxString::Format(_L("A new public repository, %s, is created on the GitHub account %s."), u8(job.repo), u8(m_login)));
    line(_L("Anyone can see it while the job runs: the workflow, its scripts, the encrypted parts and a log of counts, sizes, steps and timings. No file, folder or computer name is in it."));
    line(_L("The password that encrypts the parts is made on this computer and stored only as a secret of that repository."));
    line(wxString::Format(_L("The disk comes back as %s beside the folder. Nothing is overwritten."), u8(fs::u8path(job.target).filename().u8string())));
    line(_L("The repository is deleted when the job ends, and the app reads back that it is gone. Hosted runner minutes count toward the account's usage."));
    auto *agree = new ::CheckBox(&d);
    auto *row   = new wxBoxSizer(wxHORIZONTAL);
    row->Add(agree, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(8));
    row->Add(text(&d, Label::Body_13, _L("I understand that this repository is public while the job runs")), 0, wxALIGN_CENTER_VERTICAL);
    d.body->Add(row, 0, wxTOP, FromDIP(8));
    Button *ok = d.finish(_L("Start"));
    ok->Enable(false);
    agree->Bind(wxEVT_TOGGLEBUTTON, [agree, ok](wxCommandEvent &e) {
        ok->Enable(agree->GetValue());
        e.Skip();
    });
    if (d.ShowModal() != wxID_OK || !agree->GetValue()) return;

    store(job);
    m_job_list->SelectRow(0);
    run_job(job);
}

void RemoteQuickPackPanel::resume()
{
    const int i = job_index();
    if (i < 0 || m_running) return;
    Job job = m_jobs[std::size_t(i)];
    if (job.owner != m_login) {
        MessageDialog(this, wxString::Format(_L("This job runs under %s. Sign in as %s to resume it."), u8(job.owner), u8(job.owner)), _L("Remote Quick pack"), wxOK).ShowModal();
        return;
    }
    // A stopped job starts again after the last stage that finished.
    if (stage_ended(job.stage)) job.stage = job.reached;
    job.message.clear();
    run_job(job);
}

void RemoteQuickPackPanel::run_job(Job job)
{
    std::string seed, error;
    if (!load_or_create_seed(seed, error)) {
        MessageDialog(this, u8(error), _L("Remote Quick pack"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }
    m_cancel->store(false);
    set_running(true, stage_label(next_stage(job.stage)));

    Context c;
    c.password = password_for(seed, job.id);
    {
        // Names that must not reach the public repository.
        c.private_words.push_back(fs::u8path(job.source).filename().u8string());
        c.private_words.push_back(into_u8(wxGetHostName()));
        c.private_words.push_back(into_u8(wxGetUserId()));
        c.private_words.push_back(into_u8(wxGetUserName()));
    }
    c.cancel = m_cancel;
    std::shared_ptr<bool> alive = m_alive;
    c.save                      = [this, alive](const Job &j) {
        wxTheApp->CallAfter([this, alive, j]() {
            if (!*alive) return;
            store(j);
            if (stage_ended(j.stage)) {
                set_running(false);
                LocalTools::record_activity("remote-quick-pack", L("Packed on GitHub"), fs::u8path(j.source).filename().u8string(),
                                            j.stage == Stage::Done ? "Done" : j.stage == Stage::Cancelled ? "Cancelled" : "Failed");
            } else
                set_running(true, stage_label(next_stage(j.stage)));
        });
    };
    c.note = [this, alive](const Note &n) {
        wxTheApp->CallAfter([this, alive, n]() {
            if (!*alive || !m_running) return;
            wxString what = stage_label(n.stage);
            if (n.parts > 0) what = wxString::Format(_L("%s: part %d of %d"), what, n.part, n.parts);
            if (n.total > 0) what += wxString::Format(" (%s / %s)", u8(VirtualDisks::size_text(n.done)), u8(VirtualDisks::size_text(n.total)));
            if (!n.step.empty()) what = wxString::Format(_L("%s: %s"), what, u8(n.step));
            m_running_what->SetLabel(what);
            m_running_bar->Layout();
        });
    };
    std::thread([job, c]() { work_job(job, c); }).detach();
}

void RemoteQuickPackPanel::cancel_job()
{
    MessageDialog ask(this, _L("Cancel this job? The temporary repository is deleted and nothing is placed beside the folder."), _L("Cancel the job"),
                      wxYES_NO | wxNO_DEFAULT);
    ask.SetButtonLabel(wxID_YES, _L("Cancel the job"), true);
    ask.SetButtonLabel(wxID_NO, _L("Keep going"));
    if (ask.ShowModal() == wxID_YES) m_cancel->store(true);
}

void RemoteQuickPackPanel::delete_repo()
{
    const int i = job_index();
    if (i < 0 || m_running) return;
    Job job = m_jobs[std::size_t(i)];
    if (!may_delete(m_jobs, job.repo)) return; // only a repository this app made
    MessageDialog ask(this, wxString::Format(_L("Delete the temporary repository %s? The job cannot be resumed after this."), u8(job.repo)),
                      _L("Delete the repository"), wxYES_NO | wxNO_DEFAULT | wxICON_WARNING);
    if (ask.ShowModal() != wxID_YES) return;
    set_running(true, _L("Deleting the temporary repository"));
    std::shared_ptr<bool> alive = m_alive;
    std::thread([this, alive, job]() mutable {
        Context c;
        c.cancel = std::make_shared<std::atomic<bool>>(false);
        std::vector<Job> saved;
        c.save = [&saved](const Job &j) { saved.push_back(j); };
        std::string why;
        const fs::path work = fs::u8path(data_dir()) / "remote-quick-pack";
        const bool ok = delete_repository(job, work, c, why);
        if (ok && !stage_ended(job.stage)) job.stage = Stage::Cancelled;
        job.message = ok ? std::string() : why;
        if (ok) {
            std::error_code ec;
            fs::remove_all(fs::u8path(job.work), ec);
        }
        wxTheApp->CallAfter([this, alive, job]() {
            if (!*alive) return;
            set_running(false);
            store(job);
            update();
        });
    }).detach();
}

}}} // namespace Slic3r::GUI::RemoteQuickPack
