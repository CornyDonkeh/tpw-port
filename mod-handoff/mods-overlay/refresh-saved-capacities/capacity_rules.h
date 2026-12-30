// GPL-3.0-or-later. Original local capacity migration policy.
#pragma once
namespace saved_capacity::rules {
inline int Target(bool enabled, int uiType, bool toilet, int configured, int current) {
    if (!enabled || (uiType != 1 && uiType != 2 && !toilet) || configured < 1 || configured > 255 || configured <= current) return 0;
    return configured;
}
}
