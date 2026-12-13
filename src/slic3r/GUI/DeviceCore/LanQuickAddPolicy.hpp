#pragma once

#include <array>
#include <charconv>
#include <string_view>

namespace Slic3r {

inline bool is_quick_add_lan_address(std::string_view input)
{
    std::array<unsigned, 4> octets{};
    for (std::size_t i = 0; i < octets.size(); ++i) {
        const auto dot = input.find('.');
        if ((dot == input.npos) != (i == octets.size() - 1)) return false;
        auto part = input.substr(0, dot);
        if (part.empty() || part.size() > 3 || (part.size() > 1 && part.front() == '0')) return false;
        const auto* end = part.data() + part.size();
        const auto parsed = std::from_chars(part.data(), end, octets[i]);
        if (parsed.ec != std::errc{} || parsed.ptr != end || octets[i] > 255) return false;
        if (dot != input.npos) input.remove_prefix(dot + 1);
    }
    return octets[0] == 10 ||
           (octets[0] == 172 && octets[1] >= 16 && octets[1] <= 31) ||
           (octets[0] == 192 && octets[1] == 168) ||
           (octets[0] == 169 && octets[1] == 254 && octets[2] > 0 && octets[2] < 255);
}

inline bool is_quick_add_lan_serial(std::string_view serial)
{
    if (serial.size() != 15 && serial.size() != 18) return false;
    for (char c : serial)
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z'))) return false;
    return true;
}

inline bool is_quick_add_lan_code(std::string_view code)
{
    if (code.size() != 8) return false;
    for (char c : code)
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) return false;
    return true;
}

inline bool is_quick_add_lan_name(std::string_view name)
{
    if (name.size() > 80) return false;
    for (unsigned char c : name)
        if (c < 32 || c == 127) return false;
    return true;
}

} // namespace Slic3r
