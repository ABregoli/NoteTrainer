cmake_minimum_required(VERSION 3.16)
project(NoteTrainer LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(FLTK CONFIG REQUIRED)   # -DFLTK_DIR=<cartella con FLTKConfig.cmake>

set(SQLITE_DIR "" CACHE PATH "Cartella locale di SQLite")
if(NOT SQLITE_DIR)
  message(FATAL_ERROR "Specifica la cartella con -DSQLITE_DIR=...")
endif()
file(TO_CMAKE_PATH "${SQLITE_DIR}" SQLITE_PATH)

if(EXISTS "${SQLITE_PATH}/sqlite3.c")
  # Amalgamation gia' pronta
  set(SQLITE_SRC "${SQLITE_PATH}")
elseif(EXISTS "${SQLITE_PATH}/Makefile.msc")
  # Sorgente GitHub: genera sqlite3.c nella cartella di build
  set(SQLITE_SRC "${CMAKE_BINARY_DIR}/sqlite_gen")
  file(MAKE_DIRECTORY "${SQLITE_SRC}")
  get_filename_component(MSVC_BIN "${CMAKE_C_COMPILER}" DIRECTORY)
  find_program(NMAKE nmake HINTS "${MSVC_BIN}" REQUIRED)
  file(TO_NATIVE_PATH "${SQLITE_PATH}" SQLITE_NATIVE)
  add_custom_command(
    OUTPUT "${SQLITE_SRC}/sqlite3.c" "${SQLITE_SRC}/sqlite3.h"
    COMMAND "${NMAKE}" /f "${SQLITE_NATIVE}\\Makefile.msc" sqlite3.c "TOP=${SQLITE_NATIVE}"
    WORKING_DIRECTORY "${SQLITE_SRC}"
    COMMENT "Genero l'amalgamation di SQLite"
    VERBATIM
  )
else()
  message(FATAL_ERROR "SQLite non trovato in: ${SQLITE_PATH}")
endif()

add_library(sqlite3 STATIC "${SQLITE_SRC}/sqlite3.c")
target_include_directories(sqlite3 PUBLIC "${SQLITE_SRC}")
add_library(SQLite3::SQLite3 ALIAS sqlite3)

add_executable(NoteTrainer WIN32 main.cpp StaffWidget.cpp)
target_link_libraries(NoteTrainer PRIVATE fltk::fltk SQLite3::SQLite3)

if(MSVC)
  target_compile_options(NoteTrainer PRIVATE /utf-8 /W4)
  target_link_options(NoteTrainer PRIVATE /ENTRY:mainCRTStartup)
endif()
