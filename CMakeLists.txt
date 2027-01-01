cmake_minimum_required(VERSION 3.20)
project(dot-hack-remake LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build options
option(DOT_HACK_USE_TWILIGHT_ELYSIUM "Build dot-hack-remake through the Twilight Elysium engine" OFF)
option(DOT_HACK_WITH_SDL2TTF "Build with SDL2_ttf (fonts)" OFF)

# Find dependencies
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(SDL2 QUIET IMPORTED_TARGET sdl2)
endif()
if(NOT TARGET PkgConfig::SDL2 AND NOT TARGET sdl2)
    find_package(SDL2 QUIET)
endif()

if(DOT_HACK_WITH_SDL2TTF)
    if(PkgConfig_FOUND)
        pkg_check_modules(SDL2TTF QUIET IMPORTED_TARGET SDL2_ttf)
    endif()
    if(NOT TARGET PkgConfig::SDL2TTF AND NOT TARGET SDL2_ttf::SDL2_ttf)
        find_package(SDL2_ttf QUIET)
    endif()
    # Fallback: local install prefix (e.g. ~/.local) when pkg-config can't find it
    if(NOT TARGET PkgConfig::SDL2TTF AND NOT TARGET SDL2_ttf::SDL2_ttf)
        find_path(SDL2TTF_INCLUDE_DIR NAMES SDL2/SDL_ttf.h
            PATHS "$ENV{HOME}/.local/include" "/usr/local/include" NO_DEFAULT_PATH)
        find_library(SDL2TTF_LIBRARY NAMES SDL2_ttf SDL2_ttf-2.0
            PATHS "$ENV{HOME}/.local/lib" "/usr/local/lib" NO_DEFAULT_PATH)
        if(SDL2TTF_INCLUDE_DIR AND SDL2TTF_LIBRARY)
            add_library(SDL2_ttf::SDL2_ttf UNKNOWN IMPORTED)
            set_target_properties(SDL2_ttf::SDL2_ttf PROPERTIES
                IMPORTED_LOCATION "${SDL2TTF_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${SDL2TTF_INCLUDE_DIR}")
            set(PkgConfig::SDL2TTF SDL2_ttf::SDL2_ttf CACHE INTERNAL "SDL2_ttf fallback target")
        endif()
    endif()
endif()

# Subdirectories (each builds a static lib)
add_subdirectory(Source/Common)
add_subdirectory(Source/Rendering)
add_subdirectory(Source/Input)
add_subdirectory(Source/Audio)
add_subdirectory(Source/Physics)
add_subdirectory(Source/Networking)
add_subdirectory(Source/WorldState)
add_subdirectory(Source/Timeline)
add_subdirectory(Source/CharacterCreator)
add_subdirectory(Source/Customization)
add_subdirectory(Source/Quest)
add_subdirectory(Source/ModSDK)
add_subdirectory(Source/UI)
add_subdirectory(Source/VR)
add_subdirectory(Source/Aida)
add_subdirectory(Source/Terminal)
add_subdirectory(Source/MineOS)
add_subdirectory(Source/World3D)

# Optional: link against Twilight Elysium engine
if(DOT_HACK_USE_TWILIGHT_ELYSIUM)
    if(NOT DEFINED TWILIGHT_ELYSIUM_DIR)
        set(TWILIGHT_ELYSIUM_DIR "/home/sin/Projects/twilight-elysium" CACHE PATH "Path to twilight-elysium engine")
    endif()
    if(EXISTS "${TWILIGHT_ELYSIUM_DIR}/CMakeLists.txt")
        add_subdirectory("${TWILIGHT_ELYSIUM_DIR}" "${CMAKE_BINARY_DIR}/twilight-elysium")
        target_link_libraries(dot-hack-remake PUBLIC te-engine te-renderer)
        target_include_directories(dot-hack-remake PUBLIC ${TWILIGHT_ELYSIUM_DIR}/src)
        target_compile_definitions(dot-hack-remake PRIVATE DOT_HACK_USE_TWILIGHT_ELYSIUM=1)
    else()
        message(WARNING "Twilight Elysium engine not found at ${TWILIGHT_ELYSIUM_DIR}; building standalone")
    endif()
endif()

# Add the main executable
file(GLOB MAINSRC "Source/main.cpp")
add_executable(dot-hack-remake ${MAINSRC})

target_include_directories(dot-hack-remake PUBLIC
    Source/Common
    Source/Rendering
    Source/Input
    Source/Audio
    Source/Physics
    Source/Networking
    Source/WorldState
    Source/Timeline
    Source/CharacterCreator
    Source/Customization
    Source/Quest
    Source/ModSDK
    Source/UI
    Source/VR
    Source/Aida
    Source/Terminal
    Source/MineOS
    Source/World3D
)

target_link_libraries(dot-hack-remake PUBLIC
  Common
  Rendering
  Input
  Audio
  Physics
  WorldState
  Timeline
  CharacterCreator
  Customization
  Quest
  ModSDK
  UI
  VR
  Aida
  Terminal
  MineOS
  World3D
)

if(TARGET PkgConfig::SDL2)
    target_link_libraries(dot-hack-remake PUBLIC PkgConfig::SDL2)
elseif(TARGET SDL2::SDL2)
    target_link_libraries(dot-hack-remake PUBLIC SDL2::SDL2)
else()
    message(FATAL_ERROR "SDL2 is required")
endif()

if(DOT_HACK_WITH_SDL2TTF)
    if(TARGET PkgConfig::SDL2TTF)
        target_link_libraries(dot-hack-remake PUBLIC PkgConfig::SDL2TTF)
        target_compile_definitions(dot-hack-remake PRIVATE DOT_HACK_WITH_SDL2TTF=1)
    elseif(TARGET SDL2_ttf::SDL2_ttf)
        target_link_libraries(dot-hack-remake PUBLIC SDL2_ttf::SDL2_ttf)
        target_compile_definitions(dot-hack-remake PRIVATE DOT_HACK_WITH_SDL2TTF=1)
    endif()
endif()

# Removed hardcoded /usr/include/SDL2, /usr/include/freetype2, /home/sin/.local/lib paths
