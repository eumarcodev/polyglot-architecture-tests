#include <cstdlib>
#include <string>
#include <vector>

#include "adapter/legacy_sensor_adapter.hpp"
#include "features/brake_supervision/brake_supervisor.hpp"
#include "features/event_recording/event_recorder.hpp"
#include "features/speed_monitoring/speed_monitor.hpp"

int main() {
    onboard::events::EventBus bus;
    onboard::event_recording::EventRecorder recorder(bus);
    onboard::speed_monitoring::start(bus, 80);
    onboard::brake_supervision::start(bus);

    onboard::legacy::g_speed_kmh = 95;
    onboard::adapter::publish_legacy_readings(bus);

    // Handlers run in subscription order, so the recorder sees the overspeed before the brake reacts.
    const std::vector<std::string> expected{"overspeed", "brake applied"};
    if (recorder.entries() != expected) {
        return EXIT_FAILURE;
    }

    // Neither a recorder that dies before the bus nor a handler that subscribes during dispatch may break it.
    { onboard::event_recording::EventRecorder short_lived(bus); }
    bus.subscribe<onboard::events::BrakeApplied>([&bus](const onboard::events::BrakeApplied&) {
        bus.subscribe<onboard::events::BrakeApplied>([](const onboard::events::BrakeApplied&) {});
    });
    onboard::adapter::publish_legacy_readings(bus);

    return recorder.entries().size() == 4 ? EXIT_SUCCESS : EXIT_FAILURE;
}
