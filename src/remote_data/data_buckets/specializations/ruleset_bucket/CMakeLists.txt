add_library(ruleset_bucket STATIC
	ruleset_bucket.h
	ruleset_bucket.cpp
)

target_include_directories(ruleset_bucket PUBLIC .)

target_link_libraries(ruleset_bucket PUBLIC simulation_ruleset simulation_definitions game_data_bucket)
