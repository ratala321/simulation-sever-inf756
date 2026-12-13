add_library(ruleset_client STATIC
	ruleset_client.h
	ruleset_client.cpp
)

target_include_directories(ruleset_client PUBLIC .)

target_link_libraries(ruleset_client PUBLIC ruleset_bucket game_data_client)
target_link_libraries(ruleset_client PRIVATE simulation_ruleset_serialization nlohmann_json::nlohmann_json spdlog::spdlog)
