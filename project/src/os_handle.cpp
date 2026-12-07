#include <os_handle.h>

#include <stdexcept>
#include <string>

namespace nano_edr {

OsHandle::OsHandle(OsHandle&& other) noexcept : handle_(other.handle_) {
    other.handle_ = nullptr;
}

OsHandle& OsHandle::operator=(OsHandle&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    os_free(handle_);
    handle_ = other.handle_;
    other.handle_ = nullptr;
    return *this;
}

OsHandle::~OsHandle() {
    os_free(handle_);
}

[[nodiscard]] std::expected<OsHandle, OsError> OsHandle::Open(const std::string& config_path){
    os_handle* handle = nullptr;
    os_status status = os_init(config_path.c_str(), &handle);
    if (status != OS_OK) {
        return std::unexpected(MakeOsError(status, config_path));
    }
    return OsHandle(handle);
}

[[nodiscard]] std::expected<void, OsError> OsHandle::Subscribe(os_event_cb callback, void* context) {
    os_status status = os_event_subscribe(handle_, callback, context);
    if (status != OS_OK) {
        return std::unexpected(MakeOsError(status, "os_event_subscribe"));
    }
    return {};
}

[[nodiscard]] std::expected<void, OsError> OsHandle::Start() {
    os_status status = os_start(handle_);
    if (status != OS_OK) {
        return std::unexpected(MakeOsError(status, "os_start"));
    }
    return {};
}

[[nodiscard]] std::expected<WaitOutcome, OsError> OsHandle::Wait(uint32_t timeout_ms) {
    os_status status = os_wait(handle_, timeout_ms);
    if (status == OS_TIMEOUT) {
        return WaitOutcome::kTimeout;
    }
    if (status == OS_OK || status == OS_STOPPED) {
        return WaitOutcome::kFinished;
    }
    return std::unexpected(MakeOsError(status, "os_wait"));
}

void OsHandle::Stop() {
    os_stop(handle_);
}

[[nodiscard]] std::expected<void, OsError> OsHandle::Kill(uint32_t pid, uint64_t expected_start_time) {
    os_status status = os_process_kill(handle_, pid, expected_start_time);
    if (status != OS_OK) {
        return std::unexpected(MakeOsError(status, "os_process_kill(" + std::to_string(pid) + ")"));
    }
    return {};
}

[[nodiscard]] std::expected<void, OsError> OsHandle::MoveFile(const std::string& from, const std::string& to) {
    os_status status = os_file_move(handle_, from.c_str(), to.c_str());
    if (status != OS_OK) {
        return std::unexpected(MakeOsError(status, "os_move_file(" + from + ", " + to + ")"));
    }
    return {};
}

[[nodiscard]] std::expected<void, OsError> OsHandle::DeleteFile(const std::string& path) {
    os_status status = os_file_delete(handle_, path.c_str());
    if (status != OS_OK){
        return std::unexpected(MakeOsError(status, "os_delete_file(" + path + ")"));
    }
    return {};
}

[[nodiscard]] std::expected<ProcessInfo, OsError> OsHandle::QueryProcess(uint32_t pid){
    os_process_info info{};
    os_status status = os_process_get_info(handle_, pid, &info);
    if (status != OS_OK) {
        return std::unexpected(MakeOsError(status, "os_process_get_info(" + std::to_string(pid) + ")"));
    }
    ProcessInfo result;
    result.pid = info.pid;
    result.ppid = info.ppid;    
    result.image = std::string(info.image);
    result.cmdline = std::string(info.cmdline);
    result.user = std::string(info.user);
    result.start_time = info.start_time;
    return result;
}
}  // namespace nano_edr