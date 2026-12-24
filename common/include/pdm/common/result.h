#pragma once

#include <cstddef>
#include <type_traits>
#include <utility>
#include <variant>

#include "pdm/common/api_error.h"

namespace pdm {

// Результат операции: либо значение типа T, либо ApiError.
// Используется вместо исключений для ожидаемых ошибок (неверные данные, нет прав и т. д.).
//
// Создание:
//    return value;                      // успех (неявное преобразование из T)
//    return ApiError{...};              // ошибка (неявно, кроме случая T == ApiError)
//    return Result<T>::failure(error);  // ошибка (работает всегда, в том числе для Result<ApiError>)
//
// Обращение к value() при ошибке (или к error() при успехе) бросает
// std::bad_variant_access: это ошибка программиста, сначала проверяйте ok().
template <typename T>
class Result {
public:
    Result(T value) : data_(std::in_place_index<0>, std::move(value)) {}

    template <typename E,
              typename = std::enable_if_t<std::is_same_v<E, ApiError> && !std::is_same_v<T, ApiError>>>
    Result(E error) : data_(std::in_place_index<1>, std::move(error)) {}

    static Result failure(ApiError error) { return Result(FailureTag{}, std::move(error)); }

    bool ok() const { return data_.index() == 0; }
    explicit operator bool() const { return ok(); }

    const T& value() const& { return std::get<0>(data_); }
    T& value() & { return std::get<0>(data_); }
    T&& value() && { return std::get<0>(std::move(data_)); }

    const ApiError& error() const { return std::get<1>(data_); }

    T valueOr(T fallback) const& { return ok() ? std::get<0>(data_) : std::move(fallback); }

private:
    struct FailureTag {};
    Result(FailureTag, ApiError error) : data_(std::in_place_index<1>, std::move(error)) {}

    std::variant<T, ApiError> data_;
};

}  // namespace pdm
