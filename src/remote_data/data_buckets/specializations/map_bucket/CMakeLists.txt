add_library(map_bucket STATIC
	map_bucket.h
	map_bucket.cpp
)

target_include_directories(map_bucket PUBLIC .)

target_link_libraries(map_bucket PUBLIC simulation_map simulation_definitions game_data_bucket)

add_subdirectory(serialization)