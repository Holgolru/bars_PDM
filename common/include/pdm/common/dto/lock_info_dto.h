#pragma once

#include <cstdint>
#include <string>
#include <tuple>

namespace pdm {

// Информация по автору блокировки.
struct LockInfoDto {
    std::int64_t userId = 0;
    std::string login;               // логин взявшего в работу
    std::int64_t lockedAtMs = 0;     // мс Unix UTC

private:
    auto tied() const { return std::tie(userId, login, lockedAtMs); }

public:
    friend bool operator==(const LockInfoDto& a, const LockInfoDto& b) {
        return a.tied() == b.tied();
    }
    friend bool operator!=(const LockInfoDto& a, const LockInfoDto& b) { 
        return !(a == b); 
    }
};

}  // namespace pdm
