cmake_minimum_required(VERSION 4.3)
project(JPHRaylib)

set(CMAKE_CXX_STANDARD 20)

set(JPH_USE_VK OFF CACHE BOOL "" FORCE)
set(TARGET_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(TARGET_HELLO_WORLD OFF CACHE BOOL "" FORCE)
set(TARGET_PERFORMANCE_TEST OFF CACHE BOOL "" FORCE)
set(TARGET_SAMPLES OFF CACHE BOOL "" FORCE)
set(TARGET_VIEWER OFF CACHE BOOL "" FORCE)

add_executable(${PROJECT_NAME} main.cpp)

add_subdirectory(dependencies/JoltPhysics/Build)

target_include_directories(${PROJECT_NAME} PRIVATE dependencies/raylib/include dependencies/JoltPhysics)
target_link_libraries(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/raylib/lib/libraylib.a)
target_link_libraries(${PROJECT_NAME} PRIVATE m pthread dl rt X11)
