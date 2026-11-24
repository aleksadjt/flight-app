add_library(flight_core STATIC
	version.cpp
	dates.cpp)

target_include_directories(flight_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(flight_core PRIVATE flight_warnings)

add_executable(flight-app main.cpp)
target_link_libraries(flight-app PRIVATE flight_core flight_warnings)