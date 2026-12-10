cmake_minimum_required(VERSION 3.16)
project(cebeci-pm LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_CLAR OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(USE_SSH OFF CACHE BOOL "" FORCE)

add_subdirectory(dependencies/libgit2)

include(ExternalProject)

ExternalProject_Add(
    luajit_project
    SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/LuaJIT"
    PREFIX "${CMAKE_CURRENT_BINARY_DIR}/luajit_build"
    CONFIGURE_COMMAND ""
    BUILD_COMMAND make -C "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/LuaJIT"
    INSTALL_COMMAND ""
    BUILD_BYPRODUCTS "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/LuaJIT/src/libluajit.a"
)

set(LUAJIT_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/LuaJIT/src")
set(LUAJIT_STATIC_LIB "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/LuaJIT/src/libluajit.a")

add_executable(cebeci-pm
    src/main.cpp
    src/argument_functions/help.cpp
    src/argument_functions/init.cpp
    src/repository_management/repository_managerent.cpp
    src/Language/Lua_Functions.cpp
    src/Language/script.cpp
    src/Language/TargetList.cpp
    src/Language/TargetListManager.cpp
)

target_include_directories(cebeci-pm PRIVATE
    ${LUAJIT_INCLUDE_DIR}
    dependencies/libgit2/include
    src/argument_functions
    src/repository_management
)

target_link_libraries(cebeci-pm PRIVATE
    git2
    ${LUAJIT_STATIC_LIB}
    ${CMAKE_DL_LIBS}
)

add_dependencies(cebeci-pm luajit_project)