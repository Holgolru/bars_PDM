#include "pdm/common/error_code.h"

#include <array>
#include <cstddef>

namespace pdm {

struct Entry {
    ErrorCode code;
    std::string name;
    int httpStatus;
};

// Порядок строк обязан совпадать с порядком перечисления ErrorCode.
std::array<Entry, 19> kErrors{{
    {ErrorCode::InvalidRequest, "invalid_request", 400},
    {ErrorCode::Unauthorized, "unauthorized", 401},
    {ErrorCode::InvalidCredentials, "invalid_credentials", 401},
    {ErrorCode::UserDisabled, "user_disabled", 403},
    {ErrorCode::Forbidden, "forbidden", 403},
    {ErrorCode::NotFound, "not_found", 404},
    {ErrorCode::NameTaken, "name_taken", 409},
    {ErrorCode::FolderNotEmpty, "folder_not_empty", 409},
    {ErrorCode::FileLocked, "file_locked", 409},
    {ErrorCode::NotLockOwner, "not_lock_owner", 409},
    {ErrorCode::InvalidStatusTransition, "invalid_status_transition", 409},
    {ErrorCode::FileDeleted, "file_deleted", 409},
    {ErrorCode::RevisionPurged, "revision_purged", 410},
    {ErrorCode::PasswordPolicyViolation, "password_policy_violation", 400},
    {ErrorCode::FileTooLarge, "file_too_large", 413},
    {ErrorCode::InvalidFileType, "invalid_file_type", 415},
    {ErrorCode::ApiVersionMismatch, "api_version_mismatch", 400},
    {ErrorCode::ServiceUnavailable, "service_unavailable", 503},
    {ErrorCode::Internal, "internal", 500},
}};

// Проверка
static_assert(kErrors.size() == static_cast<std::size_t>(ErrorCode::Internal) + 1,
              "Таблица kErrors не соответствует перечислению ErrorCode");

const Entry* find(ErrorCode code) {
    for (const auto& entry : kErrors) {
        if (entry.code == code) {
            return &entry;
        }
    }
    return nullptr;
}

std::string toString(ErrorCode code) {
    const Entry* entry = find(code);
    return entry ? std::string(entry->name) : std::string("unknown");
}

std::optional<ErrorCode> errorCodeFromString(std::string text) {
    for (const auto& entry : kErrors) {
        if (entry.name == text) {
            return entry.code;
        }
    }
    return std::nullopt;
}

int httpStatus(ErrorCode code) {
    const Entry* entry = find(code);
    return entry ? entry->httpStatus : 500;
}

const std::vector<ErrorCode>& allErrorCodes() {
    static const std::vector<ErrorCode> codes = [] {
        std::vector<ErrorCode> result;
        result.reserve(kErrors.size());
        for (const auto& entry : kErrors) {
            result.push_back(entry.code);
        }
        return result;
    }();
    return codes;
}

}  // namespace pdm