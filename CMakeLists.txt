cmake_minimum_required(VERSION 3.10...3.50)

# You can run this project on any OS*

# *not tested

project(Game)

include(FetchContent)

# Requires Internet Ipv 4, make sure Primary DNS is set to 8.8.8.8 or 1.1.1.1

FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.zip
)

FetchContent_Declare(
    raylib_nuklear
    URL https://github.com/RobLoach/raylib-nuklear/archive/refs/tags/v6.0.1.zip
)

FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/archive/refs/tags/v3.12.0.zip
)

set(BUILD_EXAMPLES OFF CACHE INTERNAL "")

FetchContent_MakeAvailable(raylib raylib_nuklear json)

set(
DLL_FILES

    src/temp/local.cpp
)

set(
SOURCE_FILES

# Project Main

    src/main.cpp
    src/app.cpp
    src/game.cpp
    src/entities/sprite.cpp
    src/entities/player.cpp
    src/entities/tile.cpp
    src/managers/world.cpp
    src/managers/tile_manager.cpp
    src/managers/particle_manager.cpp
    src/graphics/renderer.cpp
    src/graphics/graphic_elements.cpp
    src/graphics/particle.cpp
    src/editors/nk_handler.cpp
    src/editors/tile_editor.cpp
    src/editors/graphics_editor.cpp
    src/utility/utils.cpp
    src/utility/utils2.cpp
    src/utility/assets.cpp
    src/utility/data.cpp
    src/utility/benchmark.cpp
    src/utility/util_structs.cpp
    src/global/data_maps.cpp
    src/global/vars.cpp
    src/ui/ui.cpp
    src/ui/dialog/dialog.cpp
    src/other/parellex_background.cpp

# External (Not Used)

    # libs/reloader/hot_reload.hpp
)

# set(CMAKE_CXX20_STANDARD_COMPILE_OPTION "-std:c++latest")
# set(CMAKE_CXX20_EXTENSION_COMPILE_OPTION "-std:c++latest")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

add_executable(Game ${SOURCE_FILES})
target_link_libraries(Game PRIVATE raylib raylib_nuklear nlohmann_json::nlohmann_json)


target_compile_definitions(

    Game PUBLIC 
    $<$<CONFIG:Debug>:DEBUG_ENABLED>
    $<$<CONFIG:RelWithDebInfo>:DEBUG_ENABLED>
)
if(${PLATFORM} STREQUAL "Web")

    set(CMAKE_EXECUTABLE_SUFFIX ".html")

    # Don't clean this code or it will haunt you in your nightmares.

    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} 
        -s USE_GLFW=3 -s ASSERTIONS=1 -s WASM=1 
        -s ASYNCIFY 
        -s GL_ENABLE_GET_PROC_ADDRESS=1 
        -s MAX_WEBGL_VERSION=2   
        --preload-file ../assets  
        --preload-file ../data 
        --preload-file ../shaders 
        "
    )

    File(
        COPY "server/localhost.py" 
        DESTINATION ${CMAKE_CURRENT_BINARY_DIR}
    )
elseif(WIN32)

    # Thirdparty library for debugging

    file(COPY "libs/renderdoc/renderdoc.dll" DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
    target_sources(Game PRIVATE windows/app.rc) 
elseif(APPLE)

    target_link_options(Game PRIVATE $<$<CONFIG:Release>:-MACOSX_BUNDLE>)
endif()



message("Operation Complete! Configured Correctly!")

if(APPLE)

    target_link_libraries(${PROJECT_NAME} "-framework IOKit")
    target_link_libraries(${PROJECT_NAME} "-framework Cocoa")
    target_link_libraries(${PROJECT_NAME} "-framework OpenGL")
endif()