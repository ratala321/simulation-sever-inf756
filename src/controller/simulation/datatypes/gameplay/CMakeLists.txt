add_library(simulation_gameplay_datatype INTERFACE
	mouse.h
	position2d.h
	world_object.h
)

target_include_directories(simulation_gameplay_datatype INTERFACE .)