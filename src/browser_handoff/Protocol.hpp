#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <nlohmann/json.hpp>

namespace BrowserHandoff {
constexpr unsigned long message_id = 0x42444831;
constexpr size_t max_message = 32768;

inline bool supported_name(const std::string &name)
{
    const auto dot = name.rfind('.');
    if (dot == std::string::npos)
        return false;
    std::string ext = name.substr(dot);
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return std::tolower(c); });
    return ext == ".3mf" || ext == ".stl" || ext == ".step" || ext == ".stp" ||
           ext == ".obj" || ext == ".amf";
}

inline bool valid_capture(const nlohmann::json &message)
{
    if (!message.is_object() || message.value("protocol", 0) != 1 ||
        message.value("type", std::string()) != "capture")
        return false;
    const auto url = message.value("url", std::string());
    const auto name = message.value("fileName", std::string());
    const auto id = message.value("captureId", std::string());
    const auto control = [](unsigned char c) { return c < 32 || c == 127; };
    if (id.empty() || id.size() > 128 || std::any_of(id.begin(), id.end(), control) ||
        name.size() < 5 || name.size() > 200 || name.find_first_of("<>:\"/\\|?*") != std::string::npos ||
        std::any_of(name.begin(), name.end(), control) ||
        url.size() > 8192 || std::any_of(url.begin(), url.end(), control) ||
        url.find("&name=") != std::string::npos || url.find_first_of(" \\") != std::string::npos)
        return false;
    const auto start = url.compare(0, 8, "https://") == 0 ? 8u : url.compare(0, 7, "http://") == 0 ? 7u : 0u;
    const auto host = url.substr(start, url.find_first_of("/?#", start) - start);
    return supported_name(name) && start && !host.empty() && host.find('@') == std::string::npos;
}
}
