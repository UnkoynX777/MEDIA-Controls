cmake_minimum_required(VERSION 3.10)
project(MediaControls)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add source files
file(GLOB SOURCES "MEDIA-Controls/src/*.cpp" "MEDIA-Controls/src/*.h")

# Add executable
# WIN32 means it's a GUI application (no console window by default)
add_executable(MediaControls WIN32 ${SOURCES})

# Link libraries explicitly to avoid linker errors
target_link_libraries(MediaControls PRIVATE user32 shell32 kernel32)
