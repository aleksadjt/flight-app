include(FetchContent)
FetchContent_Declare(
	doctest
	URL https://github.com/doctest/doctest/archive/refs/tags/v2.4.12.zip
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(doctest)

add_executable(flight_tests
	test_version.cpp
	"test_dates.cpp" "test_airports.cpp"  "test_prices.cpp" "test_flight.cpp")
target_link_libraries(flight_tests PRIVATE
	flight_core
	flight_warnings
	doctest::doctest_with_main
)

add_test(NAME flight_tests COMMAND flight_tests)

target_link_libraries(flight_tests PRIVATE nlohmann_json::nlohmann_json)

target_compile_definitions(flight_tests PRIVATE TEST_DATA_DIR="${CMAKE_SOURCE_DIR}/tests/data")