add_library(simulation_gameplay STATIC
	initial_placement_algo.h
	initial_placement_algo.cpp
	mouse_interact_system.h
	mouse_move_system.h
)

target_include_directories(simulation_gameplay PUBLIC .)

target_link_libraries(simulation_gameplay PUBLIC simulation_datatype simulation_ai_client)