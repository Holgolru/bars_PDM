#pragma once

#include <cstdint>
#include <string>
#include <tuple>

#include "pdm/common/role.h"

namespace pdm {

// Пользователь
struct UserDto {
    std::int64_t id = 0;
    std::string login;
    Role role = Role::Viewer;
    bool isActive = true;
    std::int64_t createdAtMs = 0;  // время создания, мс Unix UTC

private:
    auto tied() const { return std::tie(id, login, role, isActive, createdAtMs); }

public:
    friend bool operator==(const UserDto& a, const UserDto& b) { 
        return a.tied() == b.tied(); 
    }
    friend bool operator!=(const UserDto& a, const UserDto& b) { 
        return !(a == b); 
    }
};

}  // namespace pdm
