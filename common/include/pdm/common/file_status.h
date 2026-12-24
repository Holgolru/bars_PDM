#pragma once

#include <optional>
#include <string>

namespace pdm {

// Статус файла
enum class FileStatus {
    InWork,
    OnReview,
    Approved,
};

std::string toString(FileStatus status);

std::optional<FileStatus> fileStatusFromString(const std::string& text);

}  // namespace pdm