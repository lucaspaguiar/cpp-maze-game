cmake_minimum_required(VERSION 3.28)

# Must be set before project(). Universal (arm64 + x86_64) builds are chosen in
# CI with -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64".
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS version")

project(MazeGame VERSION 1.0.0 LANGUAGES CXX)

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

# Link the MSVC runtime statically so players don't need the VC++ Redistributable.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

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
set(SFML_USE_STATIC_STD_LIBS ON CACHE BOOL "" FORCE)
# Build FreeType and HarfBuzz from source and link them in, so the Linux build
# doesn't need them installed (macOS and Windows already do this by default).
set(SFML_USE_SYSTEM_DEPS OFF CACHE BOOL "" FORCE)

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

if(WIN32)
    enable_language(RC)
    target_sources(MazeGame PRIVATE packaging/MazeGame.rc)
endif()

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

if(APPLE)
    # A double-clickable MazeGame.app with the game data in Contents/Resources.
    set_source_files_properties(packaging/MazeGame.icns PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    target_sources(MazeGame PRIVATE packaging/MazeGame.icns)
    set_target_properties(MazeGame PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "a-Maze'n Game"
        MACOSX_BUNDLE_GUI_IDENTIFIER "io.github.lucaspaguiar.mazegame"
        MACOSX_BUNDLE_ICON_FILE MazeGame.icns
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION})
    set(ASSETS_OUTPUT_DIR $<TARGET_BUNDLE_CONTENT_DIR:MazeGame>/Resources/assets)
else()
    set(ASSETS_OUTPUT_DIR $<TARGET_FILE_DIR:MazeGame>/assets)
endif()

# Copy the game data next to the executable (or into the app bundle) after every build.
add_custom_command(TARGET MazeGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets ${ASSETS_OUTPUT_DIR})

# --- Packaging (cpack) --------------------------------------------------------
if(APPLE)
    install(TARGETS MazeGame BUNDLE DESTINATION .)
    install(DIRECTORY assets/ DESTINATION MazeGame.app/Contents/Resources/assets)
else()
    install(TARGETS MazeGame RUNTIME DESTINATION .)
    install(DIRECTORY assets/ DESTINATION assets)
endif()
install(FILES README.md DESTINATION .)

if(WIN32)
    set(PACKAGE_PLATFORM windows-x64)
    set(CPACK_GENERATOR ZIP)
elseif(APPLE)
    set(PACKAGE_PLATFORM macos-universal)
    set(CPACK_GENERATOR DragNDrop)
    set(CPACK_DMG_VOLUME_NAME "a-Maze'n Game")
else()
    set(PACKAGE_PLATFORM linux-x64)
    set(CPACK_GENERATOR TGZ)
endif()

set(CPACK_PACKAGE_NAME MazeGame)
set(CPACK_PACKAGE_VENDOR "Lucas Aguiar")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "A small top-down dungeon crawler")
set(CPACK_PACKAGE_FILE_NAME "MazeGame-${PROJECT_VERSION}-${PACKAGE_PLATFORM}")
include(CPack)
