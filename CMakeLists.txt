cmake_minimum_required(VERSION 3.16)
project(NoteTrainer CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(FLTK CONFIG REQUIRED)   # -DFLTK_DIR=<cartella con FLTKConfig.cmake>


add_executable(NoteTrainer WIN32 main.cpp StaffWidget.cpp)
target_link_libraries(NoteTrainer PRIVATE fltk::fltk)
if(MSVC)
  target_compile_options(NoteTrainer PRIVATE /utf-8 /W4)
  target_link_options(NoteTrainer PRIVATE /ENTRY:mainCRTStartup)
endif()
