#pragma once

#include "NativeServerTarget.hpp"
#include "WorldRecoveryDialog.hpp"
#include "WorldRecoveryScript.hpp"
#include <nlohmann/json.hpp>

namespace Slic3r { namespace GUI { namespace GameServers {
template<class Run>
std::string scheduled_snapshot(const WorldRecoveryTarget &t, const std::string &exe, Run run)
{
    const std::string edition = t.bedrock ? "bedrock" : "java";
    std::vector<std::string> args;
    if (t.container) {
        const auto state = run({exe, "--context", t.profile, "inspect", "--format", "{{.State.Running}}", t.owner}, {}, 12);
        if (state.first || state.second.substr(0, state.second.find_last_not_of("\r\n") + 1) != "false")
            return "Skipped: the selected container is unavailable or running.";
        args = {exe, "--context", t.profile, "run", "--rm", "--network", "none", "--read-only", "--cap-drop", "ALL",
                "--security-opt", "no-new-privileges", "--volumes-from", t.owner + ":ro", "--mount",
                "type=volume,src=bambu-world-backups-" + t.owner + ",dst=/backups", "python:3.13-alpine",
                "python3", "-c", world_recovery_script, "snapshot", "container", "/data", edition, t.owner, "", ""};
    } else {
        const std::string cmd = "exec python3 -c " + shell_literal(world_recovery_script) + " snapshot ssh " +
                                shell_path(t.server_folder) + " " + edition + " " + t.owner + " '' ''";
        args = ssh_invocation(exe, t.profile, cmd);
    }
    const auto result = run(args, {}, 120);
    if (result.first) return "Backup incomplete: " + result.second.substr(0, 600);
    std::string line = result.second.substr(0, result.second.find_last_not_of("\r\n") + 1);
    const auto receipt = nlohmann::json::parse(line.substr(line.rfind('\n') + 1), nullptr, false);
    if (!receipt.is_object() || !receipt.contains("archive") || !receipt["archive"].is_string() ||
        !receipt.contains("sha256") || !receipt["sha256"].is_string())
        return "Backup incomplete: no archive receipt.";
    const auto archive = receipt["archive"].get<std::string>();
    const auto digest = receipt["sha256"].get<std::string>();
    if (archive.empty() || archive.find_first_of("/\\\r\n") != std::string::npos ||
        digest.size() != 64 || digest.find_first_not_of("0123456789abcdef") != std::string::npos)
        return "Backup incomplete: invalid archive receipt.";
    return "Archive created: " + archive + " SHA-256 " + digest;
}
}}} // namespace Slic3r::GUI::GameServers
