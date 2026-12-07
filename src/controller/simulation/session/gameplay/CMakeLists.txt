add_library(simulation_gameplay STATIC
	initial_placement_algo.h
	initial_placement_algo.cpp
)

target_include_directories(simulation_gameplay PUBLIC .)

target_link_libraries(simulation_gameplay PUBLIC simulation_datatype)