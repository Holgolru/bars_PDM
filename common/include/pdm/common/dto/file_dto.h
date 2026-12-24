#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <tuple>

#include "pdm/common/dto/lock_info_dto.h"
#include "pdm/common/file_status.h"

namespace pdm {

// Карточка файла (метаданные и сведения о текущей ревизии).
struct FileDto {
    std::int64_t id = 0;
    std::int64_t folderId = 0;
    std::string name;                         // д.б. уникально
    std::string designation;                  // обозначение
    std::string title;                        // наименование
    FileStatus status = FileStatus::InWork;
    std::int64_t currentRevisionNo = 0;
    std::int64_t sizeBytes = 0;               // размер текущей ревизии
    std::string sha256;                       // SHA-256 текущей ревизии (hex)
    std::optional<LockInfoDto> lock;          // задано, если файл взят в работу
    std::optional<std::int64_t> deletedAtMs;  // задано, если файл мягко удалён
    std::int64_t createdAtMs = 0;
    std::int64_t modifiedAtMs = 0;            // время текущей ревизии

private:
    auto tied() const {
        return std::tie(id, folderId, name, designation, title, status, currentRevisionNo,
                        sizeBytes, sha256, lock, deletedAtMs, createdAtMs, modifiedAtMs);
    }

public:
    friend bool operator==(const FileDto& a, const FileDto& b) { 
        return a.tied() == b.tied(); 
    }
    friend bool operator!=(const FileDto& a, const FileDto& b) { 
        return !(a == b); 
    }
};

}  // namespace pdm
