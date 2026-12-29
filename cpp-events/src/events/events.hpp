#pragma once

#include <cstdint>

namespace onboard::events {

struct SpeedMeasured {
    std::uint32_t speed_kmh;
};

struct OverspeedDetected {
    std::uint32_t speed_kmh;
    std::uint32_t limit_kmh;
};

struct BrakeApplied {
    std::uint32_t speed_kmh;
};

}  // namespace onboard::events
