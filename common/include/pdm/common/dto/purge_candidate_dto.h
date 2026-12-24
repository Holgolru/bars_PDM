#pragma once

#include <cstdint>
#include <string>
#include <tuple>

namespace pdm {

// Ревизия на удаление
struct PurgeCandidateDto {
    std::int64_t fileId = 0;
    std::string fileName;
    std::int64_t revNo = 0;
    std::int64_t sizeBytes = 0;
    std::int64_t createdAtMs = 0;

private:
    auto tied() const { 
        return std::tie(fileId, fileName, revNo, 
            sizeBytes, createdAtMs); 
        }

public:
    friend bool operator==(const PurgeCandidateDto& a, 
    const PurgeCandidateDto& b) {
        return a.tied() == b.tied();
    }
    friend bool operator!=(const PurgeCandidateDto& a, 
    const PurgeCandidateDto& b) { 
        return !(a == b); 
    };
};

}  // namespace pdm
