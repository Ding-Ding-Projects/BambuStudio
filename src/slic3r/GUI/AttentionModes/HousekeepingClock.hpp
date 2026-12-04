#pragma once

#include <cstdint>
#include <string_view>

namespace Slic3r::GUI::Housekeeping {

inline constexpr std::int64_t minimum_interval = 3 * 60 * 60;

constexpr int interval_hours(std::string_view setting)
{
    if (setting == "24") return 24;
    if (setting == "12") return 12;
    if (setting == "6") return 6;
    return 3;
}

constexpr bool due(std::int64_t now, std::int64_t last, std::int64_t snooze_until, std::string_view hours)
{
    if (last <= 0 || last > now || now - last < minimum_interval) return false;
    if (snooze_until > last) return now >= snooze_until;
    return now - last >= interval_hours(hours) * 3600;
}

}
