function(copy_openssl_dlls target_name)
	if(NOT WIN32)
		return()
	endif()

	if(NOT TARGET "${target_name}")
		message(WARNING "copy_openssl_dlls: '${target_name}' is not a valid target.")
		return()
	endif()

	if(NOT DEFINED OPENSSL_ROOT_DIR OR OPENSSL_ROOT_DIR STREQUAL "")
		message(WARNING "copy_openssl_dlls: OPENSSL_ROOT_DIR is not set.")
		return()
	endif()

	set(_dll_dir "${OPENSSL_ROOT_DIR}")
	if(NOT EXISTS "${_dll_dir}/libcrypto-3-x64.dll" AND EXISTS "${OPENSSL_ROOT_DIR}/bin/libcrypto-3-x64.dll")
		set(_dll_dir "${OPENSSL_ROOT_DIR}/bin")
	endif()

	add_custom_command(TARGET "${target_name}" POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			"${_dll_dir}/libcrypto-3-x64.dll"
			"${_dll_dir}/libssl-3-x64.dll"
			"$<TARGET_FILE_DIR:${target_name}>"
		COMMENT "Copying OpenSSL DLLs for ${target_name}"
	)
endfunction()