#pragma once

#include <cstdint>
#include <string>
#include <tuple>

namespace pdm {

// Настройки системы
// Границы и значения по умолчанию проверяет SettingsService
struct SettingsDto {
    std::int64_t tokenTtlMinutes = 0;            // срок действия токена
    std::int64_t passwordMinLength = 0;
    bool passwordRequireLetterAndDigit = false;  // хотя бы одна буква и одна цифра
    std::int64_t pollIntervalSeconds = 0;        // период опроса сервера клиентом
    bool backupEnabled = false;
    std::string backupTime;                      // время суток "HH:MM" (по времени сервера)
    std::int64_t backupRetentionDays = 0;

private:
    auto tied() const {
        return std::tie(tokenTtlMinutes, passwordMinLength, 
            passwordRequireLetterAndDigit, pollIntervalSeconds, 
            backupEnabled, backupTime, backupRetentionDays);
    }

public:
    friend bool operator==(const SettingsDto& a, const SettingsDto& b) { 
        return a.tied() == b.tied(); 
    }
    friend bool operator!=(const SettingsDto& a, const SettingsDto& b) { 
        return !(a == b); 
    }
};

}  // namespace pdm
