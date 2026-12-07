#include "os_error.h"
#include <os.h>
#include <string>

namespace nano_edr {
std::string OsError::Message() const {
    return context.empty() ? text : context + ": " + text;
}

OsErrorKind OsErrorKindOf(os_status status){
    if (status == OS_NO_SUCH_PROCESS) {
        return OsErrorKind::kNoSuchProcess;
    }
    if (status == OS_NO_SUCH_FILE) {
        return OsErrorKind::kNoSuchFile;
    }
    if (status == OS_PID_REUSED) {
        return OsErrorKind::kPidReused;
    }
    if (status == OS_ACCESS_DENIED) {
        return OsErrorKind::kAccessDenied;
    }
    if (status == OS_BUSY) {            
        return OsErrorKind::kBusy;
    }
    if (status == OS_INVALID_ARG) {
        return OsErrorKind::kInvalidArg;
    }
    if (status == OS_CONFIG_ERROR) {
        return OsErrorKind::kConfigError;
    }
    if (status == OS_UNSUPPORTED) {
        return OsErrorKind::kUnsupported;
    }

    if (status == OS_STOPPED || status == OS_NOT_STARTED || status == OS_ALREADY_STARTED || status == OS_STOPPED) {
        return OsErrorKind::kBadCall;
    }
    if (status == OS_IO_ERROR || status == OS_BUFFER_TOO_SMALL) {
        return OsErrorKind::kIoError;
    }
    return OsErrorKind::kUnknown;
}

OsError MakeOsError(os_status status, std::string context) {
    OsError oserror;
    oserror.kind = OsErrorKindOf(status);
    oserror.text = os_status_str(status);
    oserror.context = std::move(context);
    return oserror;
}

const char* OutcomeText (const std::expected<void, OsError>& result) {
    if (result.has_value()) {
        return "OS_OK";
    }
    return result.error().text;
}
}