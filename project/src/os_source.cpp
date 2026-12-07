#include "os_source.h"

#include <print>
#include <type_traits>
#include <utility>

#include "event_source.h"

namespace nano_edr {

EventParts ConvertOsEvent(const os_event* ev) {
    EventParts parts;
    parts.ts = std::to_string(ev->ts);
    parts.type = ev->type != nullptr ? ev->type : "";
    parts.pid = (ev->pid != 0) ? std::to_string(ev->pid) : "";

    for (std::size_t i = 0; i < ev->field_count; ++i) {
        const os_kv& kv = ev->fields[i];
        parts.fields.push_back(Field{
            kv.key != nullptr ? kv.key : "",
            kv.value != nullptr ? kv.value : ""});
    }
    return parts;
}

void OsSource::Run(IEventHandler* handler) {
    auto result_of_subscribe = handle_.Subscribe(&OsSource::Trampoline, handler);
    if (!result_of_subscribe) {
        throw std::runtime_error(result_of_subscribe.error().Message());
    }
    auto result_of_start = handle_.Start();
    if (!result_of_start) {
        throw std::runtime_error(result_of_start.error().Message());
    }
    while (true) {
        auto status = handle_.Wait(100);
        if (!status) {
            throw std::runtime_error(status.error().Message());
        }
        if (*status == WaitOutcome::kTimeout) {
            handler->OnTick();
            status = handle_.Wait(100);
        } else if (*status == WaitOutcome::kFinished) {
            break;
        }
    }
}

void OsSource::Trampoline(const os_event* ev, void* ctx) noexcept {
    IEventHandler* handler = static_cast<IEventHandler*>(ctx);
    try {
        EventParts parts = ConvertOsEvent(ev);
        Event event(std::move(parts));
        handler->HandleEvent(event);
    } catch (const std::exception& error) {
        handler->OnBroken();
        std::print(stderr, "Error reason: {}\n", error.what());
    } catch (...) {
        handler->OnBroken();
        std::print(stderr, "Unknown error reason\n");
    }
}
}  // namespace nano_edr