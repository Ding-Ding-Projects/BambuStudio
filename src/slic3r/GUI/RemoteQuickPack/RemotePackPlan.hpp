#ifndef slic3r_GUI_RemoteQuickPack_RemotePackPlan_hpp_
#define slic3r_GUI_RemoteQuickPack_RemotePackPlan_hpp_

// Remote Quick pack: the same job as Quick pack (one new VHDX beside the
// folder, sized to fit, every file checked by SHA-256, nothing overwritten,
// moved or deleted), with the packing done on a GitHub-hosted Windows runner
// instead of this computer.
//
// The folder is zipped here, encrypted (format below), cut into parts of at
// most kPartBytes and uploaded as release files of a new temporary public
// repository that holds only the packing workflow and those parts. The
// runner checks and decrypts the parts, packs, encrypts the disk with the
// same password and uploads it in parts. This computer downloads them,
// checks each size and SHA-256, decrypts, checks the disk and places it,
// then deletes the repository and reads back that it is gone.
//
// Encrypted stream format "PKGCM01" (AES-256-GCM in chunks, 1 MiB by default):
//   header  "PKGCM01\n" | salt (16) | PBKDF2 iterations (u32 LE) |
//           chunk size (u32 LE) | nonce prefix (8)                 40 bytes
//   record  length (u32 LE, at most the chunk size) | ciphertext | tag (16)
//   key     PBKDF2-HMAC-SHA256(password, salt, iterations), 32 bytes
//   nonce   nonce prefix | record index (u32 BE)
//   AAD     header | record index (u64 LE) | 1 on the last record, else 0
// An empty input is one empty last record. A missing, reordered, cut short
// or changed record fails its tag. The runner side is the same format in
// PowerShell (crypto_ps1).
//
// This file is the pure part: sizes and limits, names, the part manifest,
// the job records, the gh commands, and the files the temporary repository
// holds. Encryption itself is RemotePackCrypto.

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace Slic3r { namespace GUI { namespace RemoteQuickPack {

constexpr std::uint64_t kMiB          = 1024ull * 1024;
constexpr std::uint64_t kGiB          = 1024ull * kMiB;
constexpr std::uint64_t kPartBytes    = 1536ull * kMiB;   // PART_BYTES: each uploaded part, under the release file limit
constexpr std::uint64_t kReleaseLimit = 2ull * kGiB;       // the largest file a release takes
constexpr std::uint64_t kRunnerMinimumFree = 14ull * 1000 * 1000 * 1000; // a hosted runner's guaranteed work space
constexpr int           kJobMinutes   = 360;               // a hosted job's time limit
constexpr int           kPlanMinutes  = 330;               // what a plan may use, leaving room to upload
constexpr std::uint32_t kChunkBytes   = 1u << 20;
constexpr std::uint32_t kIterations   = 200000;
constexpr std::size_t   kHeaderBytes  = 40;
constexpr std::size_t   kRecordExtra  = 4 + 16;

// ---------------------------------------------------------------- sizes and limits

std::uint64_t encrypted_size(std::uint64_t plain, std::uint32_t chunk = kChunkBytes);
std::uint64_t zip_size(std::uint64_t bytes, std::uint64_t files); // stored (no compression), Zip64
int           part_count(std::uint64_t bytes, std::uint64_t part_bytes = kPartBytes);
// [offset, size) of every part of a stream of `total` bytes.
std::vector<std::pair<std::uint64_t, std::uint64_t>> part_ranges(std::uint64_t total, std::uint64_t part_bytes = kPartBytes);

struct Need
{
    std::uint64_t source_bytes = 0, source_files = 0;
    std::uint64_t zip = 0;        // the folder zipped here
    std::uint64_t input = 0;      // encrypted zip, uploaded
    std::uint64_t vhdx = 0;       // the packed disk, at most
    std::uint64_t output = 0;     // encrypted disk, downloaded
    std::uint64_t runner_peak = 0;
    std::uint64_t local_peak = 0; // in the work folder on this computer
    int           parts_in = 0, parts_out = 0;
    int           minutes = 0;    // estimated runner time
};
// vhdx_bytes is Quick pack's fitted size for the folder.
Need estimate(std::uint64_t source_bytes, std::uint64_t source_files, std::uint64_t vhdx_bytes);

struct LimitCheck
{
    std::string limit; // what it is
    std::string have;  // what there is
    std::string need;  // what this job takes
    bool        ok = true;
};
// work_free: free space where the work folder is; target_free: free space
// beside the folder, where the disk is placed.
std::vector<LimitCheck> check_limits(const Need &need, std::uint64_t work_free, std::uint64_t target_free, std::uint64_t part_bytes = kPartBytes);
std::string             refusal(const std::vector<LimitCheck> &checks); // empty when every limit holds
std::string             gb(std::uint64_t bytes);                         // "1.5 GB", "312 MB"

// ---------------------------------------------------------------- names

std::string hex(const std::uint8_t *bytes, std::size_t count);
std::string job_id(const std::array<std::uint8_t, 16> &random);   // 32 hex digits
std::string repo_name(const std::array<std::uint8_t, 6> &random); // "pack-job-3f9a1c0b7e22"
std::string repo_description();                                   // the same for every job
std::string part_name(int index);                                 // "part.001"
// True when none of the private words (file, folder and computer names)
// appears in text, ignoring case. Names shorter than three characters are
// not checked, they would match anything.
bool neutral(const std::string &text, const std::vector<std::string> &private_words);

// ---------------------------------------------------------------- parts

struct Part
{
    std::string   name;
    std::uint64_t size = 0;
    std::string   sha256; // lower-case hex
};

struct Manifest
{
    std::string       format = "PKGCM01";
    std::uint64_t     total  = 0;
    std::string       sha256; // of the whole encrypted stream
    std::vector<Part> parts;
};

std::string manifest_json(const Manifest &m);
bool        parse_manifest(const std::string &json, Manifest &m, std::string &error);
// What is wrong with the parts found against the manifest, empty when they
// match: a missing, extra, short, long or changed part, or parts out of
// order. found is in the order the parts will be joined.
std::string check_parts(const Manifest &expected, const std::vector<Part> &found);
// Sizes only (a release lists sizes, not hashes).
std::string check_sizes(const Manifest &expected, const std::vector<Part> &listed);

// ---------------------------------------------------------------- the job

enum class Stage { Planned, Zip, Encrypt, CreateRepo, Upload, Run, Download, Decrypt, Check, Place, CleanUp, Done, Failed, Cancelled };
const char *stage_id(Stage s);
Stage       parse_stage(const std::string &id);
const char *stage_name(Stage s); // "Encrypting", plain English, the panel translates it
bool        stage_ended(Stage s);

struct Job
{
    std::string   id;           // job_id, also the password's input
    std::string   owner;        // the signed-in account
    std::string   repo;         // owner/name
    std::string   source;       // folder, UTF-8
    std::string   target;       // the new VHDX beside it
    std::string   work;         // work folder on this computer
    std::uint64_t source_bytes = 0, source_files = 0, vhdx_bytes = 0;
    Stage         stage        = Stage::Planned; // the last stage that finished, or Done, Failed or Cancelled
    Stage         reached      = Stage::Planned; // the last stage that finished; Resume starts after it
    bool          repo_created = false;
    bool          repo_deleted = false;
    long long     run_id       = 0;
    std::string   message;      // why it stopped, when it did
    long long     started      = 0; // seconds since 1970
};

std::string jobs_json(const std::vector<Job> &jobs);
bool        parse_jobs(const std::string &json, std::vector<Job> &jobs);
// The jobs whose temporary repository still exists or whose work is not done.
std::vector<const Job *> open_jobs(const std::vector<Job> &jobs);
// Only a repository this app recorded as its own may be deleted.
bool may_delete(const std::vector<Job> &jobs, const std::string &repo);

// ---------------------------------------------------------------- gh

using Argv = std::vector<std::string>;
const std::vector<std::string> &needed_scopes(); // repo, workflow, delete_repo
Argv gh_version();
Argv gh_user();                                   // gh api -i user: headers carry the scopes
Argv gh_login();                                  // device flow, asks for needed_scopes
Argv gh_refresh(const std::vector<std::string> &missing);
Argv gh_logout();
Argv gh_create_repo(const std::string &repo);
Argv gh_put_file(const std::string &repo, const std::string &path, const std::string &base64);
Argv gh_set_secret(const std::string &repo);      // the value goes on standard input
Argv gh_create_release(const std::string &repo, const std::string &tag);
Argv gh_upload(const std::string &repo, const std::string &tag, const std::string &file);
Argv gh_list_assets(const std::string &repo, const std::string &tag);
Argv gh_download(const std::string &repo, const std::string &tag, const std::string &name, const std::string &folder);
Argv gh_dispatch(const std::string &repo);
Argv gh_runs(const std::string &repo);
Argv gh_run(const std::string &repo, long long run_id);
Argv gh_cancel_run(const std::string &repo, long long run_id);
Argv gh_delete_repo(const std::string &repo);
Argv gh_repo_exists(const std::string &repo);
std::string delete_page(const std::string &repo); // where to delete it by hand

// Parsing gh's answers.
std::string              device_code(const std::string &output); // "ABCD-1234" or empty
std::vector<std::string> scopes_from_headers(const std::string &headers);
std::vector<std::string> missing_scopes(const std::vector<std::string> &have);
std::string              login_from_user(const std::string &output); // from gh api -i user
std::vector<Part>        assets_from_list(const std::string &tsv);   // name<TAB>size lines
long long                run_id_from_list(const std::string &json);
struct RunStep
{
    std::string name, status, conclusion;
};
struct RunState
{
    std::string          status, conclusion; // queued, in_progress, completed; success, failure, cancelled
    std::vector<RunStep> steps;
};
bool parse_run(const std::string &json, RunState &state);
bool missing_repo(const std::string &output); // "Not Found" from gh api repos/...

// ---------------------------------------------------------------- the repository's files

// The public workflow. It names no file, folder or computer and prints only
// counts, sizes, steps and timings.
std::string workflow_yaml();
// job.json: sizes and counts the runner checks against, nothing else.
std::string job_json(const Need &need);
// crypto.ps1: the PKGCM01 format for PowerShell 7 (Protect-PackFile,
// Unprotect-PackParts), shared by the runner steps.
std::string crypto_ps1();
// steps.ps1: the runner's stages, run one at a time by the workflow.
std::string steps_ps1();
// pack.ps1: Quick pack's own steps for Windows PowerShell, reading the
// folder, the disk and the label from the environment.
std::string pack_ps1(std::uint64_t source_bytes, std::uint64_t source_files);
// Zips the folder here with its top folder, no compression, for Windows
// PowerShell. Ends with one JSON line {zip, bytes}.
std::string zip_script(const std::string &folder, const std::string &zip);

std::string base64(const std::string &bytes);

}}} // namespace Slic3r::GUI::RemoteQuickPack

#endif // slic3r_GUI_RemoteQuickPack_RemotePackPlan_hpp_
