add_executable(flight-app main.cpp)

if(MSVC)
    target_compile_options(flight-app PRIVATE /W4 /permissive-)
else()
    target_compile_options(flight-app PRIVATE -Wall -Wextra -Wpedantic)
endif()