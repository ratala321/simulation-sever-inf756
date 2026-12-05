add_library(map_bucket STATIC
	map_bucket.h
	map_bucket.cpp
)

target_include_directories(map_bucket PUBLIC .)

add_subdirectory(datatypes)
target_link_libraries(map_bucket PUBLIC simulation_map)

add_subdirectory(serialization)