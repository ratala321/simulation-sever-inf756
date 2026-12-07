add_library(simulation_ai_client STATIC
	sim_ai_client.h
	sim_ai_client.cpp
	sim_ai_request.h
	sim_ai_waiter.h
	sim_ai_response.h
)

target_include_directories(simulation_ai_client PUBLIC .)

target_link_libraries(simulation_ai_client PUBLIC network_definitions simulation_datatype simulation_datatype_serialization_json nlohmann_json::nlohmann_json)
target_link_libraries(simulation_ai_client PRIVATE
	simulation_datatype_serialization_json
	spdlog::spdlog
)