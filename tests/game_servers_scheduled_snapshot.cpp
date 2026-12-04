#include "slic3r/GUI/GameServers/ScheduledSnapshot.hpp"
#include <cassert>
#include <iostream>
using namespace Slic3r::GUI::GameServers;

int main()
{
    for (bool bedrock : {false, true}) {
        for (bool container : {false, true}) {
            WorldRecoveryTarget target{container, bedrock, "fixture", "/tmp/test-world", std::string(container ? 64 : 32, 'a')};
            using Args = std::vector<std::string>;
            int calls = 0;
            auto run = [&](const Args &args, const std::string &, int) -> std::pair<int, std::string> {
                ++calls;
                if (container && calls == 1) {
                    assert(args.back() == target.owner);
                    assert(args.at(3) == "inspect");
                    return {0, "false\n"};
                }
                if (container) {
                    assert(std::find(args.begin(), args.end(), target.owner + ":ro") != args.end());
                    assert(std::find(args.begin(), args.end(), bedrock ? "bedrock" : "java") != args.end());
                    assert(std::find(args.begin(), args.end(), "snapshot") != args.end());
                } else {
                    assert(args.back().find("snapshot ssh") != std::string::npos);
                    assert(args.back().find(target.owner) != std::string::npos);
                }
                return {0, R"({"archive":"fixture.zip","sha256":"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"})"};
            };
            assert(scheduled_snapshot(target, "client", run).find("Archive created: fixture.zip") == 0);
            if (container) {
                auto running = [](const Args &, const std::string &, int) { return std::make_pair(0, std::string("true\n")); };
                assert(scheduled_snapshot(target, "client", running).find("Skipped:") == 0);
            } else {
                auto invalid = [](const Args &, const std::string &, int) { return std::make_pair(0, std::string("{}")); };
                assert(scheduled_snapshot(target, "client", invalid).find("Backup incomplete:") == 0);
            }
        }
    }
    std::cout << "Scheduled snapshot adapter passed for both editions and both transports.\n";
}
