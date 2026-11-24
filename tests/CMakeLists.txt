include(FetchContent)
FetchContent_Declare(
	doctest
	URL https://github.com/doctest/doctest/archive/refs/tags/v2.4.12.zip
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(doctest)

add_executable(flight_tests
	test_version.cpp
	test_dates.cpp)
target_link_libraries(flight_tests PRIVATE
	flight_core
	flight_warnings
	doctest::doctest_with_main
)

add_test(NAME flight_tests COMMAND flight_tests)