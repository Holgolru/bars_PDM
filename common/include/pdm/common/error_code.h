#pragma once

#include <optional>
#include <string>
#include <vector>

namespace pdm {

// Коды ошибок API
// новый код добавляется ПЕРЕД Internal

enum class ErrorCode {
    InvalidRequest,           // неверный формат запроса или значения полей
    Unauthorized,             // токен отсутствует, неверен или просрочен
    InvalidCredentials,       // неверный логин или пароль
    UserDisabled,             // учётная запись заблокирована
    Forbidden,                // у роли нет права на действие
    NotFound,                 // объект не найден
    NameTaken,                // имя файла или папки уже занято
    FolderNotEmpty,           // удаление непустой папки
    FileLocked,               // файл взят в работу другим пользователем
    NotLockOwner,             // файл не взят в работу текущим пользователем
    InvalidStatusTransition,  // недопустимый переход статуса или действие при этом статусе
    FileDeleted,              // операция над удалённым файлом
    RevisionPurged,           // ревизия очищена с сервера
    PasswordPolicyViolation,  // пароль не соответствует политике
    FileTooLarge,             // превышен лимит размера файла
    InvalidFileType,          // недопустимое расширение или сигнатура файла
    ApiVersionMismatch,       // несовместимая версия API
    ServiceUnavailable,       // сервис временно недоступен
    Internal,                 // внутренняя ошибка сервера (ВСЕГДА последний)
};

// код ошибки для JSON
std::string toString(ErrorCode code);

std::optional<ErrorCode> errorCodeFromString(std::string text);

// HTTP-статус, с которым сервер возвращает ошибку
int httpStatus(ErrorCode code);

// Все коды ошибок в порядке перечисления (для тестов)
const std::vector<ErrorCode>& allErrorCodes();

}  // namespace pdm
