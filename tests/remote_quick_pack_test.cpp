// Standalone assertions for src/slic3r/GUI/RemoteQuickPack/RemotePackPlan.cpp:
// sizes and limits, names, the part manifest and its checks, the job records,
// the gh commands and their answers, and the files the temporary repository
// holds. Compiled and run by tests/remote_quick_pack.test.mjs.
#include "src/slic3r/GUI/VirtualDisks/DiskImage.cpp"
#include "src/slic3r/GUI/VirtualDisks/DiskPlan.cpp"
#include "src/slic3r/GUI/RemoteQuickPack/RemotePackPlan.cpp"

#include <cstdio>
#include <fstream>

using namespace Slic3r::GUI::RemoteQuickPack;

static int failures = 0;
#define CHECK(cond)                                                                                  \
    do {                                                                                             \
        if (!(cond)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); ++failures; }      \
    } while (0)

static bool has(const std::string &text, const std::string &part) { return text.find(part) != std::string::npos; }
static bool argv_has(const Argv &a, const std::string &x)
{
    for (const auto &s : a)
        if (s == x) return true;
    return false;
}

static Manifest sample_manifest()
{
    Manifest m;
    m.total  = 30;
    m.sha256 = std::string(64, 'a');
    m.parts  = {{"part.001", 20, std::string(64, 'b')}, {"part.002", 10, std::string(64, 'c')}};
    return m;
}

// With --write-scripts <folder>, also writes the repository's files there for
// tests/remote_quick_pack_crypto.ps1 to run and parse on Windows.
static void write_scripts(const std::string &folder)
{
    const auto put = [&](const std::string &name, const std::string &text) { std::ofstream(folder + "/" + name, std::ios::binary) << text; };
    put("crypto.ps1", crypto_ps1());
    put("steps.ps1", steps_ps1());
    put("pack.ps1", pack_ps1(1000, 3));
    put("pack.yml", workflow_yaml());
    put("zip.ps1", zip_script(folder + "\\zip-src\\Folder", folder + "\\payload.zip"));
}

int main(int argc, char **argv)
{
    if (argc > 2 && std::string(argv[1]) == "--write-scripts") write_scripts(argv[2]);

    // Sizes.
    CHECK(encrypted_size(0) == 40 + 20);
    CHECK(encrypted_size(1) == 40 + 1 + 20);
    CHECK(encrypted_size(kChunkBytes) == 40 + kChunkBytes + 20);
    CHECK(encrypted_size(kChunkBytes + 1) == 40 + kChunkBytes + 1 + 40);
    CHECK(encrypted_size(43, 16) == 40 + 43 + 3 * 20);
    CHECK(part_count(0) == 1);
    CHECK(part_count(kPartBytes) == 1);
    CHECK(part_count(kPartBytes + 1) == 2);
    {
        const auto r = part_ranges(25, 10);
        CHECK(r.size() == 3);
        CHECK(r[2].first == 20 && r[2].second == 5);
        CHECK(part_ranges(0, 10).size() == 1);
    }
    CHECK(kPartBytes < kReleaseLimit);
    CHECK(zip_size(1000, 2) > 1000);

    // The estimate and its limits.
    {
        const Need n = estimate(4 * kGiB, 1000, 5 * kGiB);
        CHECK(n.input == encrypted_size(n.zip));
        CHECK(n.parts_in == part_count(n.input));
        CHECK(n.parts_out == part_count(n.output));
        CHECK(n.runner_peak >= n.vhdx + n.output);
        CHECK(n.minutes > 0 && n.minutes < kPlanMinutes);
        const auto ok = check_limits(n, 100 * kGiB, 100 * kGiB);
        CHECK(refusal(ok).empty());
        const auto short_here = check_limits(n, 1 * kGiB, 100 * kGiB);
        CHECK(has(refusal(short_here), "work folder on this computer"));
        const auto short_beside = check_limits(n, 100 * kGiB, 1 * kGiB);
        CHECK(has(refusal(short_beside), "beside the folder"));
        CHECK(!check_limits(n, 100 * kGiB, 100 * kGiB, kReleaseLimit)[2].ok);
        const Need big = estimate(20 * kGiB, 100, 22 * kGiB);
        CHECK(has(refusal(check_limits(big, 1000 * kGiB, 1000 * kGiB)), "runner's work drive"));
        const Need slow = estimate(13ull * 1000 * 1000 * 1000 / 4, 10, 4 * kGiB);
        CHECK(slow.runner_peak > 0);
    }
    CHECK(gb(3 * kGiB / 2) == "1.5 GB");
    CHECK(gb(312 * kMiB) == "312 MB");

    // Names.
    {
        std::array<std::uint8_t, 16> r16{};
        for (int i = 0; i < 16; ++i) r16[i] = std::uint8_t(i * 17);
        CHECK(job_id(r16) == "00112233445566778899aabbccddeeff");
        std::array<std::uint8_t, 6> r6{0x3f, 0x9a, 0x1c, 0x0b, 0x7e, 0x22};
        CHECK(repo_name(r6) == "pack-job-3f9a1c0b7e22");
        CHECK(part_name(1) == "part.001" && part_name(12) == "part.012");
        const std::vector<std::string> words = {"Holiday Photos", "DESKTOP-JO", "C", "  "};
        CHECK(neutral(repo_name(r6), words));
        CHECK(neutral(repo_description(), words));
        CHECK(neutral(workflow_yaml(), words));
        CHECK(!neutral("pack holiday photos now", words));
        CHECK(!neutral("from desktop-jo", words));
        CHECK(neutral("c and spaces are too short to check", words));
    }

    // The manifest.
    {
        const Manifest m = sample_manifest();
        Manifest       back;
        std::string    error;
        CHECK(parse_manifest(manifest_json(m), back, error));
        CHECK(back.total == 30 && back.parts.size() == 2 && back.parts[1].sha256 == std::string(64, 'c'));
        CHECK(!parse_manifest("nope", back, error));
        CHECK(!parse_manifest(R"({"format":"OTHER","total":0,"parts":[]})", back, error));
        CHECK(!parse_manifest(R"({"format":"PKGCM01","total":31,"parts":[{"name":"part.001","size":30,"sha256":")" + std::string(64, 'a') + R"("}]})", back,
                              error));
        CHECK(has(error, "add up"));
        CHECK(!parse_manifest(R"({"format":"PKGCM01","total":30,"parts":[{"name":"../x","size":30,"sha256":")" + std::string(64, 'a') + R"("}]})", back, error));
        CHECK(!parse_manifest(R"({"format":"PKGCM01","total":30,"parts":[{"name":"part.001","size":30,"sha256":"short"}]})", back, error));

        CHECK(check_parts(m, m.parts).empty());
        CHECK(has(check_parts(m, {m.parts[0]}), "part.002 is missing"));
        CHECK(has(check_parts(m, {m.parts[1], m.parts[0]}), "out of order"));
        auto shorter = m.parts;
        shorter[1].size = 9;
        CHECK(has(check_parts(m, shorter), "short"));
        auto longer = m.parts;
        longer[0].size = 21;
        CHECK(has(check_parts(m, longer), "longer"));
        auto changed = m.parts;
        changed[0].sha256 = std::string(64, 'd');
        CHECK(has(check_parts(m, changed), "SHA-256"));
        auto upper = m.parts;
        upper[0].sha256 = std::string(64, 'B');
        CHECK(check_parts(m, upper).empty());
        auto extra = m.parts;
        extra.push_back({"part.003", 1, std::string(64, 'e')});
        CHECK(has(check_parts(m, extra), "not in the manifest"));

        CHECK(check_sizes(m, {{"part.001", 20, ""}, {"part.002", 10, ""}}).empty());
        CHECK(has(check_sizes(m, {{"part.001", 20, ""}, {"part.002", 7, ""}}), "not 10"));
        CHECK(has(check_sizes(m, {{"part.001", 20, ""}}), "missing"));
    }

    // Stages and jobs.
    {
        for (Stage s : {Stage::Planned, Stage::Zip, Stage::Encrypt, Stage::CreateRepo, Stage::Upload, Stage::Run, Stage::Download, Stage::Decrypt,
                        Stage::Check, Stage::Place, Stage::CleanUp, Stage::Done, Stage::Failed, Stage::Cancelled}) {
            CHECK(parse_stage(stage_id(s)) == s);
            CHECK(std::string(stage_name(s)).size() > 0);
        }
        CHECK(stage_ended(Stage::Done) && stage_ended(Stage::Failed) && stage_ended(Stage::Cancelled) && !stage_ended(Stage::Run));

        Job a;
        a.id = std::string(32, '1');
        a.owner = "someone";
        a.repo = "someone/pack-job-000000000001";
        a.source = "C:\\Data\\Photos";
        a.target = "C:\\Data\\Photos.vhdx";
        a.stage = Stage::Run;
        a.reached = Stage::Run;
        a.repo_created = true;
        a.run_id = 1234567890123ll;
        Job b = a;
        b.id = std::string(32, '2');
        b.repo = "someone/pack-job-000000000002";
        b.stage = Stage::Done;
        b.repo_deleted = true;
        Job c = b;
        c.id = std::string(32, '3');
        c.repo = "someone/pack-job-000000000003";
        c.stage = Stage::Failed;
        c.repo_deleted = false;
        std::vector<Job> back;
        CHECK(parse_jobs(jobs_json({a, b, c}), back));
        CHECK(back.size() == 3 && back[0].run_id == 1234567890123ll && back[0].stage == Stage::Run && back[0].source == a.source);
        CHECK(back[2].stage == Stage::Failed && back[2].reached == Stage::Run);
        const auto open = open_jobs(back);
        CHECK(open.size() == 2 && open[0]->id == a.id && open[1]->id == c.id);
        CHECK(may_delete(back, "Someone/Pack-Job-000000000001"));
        CHECK(!may_delete(back, "someone/important-repo"));
        CHECK(!may_delete(back, ""));
        CHECK(!parse_jobs("[]", back));
        CHECK(parse_jobs(R"({"jobs":[{"id":"short"}]})", back) && back.empty());
    }

    // gh commands.
    {
        CHECK(argv_has(gh_login(), "repo,workflow,delete_repo") && argv_has(gh_login(), "--web"));
        CHECK(argv_has(gh_refresh({"workflow", "delete_repo"}), "workflow,delete_repo"));
        CHECK(argv_has(gh_create_repo("me/pack-job-1"), "--public"));
        const Argv secret = gh_set_secret("me/pack-job-1");
        CHECK(argv_has(secret, "PACK_PASSWORD"));
        for (const auto &s : secret) CHECK(!has(s, "--body"));
        CHECK(argv_has(gh_delete_repo("me/pack-job-1"), "--yes"));
        CHECK(argv_has(gh_put_file("me/r", "pack.yml", "QUJD"), "content=QUJD"));
        CHECK(argv_has(gh_run("me/r", 42), "42"));
        CHECK(argv_has(gh_runs("me/r"), "pack.yml"));
        CHECK(delete_page("me/r") == "https://github.com/me/r/settings#danger-zone");
    }

    // gh answers.
    {
        CHECK(device_code("! First copy your one-time code: AB12-CD34\nPress Enter to open github.com in your browser...") == "AB12-CD34");
        CHECK(device_code("nothing here").empty());
        CHECK(device_code("one-time code: TOO-LONG-CODE").empty());
        const std::string headers = "HTTP/2.0 200 OK\r\nX-Oauth-Scopes: gist, read:org, repo, workflow\r\nX-Other: 1\r\n\r\n{\"login\":\"octo\",\"id\":1}";
        const auto        scopes  = scopes_from_headers(headers);
        CHECK(scopes.size() == 4 && scopes[2] == "repo");
        const auto missing = missing_scopes(scopes);
        CHECK(missing.size() == 1 && missing[0] == "delete_repo");
        CHECK(missing_scopes({}).size() == 3);
        CHECK(login_from_user(headers) == "octo");
        CHECK(login_from_user("HTTP/2.0 200 OK\n\n{\"login\":\"lf\"}") == "lf");
        const auto assets = assets_from_list("part.001\t1610612736\r\npart.002\t5\nbad line\nmanifest.json\tx\n");
        CHECK(assets.size() == 2 && assets[0].size == 1610612736ull && assets[1].name == "part.002");
        CHECK(run_id_from_list(R"([{"databaseId":9876543210,"status":"queued","conclusion":""}])") == 9876543210ll);
        CHECK(run_id_from_list("[]") == 0);
        RunState run;
        CHECK(parse_run(R"({"status":"in_progress","conclusion":"","jobs":[{"steps":[{"name":"Unpack","status":"completed","conclusion":"success"},{"name":"Pack into a VHDX","status":"in_progress","conclusion":""}]}]})",
                        run));
        CHECK(run.status == "in_progress" && run.steps.size() == 2 && run.steps[1].name == "Pack into a VHDX");
        CHECK(!parse_run("{}", run));
        CHECK(missing_repo("gh: Not Found (HTTP 404)"));
        CHECK(!missing_repo("someone/pack-job-1"));
    }

    // The repository's files.
    {
        const std::string y = workflow_yaml();
        CHECK(has(y, "workflow_dispatch"));
        CHECK(has(y, "runs-on: windows-2025"));
        CHECK(has(y, "secrets.PACK_PASSWORD"));
        CHECK(has(y, "contents: write"));
        CHECK(has(y, "actions/checkout@df4cb1c069e1874edd31b4311f1884172cec0e10"));
        CHECK(has(y, "persist-credentials: false"));
        CHECK(has(y, "success() || failure()"));
        CHECK(!has(y, "pull_request") && !has(y, "push:"));
        CHECK(!has(y, "echo $env:PACK_PASSWORD"));

        const Need n = estimate(1000, 3, 64 * kMiB);
        CHECK(has(job_json(n), "\"source_files\": 3"));

        const std::string c = crypto_ps1();
        CHECK(has(c, "AesGcm") && has(c, "Pbkdf2") && has(c, "PKGCM01"));
        CHECK(has(c, "function Protect-PackFile") && has(c, "function Unprotect-PackParts") && has(c, "function Test-PackParts"));

        const std::string s = steps_ps1();
        for (const char *stage : {"'measure'", "'download'", "'decrypt'", "'unpack'", "'pack'", "'encrypt'", "'upload'"}) CHECK(has(s, stage));
        CHECK(has(s, "crypto.ps1"));
        CHECK(!has(s, "Write-Output $env:PACK_PASSWORD"));
        // The packing output never reaches the public log.
        CHECK(has(s, "pack.ps1') *> $null"));
        // Every stage this file defines is one the workflow runs.
        for (const char *stage : {"measure", "download", "decrypt", "unpack", "pack", "encrypt", "upload"}) CHECK(has(y, std::string("steps.ps1 ") + stage));

        const std::string p = pack_ps1(1000, 3);
        CHECK(has(p, "$env:PACK_SOURCE") && has(p, "$env:PACK_TARGET") && has(p, "$PackLabel"));
        CHECK(has(p, "(Join-Path $env:PACK_WORK 'result.json')"));
        CHECK(!has(p, "__PACK_"));

        const std::string z = zip_script("C:\\It's here", "D:\\w\\payload.zip");
        CHECK(has(z, "$folder = 'C:\\It''s here'"));
        CHECK(has(z, "NoCompression, $true"));
    }

    // Base64.
    CHECK(base64("") == "");
    CHECK(base64("f") == "Zg==");
    CHECK(base64("fo") == "Zm8=");
    CHECK(base64("foo") == "Zm9v");
    CHECK(base64("foobar") == "Zm9vYmFy");
    CHECK(base64(std::string("\xff\xfe\x00", 3)) == "//4A");

    if (failures == 0) std::printf("remote quick pack: all checks passed\n");
    return failures == 0 ? 0 : 1;
}
