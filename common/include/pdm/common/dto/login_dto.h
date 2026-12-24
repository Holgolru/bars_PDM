#pragma once

#include <cstdint>
#include <string>
#include <tuple>

#include "pdm/common/dto/user_dto.h"

namespace pdm {

// Запрос входа
struct LoginRequest {
    std::string login;
    std::string password;

    friend bool operator==(const LoginRequest& a, const LoginRequest& b) {
        return a.login == b.login && a.password == b.password;
    }
    friend bool operator!=(const LoginRequest& a, const LoginRequest& b) { 
        return !(a == b); 
    }
};

// Ответ на успешный вход
struct LoginResponse {
    std::string token;                     // токен сессии
    std::int64_t expiresAtMs = 0;          // время конца действия токена, мс Unix UTC
    UserDto user;                          // текущий пользователь
    std::int64_t apiVersion = 0;           // версия API сервера (клиент сверяет с kApiVersion)
    std::int64_t pollIntervalSeconds = 0;  // период опроса сервера клиентом

private:
    auto tied() const { 
        return std::tie(token, expiresAtMs, user, apiVersion, 
            pollIntervalSeconds); 
        }

public:
    friend bool operator==(const LoginResponse& a, const LoginResponse& b) {
        return a.tied() == b.tied();
    }
    friend bool operator!=(const LoginResponse& a, const LoginResponse& b) { 
        return !(a == b); 
    }
};

}  // namespace pdm
