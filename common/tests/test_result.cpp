#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <variant>

#include "pdm/common/result.h"

using namespace pdm;

TEST(ResultTest, HoldsValue) {
    Result<int> r(42);
    EXPECT_TRUE(r.ok());
    EXPECT_TRUE(static_cast<bool>(r));
    EXPECT_EQ(r.value(), 42);
    EXPECT_EQ(r.valueOr(7), 42);
}

TEST(ResultTest, HoldsError) {
    Result<int> r(ApiError{ErrorCode::NotFound, "Файл не найден", "id=5"});
    EXPECT_FALSE(r.ok());
    EXPECT_FALSE(static_cast<bool>(r));
    EXPECT_EQ(r.error().code, ErrorCode::NotFound);
    EXPECT_EQ(r.error().message, "Файл не найден");
    EXPECT_EQ(r.valueOr(7), 7);
}

TEST(ResultTest, WrongAccessThrows) {
    Result<int> ok(1);
    Result<int> bad(ApiError{ErrorCode::Internal, "", ""});
    EXPECT_THROW(ok.error(), std::bad_variant_access);
    EXPECT_THROW(bad.value(), std::bad_variant_access);
}

TEST(ResultTest, ImplicitConversionFromErrorAndValue) {
    auto make = [](bool good) -> Result<std::string> {
        if (good) {
            return std::string("готово");
        }
        return ApiError{ErrorCode::Forbidden, "Нет прав", ""};
    };
    EXPECT_EQ(make(true).value(), "готово");
    EXPECT_EQ(make(false).error().code, ErrorCode::Forbidden);
}

TEST(ResultTest, MoveOnlyValueCanBeTakenOut) {
    Result<std::unique_ptr<int>> r(std::make_unique<int>(5));
    ASSERT_TRUE(r.ok());
    std::unique_ptr<int> p = std::move(r).value();
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(*p, 5);
}

TEST(ResultTest, ResultOfApiErrorUsesFailureFactory) {
    Result<ApiError> failed = Result<ApiError>::failure(ApiError{ErrorCode::Forbidden, "нет прав", ""});
    EXPECT_FALSE(failed.ok());
    EXPECT_EQ(failed.error().code, ErrorCode::Forbidden);

    Result<ApiError> succeeded(ApiError{ErrorCode::NotFound, "значение, а не ошибка", ""});
    EXPECT_TRUE(succeeded.ok());
    EXPECT_EQ(succeeded.value().code, ErrorCode::NotFound);
}

TEST(ResultTest, FailureFactoryWorksForAnyType) {
    auto r = Result<std::string>::failure(ApiError{ErrorCode::Internal, "сбой", ""});
    EXPECT_FALSE(r.ok());
    EXPECT_EQ(r.error().message, "сбой");
}
