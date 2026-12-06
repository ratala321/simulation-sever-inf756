add_library(sim_response_sink INTERFACE
	sim_response_sink.h
)

target_include_directories(sim_response_sink INTERFACE .)

target_link_libraries(sim_response_sink INTERFACE rpc_message)