add_library(flight_core STATIC
	version.cpp
	"dates.cpp" "airports.cpp" "load_airports.cpp" "prices.cpp" "json_reader.cpp" "load_flights.cpp")

target_include_directories(flight_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(flight_core PRIVATE flight_warnings)

add_executable(flight-app main.cpp)
target_link_libraries(flight-app PRIVATE flight_core flight_warnings)

target_link_libraries(flight_core PRIVATE nlohmann_json::nlohmann_json)

target_compile_definitions(flight-app PRIVATE FLIGHT_DATA_DIR="${PROJECT_SOURCE_DIR}/data")