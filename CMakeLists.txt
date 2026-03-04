cmake_minimum_required(VERSION 3.11)
project(SystemCExample VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(FETCHCONTENT_QUIET FALSE)
set(FETCHCONTENT_UPDATES_DISCONNECTED FALSE)

include(FetchContent)

message(STATUS "Fetching SystemC from GitHub...")

FetchContent_Declare(
    systemc
    GIT_REPOSITORY https://github.com/accellera-official/systemc.git
    GIT_TAG 3.0.2
    GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(systemc)

add_executable(systemc_example main.cpp)

if(TARGET SYSTEMC::systemc)
    target_link_libraries(systemc_example SYSTEMC::systemc)
else()
    target_link_libraries(systemc_example systemc)
endif()

install(TARGETS systemc_example)
