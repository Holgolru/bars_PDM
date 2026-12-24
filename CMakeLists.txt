cmake_minimum_required(VERSION 3.21)

project(pdm
    VERSION 0.1.0
    DESCRIPTION "Файловое хранилище инженерных данных"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(PDM_BUILD_SERVER "Сборка сервера" ON)
option(PDM_BUILD_CLIENT "Сборка клиента" ON)
option(PDM_BUILD_TESTS "Сборка GoogleTest" ON)

# Общие предупреждения компилятора
add_library(pdm_warnings INTERFACE)
target_compile_options(pdm_warnings INTERFACE -Wall -Wextra -Wpedantic)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(PdmNlohmannJson)

if(PDM_BUILD_TESTS)
    enable_testing()
    include(PdmGoogleTest)
endif()

add_subdirectory(common)

if(PDM_BUILD_SERVER)
    add_subdirectory(server/datamanager)
    add_subdirectory(server/gateway)
endif()

if(PDM_BUILD_CLIENT)
    add_subdirectory(client)
endif()