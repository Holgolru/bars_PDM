#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <tuple>

#include "pdm/common/dto/lock_info_dto.h"
#include "pdm/common/file_status.h"

namespace pdm {

// Строка ответа синхронизации
struct SyncEntryDto {
    std::int64_t fileId = 0;
    std::int64_t folderId = 0;
    std::string name;
    std::int64_t revNo = 0;
    std::int64_t sizeBytes = 0;
    std::string sha256;                 // hex
    FileStatus status = FileStatus::InWork;
    std::optional<LockInfoDto> lock;
    bool deleted = false;

private:
    auto tied() const {
        return std::tie(fileId, folderId, name, revNo, sizeBytes, 
            sha256, status, lock, deleted);
    }

public:
    friend bool operator==(const SyncEntryDto& a, const SyncEntryDto& b) { 
        return a.tied() == b.tied(); 
    }
    friend bool operator!=(const SyncEntryDto& a, const SyncEntryDto& b) { 
        return !(a == b); 
    }
};

}  // namespace pdm
