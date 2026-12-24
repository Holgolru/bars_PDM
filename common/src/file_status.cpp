#include "pdm/common/file_status.h"

namespace pdm {

std::string toString(FileStatus status) {
    switch (status) {
        case FileStatus::InWork:   return "in_work";
        case FileStatus::OnReview: return "on_review";
        case FileStatus::Approved: return "approved";
    }
    return "unknown";
}

std::optional<FileStatus> fileStatusFromString(const std::string& text) {
    if (text == "in_work")   return FileStatus::InWork;
    if (text == "on_review") return FileStatus::OnReview;
    if (text == "approved")  return FileStatus::Approved;
    return std::nullopt;
}

}  // namespace pdm