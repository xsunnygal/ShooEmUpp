
cmake_minimum_required(VERSION 3.20)

project(shooemupp LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(
				raylib
				GIT_REPOSITORY https://github.com/raysan5/raylib.git
				GIT_TAG 6.2
)

FetchContent_MakeAvailable(raylib)

add_executable(shooemupp src/main.cpp src/Bullet.cpp src/Enemy.cpp
src/Collision.cpp src/Player.cpp src/SpriteRenderer.cpp
src/Background.cpp src/Effect.cpp)

target_compile_features(shooemupp PRIVATE cxx_std_20)

target_link_libraries(shooemupp PRIVATE raylib)
