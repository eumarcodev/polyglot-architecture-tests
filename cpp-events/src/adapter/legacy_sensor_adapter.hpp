#pragma once

#include "events/event_bus.hpp"
#include "events/events.hpp"
#include "legacy/globals.hpp"

namespace onboard::adapter {

// The only door between the old global state and the event-driven code.
inline void publish_legacy_readings(const events::EventBus& bus) {
    bus.publish(events::SpeedMeasured{legacy::g_speed_kmh});
}

}  // namespace onboard::adapter
