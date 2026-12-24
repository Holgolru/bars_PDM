add_library(pdm_common STATIC
    src/project_info.cpp
    src/role.cpp
    src/file_status.cpp
    src/error_code.cpp
    src/json_dto.cpp)
add_library(pdm::common ALIAS pdm_common)

target_include_directories(pdm_common PUBLIC include)
target_compile_definitions(pdm_common PRIVATE PDM_VERSION_STRING="${PROJECT_VERSION}")
target_compile_definitions(pdm_common PRIVATE PDM_NAME_STRING="${PROJECT_NAME}")
target_link_libraries(pdm_common 
    PUBLIC nlohmann_json
    PRIVATE pdm_warnings)

if(PDM_BUILD_TESTS)
    add_subdirectory(tests)
endif()