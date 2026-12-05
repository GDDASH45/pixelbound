cmake_minimum_required(VERSION 3.20)

project(Pixelbound
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SFML 2.6 REQUIRED COMPONENTS
    graphics
    window
    system
    audio
)

add_executable(Pixelbound
    src/main.cpp
    src/World.cpp
    src/SaveFile.cpp
    src/Entity.cpp
    src/EntityManager.cpp
)

target_include_directories(Pixelbound PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(Pixelbound PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)
