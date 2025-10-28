cmake_minimum_required(VERSION 3.10)
project(chip8-emulator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use bundled SDL2 if available
if(EXISTS "${CMAKE_SOURCE_DIR}/lib/include/SDL2/SDL.h")
    message(STATUS "Using bundled SDL2")
    include_directories(${CMAKE_SOURCE_DIR}/lib/include)
    link_directories(${CMAKE_SOURCE_DIR}/lib/lib)
    set(SDL2_LIBRARIES SDL2)
else()
    # Fallback to system SDL2
    find_package(PkgConfig)
    if(PKG_CONFIG_FOUND)
        pkg_check_modules(SDL2 REQUIRED sdl2)
        include_directories(${SDL2_INCLUDE_DIRS})
        link_directories(${SDL2_LIBRARY_DIRS})
    else()
        find_package(SDL2 REQUIRED)
        include_directories(${SDL2_INCLUDE_DIRS})
    endif()
endif()

# Add executable
add_executable(chip8-emulator main.cpp chip8.cpp)

# Link SDL2
target_link_libraries(chip8-emulator ${SDL2_LIBRARIES})

# MinGW specific libraries and defines
if(MINGW)
    target_link_libraries(chip8-emulator mingw32)
    target_compile_definitions(chip8-emulator PRIVATE SDL_MAIN_HANDLED)
endif()

