#pragma once

#include <string>

#include "pdm/common/error_code.h"

namespace pdm {

// Формат ошибки API
struct ApiError {
    ErrorCode code = ErrorCode::Internal;
    std::string message;  // текст для пользователя
    std::string details;  // подробности
};

inline bool operator==(const ApiError& a, const ApiError& b) {
    return a.code == b.code && a.message == b.message && a.details == b.details;
};

inline bool operator!=(const ApiError& a, const ApiError& b) { 
    return !(a == b); 
}

}  // namespace pdm