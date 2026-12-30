// Original local gameplay rules. GPL-3.0-or-later.
#pragma once
#include <cstdint>
#include <limits>
namespace sideshow_enjoyment::rules {
inline int GameAppeal(uint32_t level) { return static_cast<int>(level>100?100:level); }
inline int ExcitementEnjoyment(uint32_t level) { return GameAppeal(level)/25; }
inline uint32_t LossPercent(uint32_t chance) { return chance >= 99 ? 0 : 99 - chance; }
inline int Participation(bool enabled, uint32_t chance, uint32_t prize, uint32_t price) {
    if (!enabled) return 0;
    return 3 + (price > 0 && prize > price ? static_cast<int>(LossPercent(chance) * 3 / 100) : 0);
}
inline int LossPenalty(bool enabled, int original) { return enabled ? 6 : original; }
inline uint32_t Willingness(bool enabled, uint32_t value, uint32_t chance, uint32_t prize, uint32_t price) {
    if (!enabled || price == 0 || prize <= price) return value;
    const uint64_t result = uint64_t(value) + uint64_t(value) * LossPercent(chance) / 400;
    return result > std::numeric_limits<uint32_t>::max() ? std::numeric_limits<uint32_t>::max() : static_cast<uint32_t>(result);
}
}
