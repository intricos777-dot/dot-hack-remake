find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2TTF QUIET IMPORTED_TARGET SDL2_ttf)

# Fallback: local install prefix when pkg-config can't find SDL2_ttf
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
    else()
        message(FATAL_ERROR "SDL2_ttf not found. Install it or set DOT_HACK_WITH_SDL2TTF=OFF")
    endif()
endif()

add_library(MineOS
  Renderer.cpp
  Widgets.cpp
  Apps.cpp
  World.cpp
  MineOS.cpp
  WebBrowserApp.cpp
  AvatarDef.cpp
  SaveSystem.cpp
  DiscBoot.cpp
  npc_db.cpp
  world_data.cpp
  combat_system.cpp
  character.cpp
)
target_include_directories(MineOS PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/Source/World3D
  ${CMAKE_SOURCE_DIR}/Source/Terminal
)
target_link_libraries(MineOS PUBLIC
  Aida
  World3D
  Terminal
  PkgConfig::SDL2
)
if(DOT_HACK_WITH_SDL2TTF)
    if(TARGET SDL2_ttf::SDL2_ttf)
        target_link_libraries(MineOS PUBLIC SDL2_ttf::SDL2_ttf)
    elseif(TARGET PkgConfig::SDL2TTF)
        target_link_libraries(MineOS PUBLIC PkgConfig::SDL2TTF)
    endif()
endif()
target_compile_definitions(MineOS PUBLIC
  MINE_OS_SCRIPTS_DIR="${CMAKE_SOURCE_DIR}/scripts"
  MINE_OS_CONTENT_DIR="${CMAKE_SOURCE_DIR}/Content"
)
