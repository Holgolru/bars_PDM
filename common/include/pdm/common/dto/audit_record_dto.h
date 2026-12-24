#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <tuple>

namespace pdm {

// Запись журнала аудита.
struct AuditRecordDto {
    std::int64_t id = 0;
    std::int64_t tsMs = 0;                    // время события, мс Unix UTC
    std::optional<std::int64_t> userId;       
    std::string userLogin;                    // логин на момент события
    std::string action;                       // код действия
    std::string objectType;                   // "file", "folder", "user", "settings", ...
    std::optional<std::int64_t> objectId;
    std::string details;

private:
    auto tied() const {
        return std::tie(id, tsMs, userId, userLogin, action, objectType, objectId, details);
    }

public:
    friend bool operator==(const AuditRecordDto& a, const AuditRecordDto& b) { 
        return a.tied() == b.tied(); 
    }
    friend bool operator!=(const AuditRecordDto& a, const AuditRecordDto& b) { 
        return !(a == b); 
    }
};

}  // namespace pdm
