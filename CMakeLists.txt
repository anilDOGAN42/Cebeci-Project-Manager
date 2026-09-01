cmake_minimum_required(VERSION 3.10)

project(cebeci-pm)

include_directories(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/argument_functions"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/repository_management"
)

file(GLOB_RECURSE source CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBGIT2 REQUIRED libgit2)

add_executable(cebeci-pm ${source})

target_include_directories(cebeci-pm PRIVATE ${LIBGIT2_INCLUDE_DIRS})
target_link_libraries(cebeci-pm PRIVATE ${LIBGIT2_LIBRARIES})