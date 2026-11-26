cmake_minimum_required(VERSION 3.20)
project(flight-app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(flight_warnings INTERFACE)

if(MSVC)
	target_compile_options(flight_warnings INTERFACE /W4 /permissive-)
else()
	target_compile_options(flight_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

enable_testing()

include(FetchContent)
FETCHCONTENT_DECLARE(json
	URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FETCHCONTENT_MAKEAVAILABLE(json)

add_subdirectory(src)
add_subdirectory(tests)