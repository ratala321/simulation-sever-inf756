add_library(game_data_bucket STATIC
	game_data_bucket.h
	game_data_bucket.cpp
)

target_include_directories(game_data_bucket PUBLIC .)

add_subdirectory(specializations)
