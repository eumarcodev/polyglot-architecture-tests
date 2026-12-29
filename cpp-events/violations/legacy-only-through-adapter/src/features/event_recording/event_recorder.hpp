#pragma once

#include <memory>
#include <string>
#include <vector>

#include "events/event_bus.hpp"
#include "events/events.hpp"
#include "legacy/recorder.hpp"

namespace onboard::event_recording {

class EventRecorder {
public:
    explicit EventRecorder(events::EventBus& bus) {
        bus.subscribe<events::OverspeedDetected>(
            [entries = entries_](const events::OverspeedDetected&) {
                entries->emplace_back("overspeed");
                legacy::record();
            });
        bus.subscribe<events::BrakeApplied>(
            [entries = entries_](const events::BrakeApplied&) { entries->emplace_back("brake applied"); });
    }

    EventRecorder(const EventRecorder&) = delete;
    EventRecorder& operator=(const EventRecorder&) = delete;

    const std::vector<std::string>& entries() const { return *entries_; }

private:
    // Shared with the handlers, which stay in the bus even if the recorder is gone.
    std::shared_ptr<std::vector<std::string>> entries_ = std::make_shared<std::vector<std::string>>();
};

}  // namespace onboard::event_recording
