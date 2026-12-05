add_library(rpc_serialization_json OBJECT
	rpc_serialize_json.h
	rpc_serialize_json.cpp
)

target_include_directories(rpc_serialization_json PUBLIC .)

target_link_libraries(rpc_serialization_json PUBLIC rpc_message)
target_link_libraries(rpc_serialization_json PUBLIC nlohmann_json::nlohmann_json)