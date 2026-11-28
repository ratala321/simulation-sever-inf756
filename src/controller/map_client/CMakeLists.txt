add_library(map_client STATIC
	map_client.h
	map_client.cpp
)

target_include_directories(map_client PUBLIC .)

add_subdirectory(datatypes)
target_link_libraries(map_client PUBLIC simulation_map)

add_subdirectory(map_parser)
target_link_libraries(map_client PRIVATE simulation_map_parser)

target_link_libraries(map_client PRIVATE httplib::httplib nlohmann_json::nlohmann_json spdlog::spdlog)