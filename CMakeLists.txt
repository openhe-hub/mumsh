cmake_minimum_required(VERSION 3.16.3)
project(mumsh)

# set(CMAKE_C_EXTENSIONS ON)
# set(CMAKE_C_STANDARD gnu17)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# set(CMAKE_C_FLAGS "-Wall -Wextra -Werror -pedantic -Wno-unused-result -Wconversion")
file(GLOB SOURCE_FILES "src/*.c")

add_executable(mumsh ${SOURCE_FILES})
add_executable(mumsh_memory_check ${SOURCE_FILES})

target_include_directories(mumsh PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(mumsh_memory_check PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_options(mumsh_memory_check PUBLIC -fsanitize=address,undefined,integer -fno-omit-frame-pointer)
target_link_libraries(mumsh_memory_check -fsanitize=address,undefined,integer)