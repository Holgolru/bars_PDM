#pragma once

#include <string_view>

namespace pdm {

// Версия протокола между клиентом и сервером
// Увеличивается при несовместимых изменениях API
inline constexpr int kApiVersion = 1;

// Префикс путей внешнего API.
inline constexpr std::string_view kApiPathPrefix = "/api/v1";

inline constexpr bool isApiVersionCompatible(int peerVersion) {
    return peerVersion == kApiVersion;
}

}  // namespace pdm
