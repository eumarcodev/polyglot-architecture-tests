#pragma once

#include <any>
#include <functional>
#include <map>
#include <type_traits>
#include <typeindex>
#include <utility>
#include <vector>

namespace onboard::events {

template <typename Event>
concept PlainData =
    std::is_aggregate_v<Event> && std::is_trivially_copyable_v<Event> && std::is_standard_layout_v<Event>;

// Synchronous, single-threaded dispatch. Each publish calls copies of the handlers,
// so a handler must not keep mutable state inside the lambda.
class EventBus {
public:
    template <typename Event>
    void subscribe(std::function<void(const Event&)> handler) {
        static_assert(PlainData<Event>, "ARCH VIOLATION [events-are-plain-data] an event must be plain data");
        handlers_[typeid(Event)].push_back(
            [handler = std::move(handler)](const std::any& event) { handler(std::any_cast<const Event&>(event)); });
    }

    template <typename Event>
    void publish(const Event& event) const {
        static_assert(PlainData<Event>, "ARCH VIOLATION [events-are-plain-data] an event must be plain data");
        const auto found = handlers_.find(typeid(Event));
        if (found == handlers_.end()) {
            return;
        }
        // A copy, because a handler may subscribe while we iterate.
        const auto snapshot = found->second;
        for (const auto& handler : snapshot) {
            handler(event);
        }
    }

private:
    std::map<std::type_index, std::vector<std::function<void(const std::any&)>>> handlers_;
};

}  // namespace onboard::events
