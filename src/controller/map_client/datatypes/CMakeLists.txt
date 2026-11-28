add_library(simulation_map INTERFACE
	simulation_grid.h
	simulation_map.h
	simulation_object_type.h
)

target_include_directories(simulation_map INTERFACE .)