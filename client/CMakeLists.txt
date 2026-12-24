find_package(Qt6 REQUIRED COMPONENTS Core)

set(CMAKE_AUTOMOC ON)

add_executable(pdm_client src/main.cpp)
target_link_libraries(pdm_client PRIVATE Qt6::Core pdm::common pdm_warnings)