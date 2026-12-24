#include <gtest/gtest.h>

#include <algorithm>
#include <cctype>
#include <set>
#include <string>
#include <vector>

#include "pdm/common/api_error.h"
#include "pdm/common/api_version.h"
#include "pdm/common/error_code.h"
#include "pdm/common/file_status.h"
#include "pdm/common/project_info.h"
#include "pdm/common/role.h"

using namespace pdm;

// ---------- Role ----------

TEST(RoleTest, ToStringGivesStableCodes) {
    EXPECT_EQ(toString(Role::Admin), "admin");
    EXPECT_EQ(toString(Role::Editor), "editor");
    EXPECT_EQ(toString(Role::Viewer), "viewer");
}

TEST(RoleTest, RoundTrip) {
    for (Role role : {Role::Admin, Role::Editor, Role::Viewer}) {
        auto parsed = roleFromString(toString(role));
        ASSERT_TRUE(parsed.has_value());
        EXPECT_EQ(*parsed, role);
    }
}

TEST(RoleTest, UnknownValueIsRejected) {
    EXPECT_FALSE(roleFromString("").has_value());
    EXPECT_FALSE(roleFromString("root").has_value());
    EXPECT_FALSE(roleFromString("ADMIN").has_value());   // регистр важен
    EXPECT_FALSE(roleFromString(" admin").has_value());  // пробелы не отбрасываются
}

TEST(RoleTest, OutOfRangeEnumValueHasUnknownName) {
    EXPECT_EQ(toString(static_cast<Role>(99)), "unknown");
}

// ---------- FileStatus ----------

TEST(FileStatusTest, ToStringGivesStableCodes) {
    EXPECT_EQ(toString(FileStatus::InWork), "in_work");
    EXPECT_EQ(toString(FileStatus::OnReview), "on_review");
    EXPECT_EQ(toString(FileStatus::Approved), "approved");
}

TEST(FileStatusTest, RoundTrip) {
    for (FileStatus status : {FileStatus::InWork, FileStatus::OnReview, FileStatus::Approved}) {
        auto parsed = fileStatusFromString(toString(status));
        ASSERT_TRUE(parsed.has_value());
        EXPECT_EQ(*parsed, status);
    }
}

TEST(FileStatusTest, UnknownValueIsRejected) {
    EXPECT_FALSE(fileStatusFromString("").has_value());
    EXPECT_FALSE(fileStatusFromString("draft").has_value());
    EXPECT_FALSE(fileStatusFromString("IN_WORK").has_value());
}

TEST(FileStatusTest, OutOfRangeEnumValueHasUnknownName) {
    EXPECT_EQ(toString(static_cast<FileStatus>(99)), "unknown");
}

// ---------- ErrorCode ----------

TEST(ErrorCodeTest, TableFollowsEnumerationOrder) {
    const auto& codes = allErrorCodes();
    ASSERT_FALSE(codes.empty());
    for (std::size_t i = 0; i < codes.size(); ++i) {
        EXPECT_EQ(static_cast<std::size_t>(codes[i]), i) << "позиция " << i;
    }
    EXPECT_EQ(codes.back(), ErrorCode::Internal);
}

TEST(ErrorCodeTest, NamesAreUniqueAndWellFormed) {
    std::set<std::string> names;
    for (ErrorCode code : allErrorCodes()) {
        std::string name(toString(code));
        EXPECT_FALSE(name.empty());
        EXPECT_NE(name, "unknown");
        EXPECT_TRUE(std::all_of(name.begin(), name.end(), [](unsigned char c) {
            return std::islower(c) || c == '_';
        })) << "имя не в формате snake_case: " << name;
        EXPECT_TRUE(names.insert(name).second) << "повторяющееся имя: " << name;
    }
}

TEST(ErrorCodeTest, RoundTrip) {
    for (ErrorCode code : allErrorCodes()) {
        auto parsed = errorCodeFromString(toString(code));
        ASSERT_TRUE(parsed.has_value()) << toString(code);
        EXPECT_EQ(*parsed, code);
    }
}

TEST(ErrorCodeTest, UnknownValueIsRejected) {
    EXPECT_FALSE(errorCodeFromString("").has_value());
    EXPECT_FALSE(errorCodeFromString("no_such_error").has_value());
    EXPECT_FALSE(errorCodeFromString("FORBIDDEN").has_value());
    EXPECT_FALSE(errorCodeFromString("unknown").has_value());
}

TEST(ErrorCodeTest, HttpStatusIsAnErrorStatus) {
    for (ErrorCode code : allErrorCodes()) {
        int status = httpStatus(code);
        EXPECT_GE(status, 400) << toString(code);
        EXPECT_LE(status, 599) << toString(code);
    }
}

TEST(ErrorCodeTest, SelectedHttpStatuses) {
    EXPECT_EQ(httpStatus(ErrorCode::Unauthorized), 401);
    EXPECT_EQ(httpStatus(ErrorCode::Forbidden), 403);
    EXPECT_EQ(httpStatus(ErrorCode::NotFound), 404);
    EXPECT_EQ(httpStatus(ErrorCode::FileLocked), 409);
    EXPECT_EQ(httpStatus(ErrorCode::FileTooLarge), 413);
    EXPECT_EQ(httpStatus(ErrorCode::ServiceUnavailable), 503);
    EXPECT_EQ(httpStatus(ErrorCode::Internal), 500);
}

TEST(ErrorCodeTest, OutOfRangeEnumValueIsHandled) {
    auto bad = static_cast<ErrorCode>(999);
    EXPECT_EQ(toString(bad), "unknown");
    EXPECT_EQ(httpStatus(bad), 500);
}

// ---------- ApiError ----------

TEST(ApiErrorTest, DefaultIsInternalWithEmptyTexts) {
    ApiError error;
    EXPECT_EQ(error.code, ErrorCode::Internal);
    EXPECT_TRUE(error.message.empty());
    EXPECT_TRUE(error.details.empty());
}

TEST(ApiErrorTest, EqualityComparesAllFields) {
    ApiError a{ErrorCode::FileLocked, "Файл взят в работу: Иванов", ""};
    ApiError b = a;
    EXPECT_EQ(a, b);

    b.message = "Другой текст";
    EXPECT_NE(a, b);

    b = a;
    b.code = ErrorCode::Forbidden;
    EXPECT_NE(a, b);

    b = a;
    b.details = "id=42";
    EXPECT_NE(a, b);
}

// ---------- ApiVersion ----------

TEST(ApiVersionTest, VersionIsPositive) {
    EXPECT_GE(kApiVersion, 1);
}

TEST(ApiVersionTest, PathPrefixMatchesVersion) {
    EXPECT_EQ(std::string(kApiPathPrefix), "/api/v" + std::to_string(kApiVersion));
}

TEST(ApiVersionTest, CompatibilityMeansExactMatch) {
    EXPECT_TRUE(isApiVersionCompatible(kApiVersion));
    EXPECT_FALSE(isApiVersionCompatible(kApiVersion + 1));
    EXPECT_FALSE(isApiVersionCompatible(kApiVersion - 1));
    EXPECT_FALSE(isApiVersionCompatible(0));
}

// ---------- ProjectInfo (из этапа 0.1) ----------

TEST(ProjectInfoTest, NameAndVersionAreNotEmpty) {
    EXPECT_STREQ(projectName(), "pdm");
    EXPECT_GT(std::string(projectVersion()).size(), 0u);
}