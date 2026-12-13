add_library(game_data_bucket INTERFACE
	game_data_bucket.h
)

target_include_directories(game_data_bucket INTERFACE .)

add_subdirectory(specializations)
