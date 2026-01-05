cmake_minimum_required(VERSION 3.22)

project(angles
		VERSION 1.0.0
		LANGUAGES CXX
)

add_library(angles INTERFACE)

target_include_directories(angles INTERFACE 
	$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
	$<INSTALL_INTERFACE:include>
)

target_compile_features(angles INTERFACE cxx_std_23)

install(DIRECTORY include/ DESTINATION include)

install(TARGETS angles
		EXPORT anglesTargets
		INCLUDES DESTINATION include
)

install(EXPORT anglesTargets
		FILE anglesTargets.cmake
		NAMESPACE mkp::
		DESTINATION lib/cmake/angles
)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
	"${CMAKE_CURRENT_BINARY_DIR}/anglesConfigVersion.cmake"
	VERSION ${PROJECT_VERSION}
	COMPATIBILITY AnyNewerVersion
)

install(FILES
	"${CMAKE_CURRENT_BINARY_DIR}/anglesConfigVersion.cmake"
	DESTINATION lib/cmake/angles
)

add_subdirectory(test)