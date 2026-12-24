#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <tuple>

namespace pdm {

struct FolderDto {
    std::int64_t id = 0;
    std::optional<std::int64_t> parentId;      
    std::string name;
    std::optional<std::int64_t> deletedAtMs;   // флаг мягкого удаления

private:
    auto tied() const { return std::tie(id, parentId, name, deletedAtMs); }

public:
    friend bool operator==(const FolderDto& a, const FolderDto& b) { 
        return a.tied() == b.tied(); 
    }
    friend bool operator!=(const FolderDto& a, const FolderDto& b) { 
        return !(a == b); 
    }
};

}  // namespace pdm
