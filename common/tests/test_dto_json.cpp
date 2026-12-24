#include <gtest/gtest.h>

#include <cstdint>
#include <limits>
#include <set>
#include <string>
#include <vector>

#include "pdm/common/api_version.h"
#include "pdm/common/json.h"

using namespace pdm;
using nlohmann::json;

namespace {

// ---------- образцы данных ----------

UserDto sampleUser() {
    UserDto v;
    v.id = 7;
    v.login = "ivanov";
    v.role = Role::Editor;
    v.isActive = true;
    v.createdAtMs = 1765800000000;
    return v;
}

LockInfoDto sampleLock() {
    LockInfoDto v;
    v.userId = 7;
    v.login = "ivanov";
    v.lockedAtMs = 1765800123456;
    return v;
}

FileDto sampleFile(bool withOptionals) {
    FileDto v;
    v.id = 101;
    v.folderId = 12;
    v.name = "Корпус_01.m3d";
    v.designation = "АБВГ.123456.001";
    v.title = "Корпус «основной»";
    v.status = FileStatus::OnReview;
    v.currentRevisionNo = 3;
    v.sizeBytes = 1073741824;
    v.sha256 = "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855";
    v.createdAtMs = 1765000000000;
    v.modifiedAtMs = 1765800000000;
    if (withOptionals) {
        v.lock = sampleLock();
        v.deletedAtMs = 1765900000000;
    }
    return v;
}

SyncEntryDto sampleSync(bool withOptionals) {
    SyncEntryDto v;
    v.fileId = 101;
    v.folderId = 12;
    v.name = "Корпус_01.m3d";
    v.revNo = 3;
    v.sizeBytes = 2097152;
    v.sha256 = "abc";
    v.status = FileStatus::Approved;
    v.deleted = withOptionals;
    if (withOptionals) {
        v.lock = sampleLock();
    }
    return v;
}

// ---------- проверка «объект -> JSON -> объект» ----------

template <typename T>
void expectRoundTrip(const T& original) {
    const std::string text = toJsonString(original);
    auto parsed = fromJsonString<T>(text);
    ASSERT_TRUE(parsed.ok()) << parsed.error().message << " | " << text;
    EXPECT_EQ(parsed.value(), original) << text;
}

template <typename T>
ApiError expectParseError(const std::string& text) {
    auto parsed = fromJsonString<T>(text);
    EXPECT_FALSE(parsed.ok()) << "ожидалась ошибка для: " << text;
    if (parsed.ok()) {
        return ApiError{};
    }
    EXPECT_EQ(parsed.error().code, ErrorCode::InvalidRequest);
    return parsed.error();
}

std::set<std::string> keysOf(const json& obj) {
    std::set<std::string> keys;
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        keys.insert(it.key());
    }
    return keys;
}

}  // namespace

// ---------- «объект -> JSON -> объект» для каждого DTO ----------

TEST(DtoJsonRoundTrip, UserDto) {
    expectRoundTrip(sampleUser());
    UserDto inactive = sampleUser();
    inactive.role = Role::Viewer;
    inactive.isActive = false;
    expectRoundTrip(inactive);
}

TEST(DtoJsonRoundTrip, LoginRequestAndResponse) {
    expectRoundTrip(LoginRequest{"ivanov", "п@роль \"с\" кавычками"});

    LoginResponse resp;
    resp.token = "tok_0123456789abcdef";
    resp.expiresAtMs = 1765843200000;
    resp.user = sampleUser();
    resp.apiVersion = kApiVersion;
    resp.pollIntervalSeconds = 60;
    expectRoundTrip(resp);
}

TEST(DtoJsonRoundTrip, LockInfoDto) {
    expectRoundTrip(sampleLock());
}

TEST(DtoJsonRoundTrip, FolderDto) {
    FolderDto root;
    root.id = 1;
    root.name = "Корень";
    expectRoundTrip(root);  // parentId и deletedAtMs не заданы

    FolderDto child;
    child.id = 2;
    child.parentId = 1;
    child.name = "Изделие 1";
    child.deletedAtMs = 1765900000000;
    expectRoundTrip(child);
}

TEST(DtoJsonRoundTrip, FileDto) {
    expectRoundTrip(sampleFile(false));
    expectRoundTrip(sampleFile(true));
}

TEST(DtoJsonRoundTrip, RevisionDto) {
    RevisionDto plain;
    plain.fileId = 101;
    plain.revNo = 1;
    plain.sizeBytes = 2048;
    plain.sha256 = "aa";
    plain.comment = "Первая версия";
    plain.createdBy = "ivanov";
    plain.createdAtMs = 1765000000000;
    expectRoundTrip(plain);

    RevisionDto rollback = plain;
    rollback.revNo = 4;
    rollback.sourceRevNo = 2;
    rollback.purged = true;
    expectRoundTrip(rollback);
}

TEST(DtoJsonRoundTrip, SyncEntryDto) {
    expectRoundTrip(sampleSync(false));
    expectRoundTrip(sampleSync(true));
}

TEST(DtoJsonRoundTrip, AuditRecordDto) {
    AuditRecordDto failedLogin;
    failedLogin.id = 5;
    failedLogin.tsMs = 1765800000000;
    failedLogin.action = "login_failed";
    failedLogin.objectType = "user";
    failedLogin.details = "login=petrov";
    expectRoundTrip(failedLogin);  // userId и objectId не заданы

    AuditRecordDto download = failedLogin;
    download.userId = 7;
    download.userLogin = "ivanov";
    download.action = "download";
    download.objectType = "file";
    download.objectId = 101;
    expectRoundTrip(download);
}

TEST(DtoJsonRoundTrip, PurgeCandidateDto) {
    PurgeCandidateDto v;
    v.fileId = 101;
    v.fileName = "Корпус_01.m3d";
    v.revNo = 1;
    v.sizeBytes = 123456789;
    v.createdAtMs = 1765000000000;
    expectRoundTrip(v);
}

TEST(DtoJsonRoundTrip, SettingsDto) {
    SettingsDto v;
    v.tokenTtlMinutes = 720;
    v.passwordMinLength = 8;
    v.passwordRequireLetterAndDigit = true;
    v.pollIntervalSeconds = 60;
    v.backupEnabled = true;
    v.backupTime = "02:00";
    v.backupRetentionDays = 14;
    expectRoundTrip(v);
}

TEST(DtoJsonRoundTrip, ApiErrorAndEnums) {
    expectRoundTrip(ApiError{ErrorCode::FileLocked, "Файл взят в работу: Иванов", "fileId=101"});
    for (ErrorCode code : allErrorCodes()) {
        expectRoundTrip(ApiError{code, "m", "d"});
    }
    expectRoundTrip(Role::Admin);
    expectRoundTrip(FileStatus::Approved);
}

TEST(DtoJsonRoundTrip, VectorsOfDtos) {
    std::vector<FileDto> files{sampleFile(false), sampleFile(true)};
    expectRoundTrip(files);

    std::vector<FileDto> none;
    expectRoundTrip(none);
    EXPECT_EQ(toJsonString(none), "[]");
}

TEST(DtoJsonRoundTrip, Int64Extremes) {
    FileDto v = sampleFile(false);
    v.id = std::numeric_limits<std::int64_t>::max();
    v.sizeBytes = std::numeric_limits<std::int64_t>::max();
    v.createdAtMs = std::numeric_limits<std::int64_t>::min();
    expectRoundTrip(v);
}

TEST(DtoJsonRoundTrip, UnicodeAndSpecialCharacters) {
    FileDto v = sampleFile(false);
    v.name = "Деталь \"№1\" \\ путь/имя\nновая строка\tтаб 😀.cdw";
    v.title = "";
    expectRoundTrip(v);
}

TEST(DtoJsonRoundTrip, InvalidUtf8IsReplacedNotThrown) {
    FileDto v = sampleFile(false);
    v.name = std::string("bad\xff\xfe name");
    std::string text;
    EXPECT_NO_THROW(text = toJsonString(v));
    auto parsed = fromJsonString<FileDto>(text);
    ASSERT_TRUE(parsed.ok());
    EXPECT_NE(parsed.value().name.find("bad"), std::string::npos);
}

// ---------- формат JSON ----------

TEST(DtoJsonFormat, LoginRequestFieldNames) {
    json j = json::parse(toJsonString(LoginRequest{"a", "b"}));
    EXPECT_EQ(keysOf(j), (std::set<std::string>{"login", "password"}));
}

TEST(DtoJsonFormat, FileDtoFieldNamesAndValues) {
    json j = json::parse(toJsonString(sampleFile(false)));
    EXPECT_EQ(keysOf(j),
              (std::set<std::string>{"id", "folderId", "name", "designation", "title", "status",
                                     "currentRevisionNo", "sizeBytes", "sha256", "lock",
                                     "deletedAtMs", "createdAtMs", "modifiedAtMs"}));
    EXPECT_EQ(j["status"], "on_review");
    EXPECT_TRUE(j["lock"].is_null());          // необязательные поля пишутся как null
    EXPECT_TRUE(j["deletedAtMs"].is_null());
    EXPECT_TRUE(j["id"].is_number_integer());
}

TEST(DtoJsonFormat, ApiErrorFormat) {
    json j = json::parse(toJsonString(ApiError{ErrorCode::NameTaken, "Имя занято", ""}));
    EXPECT_EQ(keysOf(j), (std::set<std::string>{"code", "message", "details"}));
    EXPECT_EQ(j["code"], "name_taken");
}

// ---------- ошибки чтения ----------

TEST(DtoJsonErrors, MissingRequiredFieldNamesTheField) {
    json j = json::parse(toJsonString(sampleUser()));
    j.erase("login");
    ApiError e = expectParseError<UserDto>(j.dump());
    EXPECT_NE(e.message.find("login"), std::string::npos) << e.message;
    EXPECT_NE(e.message.find("обязательное поле отсутствует"), std::string::npos) << e.message;
}

TEST(DtoJsonErrors, NullInRequiredFieldIsRejected) {
    json j = json::parse(toJsonString(sampleUser()));
    j["login"] = nullptr;
    ApiError e = expectParseError<UserDto>(j.dump());
    EXPECT_NE(e.message.find("login"), std::string::npos) << e.message;
}

TEST(DtoJsonErrors, WrongStringType) {
    json j = json::parse(toJsonString(sampleUser()));
    j["login"] = 123;
    ApiError e = expectParseError<UserDto>(j.dump());
    EXPECT_NE(e.message.find("login"), std::string::npos) << e.message;
    EXPECT_NE(e.message.find("строка"), std::string::npos) << e.message;
}

TEST(DtoJsonErrors, WrongIntegerType) {
    for (const char* bad : {"\"5\"", "1.5", "true", "null", "[1]"}) {
        json j = json::parse(toJsonString(sampleUser()));
        j["id"] = json::parse(bad);
        ApiError e = expectParseError<UserDto>(j.dump());
        EXPECT_NE(e.message.find("id"), std::string::npos) << bad << ": " << e.message;
    }
}

TEST(DtoJsonErrors, IntegerOutOfRange) {
    json j = json::parse(toJsonString(sampleUser()));
    j["id"] = json::parse("18446744073709551615");
    ApiError e = expectParseError<UserDto>(j.dump());
    EXPECT_NE(e.message.find("диапазон"), std::string::npos) << e.message;
}

TEST(DtoJsonErrors, WrongBoolType) {
    json j = json::parse(toJsonString(sampleUser()));
    j["isActive"] = "yes";
    ApiError e = expectParseError<UserDto>(j.dump());
    EXPECT_NE(e.message.find("isActive"), std::string::npos) << e.message;
}

TEST(DtoJsonErrors, UnknownEnumValues) {
    json user = json::parse(toJsonString(sampleUser()));
    user["role"] = "root";
    ApiError e1 = expectParseError<UserDto>(user.dump());
    EXPECT_NE(e1.message.find("role"), std::string::npos) << e1.message;
    EXPECT_NE(e1.message.find("root"), std::string::npos) << e1.message;

    json file = json::parse(toJsonString(sampleFile(false)));
    file["status"] = "draft";
    ApiError e2 = expectParseError<FileDto>(file.dump());
    EXPECT_NE(e2.message.find("status"), std::string::npos) << e2.message;

    json err = json::parse(toJsonString(ApiError{}));
    err["code"] = "no_such_code";
    expectParseError<ApiError>(err.dump());

    json wrongType = json::parse(toJsonString(sampleUser()));
    wrongType["role"] = 1;
    expectParseError<UserDto>(wrongType.dump());
}

TEST(DtoJsonErrors, OptionalFieldAbsentOrNullIsEmpty) {
    json j = json::parse(toJsonString(sampleFile(true)));
    j.erase("lock");
    j["deletedAtMs"] = nullptr;
    auto parsed = fromJsonString<FileDto>(j.dump());
    ASSERT_TRUE(parsed.ok()) << parsed.error().message;
    EXPECT_FALSE(parsed.value().lock.has_value());
    EXPECT_FALSE(parsed.value().deletedAtMs.has_value());
}

TEST(DtoJsonErrors, OptionalFieldWithWrongTypeIsRejected) {
    json j = json::parse(toJsonString(sampleFile(false)));
    j["deletedAtMs"] = "вчера";
    ApiError e = expectParseError<FileDto>(j.dump());
    EXPECT_NE(e.message.find("deletedAtMs"), std::string::npos) << e.message;
}

TEST(DtoJsonErrors, NestedErrorShowsFullPath) {
    json missing = json::parse(toJsonString(sampleFile(true)));
    missing["lock"].erase("userId");
    ApiError e1 = expectParseError<FileDto>(missing.dump());
    EXPECT_NE(e1.message.find("lock.userId"), std::string::npos) << e1.message;

    json notObject = json::parse(toJsonString(sampleFile(true)));
    notObject["lock"] = 5;
    ApiError e2 = expectParseError<FileDto>(notObject.dump());
    EXPECT_NE(e2.message.find("lock"), std::string::npos) << e2.message;
    EXPECT_NE(e2.message.find("объект"), std::string::npos) << e2.message;

    LoginResponse resp;
    resp.user = sampleUser();
    json loginResp = json::parse(toJsonString(resp));
    loginResp["user"]["role"] = "boss";
    ApiError e3 = expectParseError<LoginResponse>(loginResp.dump());
    EXPECT_NE(e3.message.find("user.role"), std::string::npos) << e3.message;
}

TEST(DtoJsonErrors, ElementOfArrayWithErrorFailsWholeArray) {
    json arr = json::array();
    arr.push_back(json::parse(toJsonString(sampleFile(false))));
    json bad = json::parse(toJsonString(sampleFile(false)));
    bad.erase("name");
    arr.push_back(bad);
    expectParseError<std::vector<FileDto>>(arr.dump());
}

TEST(DtoJsonErrors, NotAnObject) {
    for (const char* text : {"[]", "42", "\"text\"", "null", "true"}) {
        ApiError e = expectParseError<UserDto>(text);
        EXPECT_NE(e.message.find("объект"), std::string::npos) << text << ": " << e.message;
    }
}

TEST(DtoJsonErrors, ArrayExpectedForVector) {
    expectParseError<std::vector<FileDto>>("{}");
    expectParseError<std::vector<FileDto>>("5");
}

TEST(DtoJsonErrors, MalformedJsonText) {
    for (const char* text : {"", "{", "{\"id\":", "not json", "{'id': 1}", "{\"id\": 1,}"}) {
        ApiError e = expectParseError<UserDto>(text);
        EXPECT_NE(e.message.find("JSON"), std::string::npos) << text << ": " << e.message;
    }
}

TEST(DtoJsonErrors, UnknownExtraFieldsAreIgnored) {
    json j = json::parse(toJsonString(sampleUser()));
    j["futureField"] = {{"a", 1}};
    j["another"] = "x";
    auto parsed = fromJsonString<UserDto>(j.dump());
    ASSERT_TRUE(parsed.ok()) << parsed.error().message;
    EXPECT_EQ(parsed.value(), sampleUser());
}

TEST(DtoJsonErrors, ApiErrorWithoutOptionalTexts) {
    auto parsed = fromJsonString<ApiError>(R"({"code":"forbidden"})");
    ASSERT_TRUE(parsed.ok()) << parsed.error().message;
    EXPECT_EQ(parsed.value().code, ErrorCode::Forbidden);
    EXPECT_TRUE(parsed.value().message.empty());
    EXPECT_TRUE(parsed.value().details.empty());

    expectParseError<ApiError>(R"({"message":"нет кода"})");
}

TEST(DtoJsonErrors, ErrorDetailsKeepTechnicalText) {
    json j = json::parse(toJsonString(sampleUser()));
    j.erase("id");
    ApiError e = expectParseError<UserDto>(j.dump());
    EXPECT_FALSE(e.details.empty());
}
