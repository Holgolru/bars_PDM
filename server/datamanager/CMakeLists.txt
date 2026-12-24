add_executable(pdm_datamanager src/main.cpp)
target_link_libraries(pdm_datamanager PRIVATE pdm::common pdm_warnings)