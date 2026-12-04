#include "../src/slic3r/GUI/AttentionModes/HousekeepingClock.hpp"

using namespace Slic3r::GUI::Housekeeping;
constexpr auto start = 100000;
static_assert(!due(start + 10799, start, 0, "3"));
static_assert(due(start + 10800, start, 0, "3"));
static_assert(!due(start + 10800, start, 0, "6"));
static_assert(due(start + 10800, start, start + 10800, "6"));
static_assert(!due(start + 10, start, start + 5, "6"));
static_assert(due(start + 10800, start, 0, "-1"));
static_assert(!due(start - 1, start, 0, "3"));
static_assert(!due(start, 0, 0, "3"));
static_assert(!due(start + 10800, start + 10800, 0, "3"));
static_assert(due(start + 10 * 86400, start, 0, "24"));
int main() {}
