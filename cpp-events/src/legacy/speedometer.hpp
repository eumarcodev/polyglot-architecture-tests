#pragma once

#include <cstdint>

#include "legacy/brakes.hpp"
#include "legacy/globals.hpp"

namespace onboard::legacy {

// The style being migrated away from: every module reaches into the next one.
inline void on_speed_sample(std::uint32_t speed_kmh) {
    g_speed_kmh = speed_kmh;
    if (g_speed_kmh > 80) {
        apply_brake();
    }
}

}  // namespace onboard::legacy
