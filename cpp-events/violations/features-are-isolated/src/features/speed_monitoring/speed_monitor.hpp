#pragma once

#include <cstdint>

#include "events/event_bus.hpp"
#include "events/events.hpp"
#include "features/brake_supervision/brake_supervisor.hpp"

namespace onboard::speed_monitoring {

inline void start(events::EventBus& bus, std::uint32_t limit_kmh) {
    brake_supervision::start(bus);
    bus.subscribe<events::SpeedMeasured>([&bus, limit_kmh](const events::SpeedMeasured& measured) {
        if (measured.speed_kmh > limit_kmh) {
            bus.publish(events::OverspeedDetected{measured.speed_kmh, limit_kmh});
        }
    });
}

}  // namespace onboard::speed_monitoring
