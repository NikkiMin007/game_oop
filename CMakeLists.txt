cmake_minimum_required(VERSION 3.10)
project(RobotGame)

# Включаем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Автоматически собираем все исходники в папке
file(GLOB SOURCES "*.cpp")

# Говорим собрать из них исполняемый файл game.exe
add_executable(game ${SOURCES})