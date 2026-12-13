add_library(simulation_ruleset INTERFACE
	ruleset.h
	object_rules.h
)

target_include_directories(simulation_ruleset INTERFACE .)

add_subdirectory(serialization)

target_link_libraries(simulation_ruleset INTERFACE simulation_definitions simulation_gameplay_datatype)
