#pragma once

#include <cstdint>
#include <string>

namespace onboard::events {

struct SpeedMeasured {
    std::uint32_t speed_kmh;
};

struct OverspeedDetected {
    std::uint32_t speed_kmh;
    std::uint32_t limit_kmh;
    std::string message{};
};

struct BrakeApplied {
    std::uint32_t speed_kmh;
};

}  // namespace onboard::events
