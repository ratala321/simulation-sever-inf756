add_library(lang INTERFACE
	event_signal.h
	visitor.h
	is_instance_of.h
)

target_include_directories(lang INTERFACE .)