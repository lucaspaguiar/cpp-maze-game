cmake_minimum_required(VERSION 3.28)
project(MazeGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Put the executable in one predictable place (build/bin) on every generator.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
foreach(config Debug Release RelWithDebInfo MinSizeRel)
    string(TOUPPER ${config} config_upper)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${config_upper} ${CMAKE_BINARY_DIR}/bin)
endforeach()

# --- Dependencies -----------------------------------------------------------
include(FetchContent)

FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)

FetchContent_Declare(tinyxml2
    GIT_REPOSITORY https://github.com/leethomason/tinyxml2.git
    GIT_TAG 11.0.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
set(tinyxml2_BUILD_TESTING OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SFML tinyxml2)

# --- Game -------------------------------------------------------------------
add_executable(MazeGame
    src/MazeMain.cpp
    src/Game.cpp
    src/GameEntity.cpp
    src/TileSet.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/Wall.cpp
    src/Door.cpp
    src/Key.cpp
    src/Potion.cpp
    src/Trap.cpp
    src/Stair.cpp
    src/Background.cpp)

target_link_libraries(MazeGame PRIVATE SFML::Graphics tinyxml2::tinyxml2)

if(MSVC)
    target_compile_options(MazeGame PRIVATE /W4 /permissive-)
else()
    target_compile_options(MazeGame PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(WIN32)
    # Windowed app (no console) that still uses a regular main().
    set_target_properties(MazeGame PROPERTIES WIN32_EXECUTABLE TRUE)
    target_link_libraries(MazeGame PRIVATE SFML::Main)
endif()

# Copy the game data next to the executable after every build.
add_custom_command(TARGET MazeGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:MazeGame>/assets)
