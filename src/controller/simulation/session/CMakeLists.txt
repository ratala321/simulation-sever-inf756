add_library(simulation_session OBJECT
	simulation_session.h
	simulation_session.cpp
)

target_include_directories(simulation_session PUBLIC .)

target_link_libraries(simulation_session PUBLIC simulation_datatype)
target_link_libraries(simulation_session PRIVATE map_bucket)