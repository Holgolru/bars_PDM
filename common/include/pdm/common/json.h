#pragma once

// JSON-сериализация общих типов (nlohmann/json).
//
// Соглашения формата:
//  * имена полей в camelCase, совпадают с именами полей структур;
//  * время: целое число, миллисекунды Unix (UTC), поля называются ...AtMs или tsMs;
//  * идентификаторы и размеры: целые числа (64 бита);
//  * роли, статусы и коды ошибок: строки (см. toString в role.h, file_status.h, error_code.h);
//  * необязательные поля (std::optional) записываются как null; при чтении null и отсутствие поля
//    одинаково дают пустое значение;
//  * обязательное поле не может отсутствовать или быть null;
//  * лишние неизвестные поля при чтении игнорируются (чтобы новые поля не ломали старых клиентов).
//
// Использование:
//    std::string text = pdm::toJsonString(dto);
//    pdm::Result<pdm::FileDto> r = pdm::fromJsonString<pdm::FileDto>(text);
//    auto list = pdm::fromJsonString<std::vector<pdm::FileDto>>(arrayText);

#include <exception>
#include <string>
#include <string_view>
#include <vector>

#include <nlohmann/json.hpp>

#include "pdm/common/api_error.h"
#include "pdm/common/dto/audit_record_dto.h"
#include "pdm/common/dto/file_dto.h"
#include "pdm/common/dto/folder_dto.h"
#include "pdm/common/dto/lock_info_dto.h"
#include "pdm/common/dto/login_dto.h"
#include "pdm/common/dto/purge_candidate_dto.h"
#include "pdm/common/dto/revision_dto.h"
#include "pdm/common/dto/settings_dto.h"
#include "pdm/common/dto/sync_entry_dto.h"
#include "pdm/common/dto/user_dto.h"
#include "pdm/common/error_code.h"
#include "pdm/common/file_status.h"
#include "pdm/common/result.h"
#include "pdm/common/role.h"

namespace pdm {

// Ошибка формата данных с указанием поля, например: «Поле 'lock.userId': обязательное поле отсутствует».
// Бросается внутри from_json и перехватывается в fromJsonString / fromJsonValue.
class JsonFormatError : public std::exception {
public:
    JsonFormatError(std::string path, std::string reason)
        : path_(std::move(path)), reason_(std::move(reason)) {
        rebuild();
    }

    const char* what() const noexcept override { return message_.c_str(); }
    const std::string& path() const { return path_; }
    const std::string& reason() const { return reason_; }

    // Добавляет имя родительского поля в начало пути (lock + userId -> lock.userId).
    void prependPath(const std::string& parent) {
        path_ = path_.empty() ? parent : parent + "." + path_;
        rebuild();
    }

private:
    void rebuild() {
        message_ = path_.empty() ? reason_ : "Поле '" + path_ + "': " + reason_;
    }

    std::string path_;
    std::string reason_;
    std::string message_;
};

// Преобразования для nlohmann::json (находятся по ADL, вызывать напрямую не нужно).
void to_json(nlohmann::json& j, Role value);
void from_json(const nlohmann::json& j, Role& value);
void to_json(nlohmann::json& j, FileStatus value);
void from_json(const nlohmann::json& j, FileStatus& value);
void to_json(nlohmann::json& j, ErrorCode value);
void from_json(const nlohmann::json& j, ErrorCode& value);

void to_json(nlohmann::json& j, const ApiError& value);
void from_json(const nlohmann::json& j, ApiError& value);

void to_json(nlohmann::json& j, const UserDto& value);
void from_json(const nlohmann::json& j, UserDto& value);
void to_json(nlohmann::json& j, const LoginRequest& value);
void from_json(const nlohmann::json& j, LoginRequest& value);
void to_json(nlohmann::json& j, const LoginResponse& value);
void from_json(const nlohmann::json& j, LoginResponse& value);
void to_json(nlohmann::json& j, const LockInfoDto& value);
void from_json(const nlohmann::json& j, LockInfoDto& value);
void to_json(nlohmann::json& j, const FolderDto& value);
void from_json(const nlohmann::json& j, FolderDto& value);
void to_json(nlohmann::json& j, const FileDto& value);
void from_json(const nlohmann::json& j, FileDto& value);
void to_json(nlohmann::json& j, const RevisionDto& value);
void from_json(const nlohmann::json& j, RevisionDto& value);
void to_json(nlohmann::json& j, const SyncEntryDto& value);
void from_json(const nlohmann::json& j, SyncEntryDto& value);
void to_json(nlohmann::json& j, const AuditRecordDto& value);
void from_json(const nlohmann::json& j, AuditRecordDto& value);
void to_json(nlohmann::json& j, const PurgeCandidateDto& value);
void from_json(const nlohmann::json& j, PurgeCandidateDto& value);
void to_json(nlohmann::json& j, const SettingsDto& value);
void from_json(const nlohmann::json& j, SettingsDto& value);

// Объект (или std::vector объектов) -> компактная строка JSON (UTF-8).
// Некорректные байты UTF-8 в строках заменяются, исключение не бросается.
template <typename T>
std::string toJsonString(const T& value) {
    nlohmann::json j = value;
    return j.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace);
}

// Готовый JSON-объект -> значение типа T или ApiError (ErrorCode::InvalidRequest).
template <typename T>
Result<T> fromJsonValue(const nlohmann::json& j) {
    try {
        return Result<T>(j.get<T>());
    } catch (const JsonFormatError& e) {
        return Result<T>::failure(ApiError{
            ErrorCode::InvalidRequest, std::string("Неверный формат данных. ") + e.what(), e.what()});
    } catch (const nlohmann::json::exception& e) {
        return Result<T>::failure(
            ApiError{ErrorCode::InvalidRequest, "Неверный формат данных.", e.what()});
    }
}

// Текст JSON -> значение типа T или ApiError (ErrorCode::InvalidRequest).
template <typename T>
Result<T> fromJsonString(std::string_view text) {
    nlohmann::json j = nlohmann::json::parse(text.begin(), text.end(), nullptr, false);
    if (j.is_discarded()) {
        return Result<T>::failure(
            ApiError{ErrorCode::InvalidRequest, "Неверный формат данных. Некорректный JSON.", ""});
    }
    return fromJsonValue<T>(j);
}

}  // namespace pdm
