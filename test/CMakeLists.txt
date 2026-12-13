include(FetchContent)
include(GoogleTest)

FetchContent_Declare(
    external-googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
    FIND_PACKAGE_ARGS NAMES googletest
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(external-googletest)

add_executable(unit_tests
    example.cpp
    integration_test.cpp
    serialization.cpp
    game_data_client_test.cpp
    simulation_map_serialization_test.cpp
    json_binary_serialization_test.cpp
    simulation_datatype_serialization_json_test.cpp
    ruleset_serialization_json_test.cpp
)

target_link_libraries(unit_tests PRIVATE
    simulation_server
    controller
    rpc
    lang
    serialization
    map_client
    ruleset_client
    simulation_ai_client
    simulation_map_serialization
    simulation_ruleset_serialization
    rpc_serialization_json
    simulation_datatype_serialization_json
    gtest_main
    spdlog::spdlog
    nlohmann_json::nlohmann_json
    OpenSSL::SSL
)

gtest_discover_tests(unit_tests)