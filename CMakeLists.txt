cmake_minimum_required(VERSION 3.10)
project(dataStructures LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 17)

# Collect sources
file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS
    src/*.cpp
    src/*.c
)
list(REMOVE_ITEM LIB_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c")

# Build as a static library
add_library(dataStructures STATIC ${LIB_SOURCES})
target_include_directories(dataStructures PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

set(APP_SOURCES src/main.c)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    message(STATUS "Enabling AddressSanitizer")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address -g -O1")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")
endif()

# Build as an Executable
add_executable(dataStructuresApp ${APP_SOURCES})
target_link_libraries(dataStructuresApp PRIVATE dataStructures)
