cmake_minimum_required(VERSION 3.11)
project(GamepadTest C)

# --- 1. Raylib Configuration ---
# Force Raylib to build statically
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
# Disable examples and games to speed up compile time
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)

# Only if you want to FORCE Wayland (usually auto-detected on Fedora)
# set(USE_WAYLAND ON CACHE BOOL "" FORCE)

# --- 2. Add Raylib Source ---
# This looks for the "raylib" folder in your current directory
add_subdirectory(raylib)

# --- 3. Define Your Executable ---
add_executable(gamepad gamepad.c)

# --- 4. Link Libraries ---
# Link Raylib (it handles its own dependencies like Math, Pthread, GL, etc.)
target_link_libraries(gamepad PRIVATE raylib)

# --- 5. Static Standard Libraries ---
# This links libgcc/libstdc++ statically for better portability
# We do NOT use "-static" because that breaks OpenGL/Wayland driver loading
if(UNIX AND NOT APPLE)
    target_link_options(gamepad PRIVATE -static-libgcc -static-libstdc++)
endif()
