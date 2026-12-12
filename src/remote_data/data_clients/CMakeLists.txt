add_library(game_data_client STATIC
	game_data_client.h
	game_data_client.cpp
)

target_include_directories(game_data_client PUBLIC .)

add_subdirectory(specializations)

target_link_libraries(game_data_client PUBLIC httplib::httplib)
target_link_libraries(game_data_client PRIVATE spdlog::spdlog)
