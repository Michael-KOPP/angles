include(CTest)
enable_testing()

add_executable(test test_angle.cpp)


find_package(GTest CONFIG REQUIRED)

target_link_libraries(test PRIVATE 
	angles
    GTest::gtest
    GTest::gtest_main
)

target_compile_features(test PRIVATE cxx_std_23)

add_test(
	NAME AngleTest
	COMMAND test
)