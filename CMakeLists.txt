cmake_minimum_required(VERSION 3.30)
project(turing_machine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
  Core
  Gui
  Widgets
  REQUIRED)

add_executable(turing_machine main.cpp backend.h MT.cpp MT.h tape.txt)
target_link_libraries(turing_machine
  Qt::Core
  Qt::Gui
  Qt::Widgets
)

