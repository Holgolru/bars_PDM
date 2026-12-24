#include "pdm/common/project_info.h"

namespace pdm {

const char* projectName() {
    return PDM_NAME_STRING;
}

const char* projectVersion() {
    return PDM_VERSION_STRING;
}

}  // namespace pdm