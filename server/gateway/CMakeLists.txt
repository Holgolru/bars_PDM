add_executable(pdm_gateway src/main.cpp)
target_link_libraries(pdm_gateway PRIVATE pdm::common pdm_warnings)