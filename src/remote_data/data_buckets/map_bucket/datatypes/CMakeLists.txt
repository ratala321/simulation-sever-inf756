add_library(simulation_map INTERFACE
	simulation_map.h
	tile_type.h
	grid_configuration.h
)

target_include_directories(simulation_map INTERFACE .)