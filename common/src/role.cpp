
#include "pdm/common/role.h"

namespace pdm {

std::string toString(Role role) {
    switch (role) {
        case Role::Admin:  return "admin";
        case Role::Editor: return "editor";
        case Role::Viewer: return "viewer";
    }
    return "unknown";
}

std::optional<Role> roleFromString(const std::string& text) {
    if (text == "admin")  return Role::Admin;
    if (text == "editor") return Role::Editor;
    if (text == "viewer") return Role::Viewer;
    return std::nullopt;
}

}  // namespace pdm