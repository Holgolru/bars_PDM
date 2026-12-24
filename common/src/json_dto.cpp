#include "pdm/common/json.h"

#include <cstdint>
#include <limits>
#include <optional>
#include <string>

namespace pdm {

namespace {

using nlohmann::json;

// ---------- вспомогательные функции чтения ----------

const json& expectObject(const json& j) {
    if (!j.is_object()) {
        throw JsonFormatError("", "ожидается JSON-объект");
    }
    return j;
}

const json& require(const json& obj, const char* key) {
    auto it = obj.find(key);
    if (it == obj.end()) {
        throw JsonFormatError(key, "обязательное поле отсутствует");
    }
    return *it;
}

// Поле необязательное: отсутствует или null -> nullptr.
const json* findOptional(const json& obj, const char* key) {
    auto it = obj.find(key);
    if (it == obj.end() || it->is_null()) {
        return nullptr;
    }
    return &*it;
}

std::string toStringValue(const json& v, const char* key) {
    if (!v.is_string()) {
        throw JsonFormatError(key, "ожидается строка");
    }
    return v.get<std::string>();
}

std::int64_t toIntValue(const json& v, const char* key) {
    if (!v.is_number_integer()) {
        throw JsonFormatError(key, "ожидается целое число");
    }
    if (v.is_number_unsigned() &&
        v.get<std::uint64_t>() > static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max())) {
        throw JsonFormatError(key, "число вне допустимого диапазона");
    }
    return v.get<std::int64_t>();
}

bool toBoolValue(const json& v, const char* key) {
    if (!v.is_boolean()) {
        throw JsonFormatError(key, "ожидается логическое значение (true или false)");
    }
    return v.get<bool>();
}

std::string getString(const json& obj, const char* key) {
    return toStringValue(require(obj, key), key);
}

std::int64_t getInt(const json& obj, const char* key) {
    return toIntValue(require(obj, key), key);
}

bool getBool(const json& obj, const char* key) {
    return toBoolValue(require(obj, key), key);
}

std::optional<std::string> getOptString(const json& obj, const char* key) {
    const json* v = findOptional(obj, key);
    return v ? std::optional<std::string>(toStringValue(*v, key)) : std::nullopt;
}

std::optional<std::int64_t> getOptInt(const json& obj, const char* key) {
    const json* v = findOptional(obj, key);
    return v ? std::optional<std::int64_t>(toIntValue(*v, key)) : std::nullopt;
}

// Вложенное значение (объект DTO, роль, статус, код ошибки); ошибки получают путь «поле.подполе».
template <typename T>
T getValue(const json& obj, const char* key) {
    const json& v = require(obj, key);
    try {
        return v.get<T>();
    } catch (JsonFormatError& e) {
        e.prependPath(key);
        throw;
    }
}

template <typename T>
std::optional<T> getOptValue(const json& obj, const char* key) {
    const json* v = findOptional(obj, key);
    if (!v) {
        return std::nullopt;
    }
    try {
        return v->get<T>();
    } catch (JsonFormatError& e) {
        e.prependPath(key);
        throw;
    }
}

// ---------- вспомогательные функции записи ----------

template <typename T>
json optionalToJson(const std::optional<T>& value) {
    return value ? json(*value) : json(nullptr);
}

}  // namespace

// ---------- перечисления ----------

void to_json(json& j, Role value) {
    j = std::string(toString(value));
}

void from_json(const json& j, Role& value) {
    if (!j.is_string()) {
        throw JsonFormatError("", "ожидается строка с кодом роли");
    }
    const auto text = j.get<std::string>();
    auto parsed = roleFromString(text);
    if (!parsed) {
        throw JsonFormatError("", "неизвестная роль '" + text + "'");
    }
    value = *parsed;
}

void to_json(json& j, FileStatus value) {
    j = std::string(toString(value));
}

void from_json(const json& j, FileStatus& value) {
    if (!j.is_string()) {
        throw JsonFormatError("", "ожидается строка с кодом статуса");
    }
    const auto text = j.get<std::string>();
    auto parsed = fileStatusFromString(text);
    if (!parsed) {
        throw JsonFormatError("", "неизвестный статус '" + text + "'");
    }
    value = *parsed;
}

void to_json(json& j, ErrorCode value) {
    j = std::string(toString(value));
}

void from_json(const json& j, ErrorCode& value) {
    if (!j.is_string()) {
        throw JsonFormatError("", "ожидается строка с кодом ошибки");
    }
    const auto text = j.get<std::string>();
    auto parsed = errorCodeFromString(text);
    if (!parsed) {
        throw JsonFormatError("", "неизвестный код ошибки '" + text + "'");
    }
    value = *parsed;
}

// ---------- ApiError ----------

void to_json(json& j, const ApiError& v) {
    j = json::object();
    j["code"] = v.code;
    j["message"] = v.message;
    j["details"] = v.details;
}

void from_json(const json& j, ApiError& v) {
    expectObject(j);
    v.code = getValue<ErrorCode>(j, "code");
    v.message = getOptString(j, "message").value_or("");
    v.details = getOptString(j, "details").value_or("");
}

// ---------- пользователи и вход ----------

void to_json(json& j, const UserDto& v) {
    j = json::object();
    j["id"] = v.id;
    j["login"] = v.login;
    j["role"] = v.role;
    j["isActive"] = v.isActive;
    j["createdAtMs"] = v.createdAtMs;
}

void from_json(const json& j, UserDto& v) {
    expectObject(j);
    v.id = getInt(j, "id");
    v.login = getString(j, "login");
    v.role = getValue<Role>(j, "role");
    v.isActive = getBool(j, "isActive");
    v.createdAtMs = getInt(j, "createdAtMs");
}

void to_json(json& j, const LoginRequest& v) {
    j = json::object();
    j["login"] = v.login;
    j["password"] = v.password;
}

void from_json(const json& j, LoginRequest& v) {
    expectObject(j);
    v.login = getString(j, "login");
    v.password = getString(j, "password");
}

void to_json(json& j, const LoginResponse& v) {
    j = json::object();
    j["token"] = v.token;
    j["expiresAtMs"] = v.expiresAtMs;
    j["user"] = v.user;
    j["apiVersion"] = v.apiVersion;
    j["pollIntervalSeconds"] = v.pollIntervalSeconds;
}

void from_json(const json& j, LoginResponse& v) {
    expectObject(j);
    v.token = getString(j, "token");
    v.expiresAtMs = getInt(j, "expiresAtMs");
    v.user = getValue<UserDto>(j, "user");
    v.apiVersion = getInt(j, "apiVersion");
    v.pollIntervalSeconds = getInt(j, "pollIntervalSeconds");
}

// ---------- блокировка, папки, файлы ----------

void to_json(json& j, const LockInfoDto& v) {
    j = json::object();
    j["userId"] = v.userId;
    j["login"] = v.login;
    j["lockedAtMs"] = v.lockedAtMs;
}

void from_json(const json& j, LockInfoDto& v) {
    expectObject(j);
    v.userId = getInt(j, "userId");
    v.login = getString(j, "login");
    v.lockedAtMs = getInt(j, "lockedAtMs");
}

void to_json(json& j, const FolderDto& v) {
    j = json::object();
    j["id"] = v.id;
    j["parentId"] = optionalToJson(v.parentId);
    j["name"] = v.name;
    j["deletedAtMs"] = optionalToJson(v.deletedAtMs);
}

void from_json(const json& j, FolderDto& v) {
    expectObject(j);
    v.id = getInt(j, "id");
    v.parentId = getOptInt(j, "parentId");
    v.name = getString(j, "name");
    v.deletedAtMs = getOptInt(j, "deletedAtMs");
}

void to_json(json& j, const FileDto& v) {
    j = json::object();
    j["id"] = v.id;
    j["folderId"] = v.folderId;
    j["name"] = v.name;
    j["designation"] = v.designation;
    j["title"] = v.title;
    j["status"] = v.status;
    j["currentRevisionNo"] = v.currentRevisionNo;
    j["sizeBytes"] = v.sizeBytes;
    j["sha256"] = v.sha256;
    j["lock"] = optionalToJson(v.lock);
    j["deletedAtMs"] = optionalToJson(v.deletedAtMs);
    j["createdAtMs"] = v.createdAtMs;
    j["modifiedAtMs"] = v.modifiedAtMs;
}

void from_json(const json& j, FileDto& v) {
    expectObject(j);
    v.id = getInt(j, "id");
    v.folderId = getInt(j, "folderId");
    v.name = getString(j, "name");
    v.designation = getString(j, "designation");
    v.title = getString(j, "title");
    v.status = getValue<FileStatus>(j, "status");
    v.currentRevisionNo = getInt(j, "currentRevisionNo");
    v.sizeBytes = getInt(j, "sizeBytes");
    v.sha256 = getString(j, "sha256");
    v.lock = getOptValue<LockInfoDto>(j, "lock");
    v.deletedAtMs = getOptInt(j, "deletedAtMs");
    v.createdAtMs = getInt(j, "createdAtMs");
    v.modifiedAtMs = getInt(j, "modifiedAtMs");
}

void to_json(json& j, const RevisionDto& v) {
    j = json::object();
    j["fileId"] = v.fileId;
    j["revNo"] = v.revNo;
    j["sizeBytes"] = v.sizeBytes;
    j["sha256"] = v.sha256;
    j["comment"] = v.comment;
    j["createdBy"] = v.createdBy;
    j["createdAtMs"] = v.createdAtMs;
    j["sourceRevNo"] = optionalToJson(v.sourceRevNo);
    j["purged"] = v.purged;
}

void from_json(const json& j, RevisionDto& v) {
    expectObject(j);
    v.fileId = getInt(j, "fileId");
    v.revNo = getInt(j, "revNo");
    v.sizeBytes = getInt(j, "sizeBytes");
    v.sha256 = getString(j, "sha256");
    v.comment = getString(j, "comment");
    v.createdBy = getString(j, "createdBy");
    v.createdAtMs = getInt(j, "createdAtMs");
    v.sourceRevNo = getOptInt(j, "sourceRevNo");
    v.purged = getBool(j, "purged");
}

void to_json(json& j, const SyncEntryDto& v) {
    j = json::object();
    j["fileId"] = v.fileId;
    j["folderId"] = v.folderId;
    j["name"] = v.name;
    j["revNo"] = v.revNo;
    j["sizeBytes"] = v.sizeBytes;
    j["sha256"] = v.sha256;
    j["status"] = v.status;
    j["lock"] = optionalToJson(v.lock);
    j["deleted"] = v.deleted;
}

void from_json(const json& j, SyncEntryDto& v) {
    expectObject(j);
    v.fileId = getInt(j, "fileId");
    v.folderId = getInt(j, "folderId");
    v.name = getString(j, "name");
    v.revNo = getInt(j, "revNo");
    v.sizeBytes = getInt(j, "sizeBytes");
    v.sha256 = getString(j, "sha256");
    v.status = getValue<FileStatus>(j, "status");
    v.lock = getOptValue<LockInfoDto>(j, "lock");
    v.deleted = getBool(j, "deleted");
}

// ---------- аудит, очистка, настройки ----------

void to_json(json& j, const AuditRecordDto& v) {
    j = json::object();
    j["id"] = v.id;
    j["tsMs"] = v.tsMs;
    j["userId"] = optionalToJson(v.userId);
    j["userLogin"] = v.userLogin;
    j["action"] = v.action;
    j["objectType"] = v.objectType;
    j["objectId"] = optionalToJson(v.objectId);
    j["details"] = v.details;
}

void from_json(const json& j, AuditRecordDto& v) {
    expectObject(j);
    v.id = getInt(j, "id");
    v.tsMs = getInt(j, "tsMs");
    v.userId = getOptInt(j, "userId");
    v.userLogin = getString(j, "userLogin");
    v.action = getString(j, "action");
    v.objectType = getString(j, "objectType");
    v.objectId = getOptInt(j, "objectId");
    v.details = getString(j, "details");
}

void to_json(json& j, const PurgeCandidateDto& v) {
    j = json::object();
    j["fileId"] = v.fileId;
    j["fileName"] = v.fileName;
    j["revNo"] = v.revNo;
    j["sizeBytes"] = v.sizeBytes;
    j["createdAtMs"] = v.createdAtMs;
}

void from_json(const json& j, PurgeCandidateDto& v) {
    expectObject(j);
    v.fileId = getInt(j, "fileId");
    v.fileName = getString(j, "fileName");
    v.revNo = getInt(j, "revNo");
    v.sizeBytes = getInt(j, "sizeBytes");
    v.createdAtMs = getInt(j, "createdAtMs");
}

void to_json(json& j, const SettingsDto& v) {
    j = json::object();
    j["tokenTtlMinutes"] = v.tokenTtlMinutes;
    j["passwordMinLength"] = v.passwordMinLength;
    j["passwordRequireLetterAndDigit"] = v.passwordRequireLetterAndDigit;
    j["pollIntervalSeconds"] = v.pollIntervalSeconds;
    j["backupEnabled"] = v.backupEnabled;
    j["backupTime"] = v.backupTime;
    j["backupRetentionDays"] = v.backupRetentionDays;
}

void from_json(const json& j, SettingsDto& v) {
    expectObject(j);
    v.tokenTtlMinutes = getInt(j, "tokenTtlMinutes");
    v.passwordMinLength = getInt(j, "passwordMinLength");
    v.passwordRequireLetterAndDigit = getBool(j, "passwordRequireLetterAndDigit");
    v.pollIntervalSeconds = getInt(j, "pollIntervalSeconds");
    v.backupEnabled = getBool(j, "backupEnabled");
    v.backupTime = getString(j, "backupTime");
    v.backupRetentionDays = getInt(j, "backupRetentionDays");
}

}  // namespace pdm