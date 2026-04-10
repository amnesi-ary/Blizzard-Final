cmake_minimum_required(VERSION 3.10)
project(GameProject VERSION 1.0)

# 指定 C++ 标准（根据代码实际情况可调整）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加可执行文件，列出所有源文件
add_executable(game main.cpp city.cpp game.cpp home.cpp warrior.cpp weapon.cpp
)

# 显式包含头文件目录（当前目录）
target_include_directories(game PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})