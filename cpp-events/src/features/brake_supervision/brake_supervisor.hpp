#pragma once

#include "events/event_bus.hpp"
#include "events/events.hpp"

namespace onboard::brake_supervision {

inline void start(events::EventBus& bus) {
    bus.subscribe<events::OverspeedDetected>([&bus](const events::OverspeedDetected& overspeed) {
        bus.publish(events::BrakeApplied{overspeed.speed_kmh});
    });
}

}  // namespace onboard::brake_supervision
