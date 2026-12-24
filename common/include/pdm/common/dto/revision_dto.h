#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <tuple>

namespace pdm {

struct RevisionDto {
    std::int64_t fileId = 0;
    std::int64_t revNo = 0;
    std::int64_t sizeBytes = 0;
    std::string sha256;                        // hex
    std::string comment;
    std::string createdBy;                     // логин автора
    std::int64_t createdAtMs = 0;
    std::optional<std::int64_t> sourceRevNo;   // для отката: с какой ревизии скопирована
    bool purged = false;                       // файл ревизии очищен с сервера

private:
    auto tied() const {
        return std::tie(fileId, revNo, sizeBytes, sha256, comment, createdBy, 
            createdAtMs, sourceRevNo, purged);
    }

public:
    friend bool operator==(const RevisionDto& a, const RevisionDto& b) { 
        return a.tied() == b.tied(); 
    }
    friend bool operator!=(const RevisionDto& a, const RevisionDto& b) { 
        return !(a == b); 
    }
};

}  // namespace pdm
