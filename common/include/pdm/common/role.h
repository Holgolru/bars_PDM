
#pragma once

#include <optional>
#include <string>

namespace pdm {

enum class Role {
    Admin,
    Editor,
    Viewer,
};

std::string toString(Role role);

std::optional<Role> roleFromString(const std::string& text);

}  // namespace pdm