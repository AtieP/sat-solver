cmake_minimum_required(VERSION 3.10)
project(SAT DESCRIPTION "A toy SAT solver" LANGUAGES CXX)

set(CMAKE_CXX_FLAGS "-Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "-O2")
file(GLOB_RECURSE CXXFILES "src/*.cc")
file(GLOB_RECURSE HXXFILES "src/*.hh")

add_executable(sat ${CXXFILES} ${HXXFILES})