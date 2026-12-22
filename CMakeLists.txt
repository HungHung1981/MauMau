cmake_minimum_required(VERSION 3.15)
project(cmake-example LANGUAGES CXX)
 
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
   set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

set(SRC "./src/")

set(core-files
   # implementační soubory jsou důležité
    ${SRC}Card.cpp
    ${SRC}Deck.cpp
    ${SRC}Game.cpp
    ${SRC}SkipBoGame.cpp
    ${SRC}UnoGame.cpp
    ${SRC}PlayerSetup.h
    ${SRC}SkipBoGame.h
    ${SRC}UnoGame.h
    # hlavičkové soubory jsou pro IDE
    ${SRC}AbstractPlayer.h
    ${SRC}AIPlayer.h
    ${SRC}Card.h
    ${SRC}CardColor.h
    ${SRC}Deck.h
    ${SRC}Game.h
    ${SRC}HumanPlayer.h
    ./except/CardNotFound.h
    ./except/Quit.h
)
 
add_executable(Mau-Mau
    ${SRC}main.cpp
    ${core-files}
)

set(MAUMAU_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
set_target_properties(Mau-Mau PROPERTIES
   RUNTIME_OUTPUT_DIRECTORY "${MAUMAU_OUTPUT_DIRECTORY}"
)
foreach(config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
   set_target_properties(Mau-Mau PROPERTIES
      "RUNTIME_OUTPUT_DIRECTORY_${config}" "${MAUMAU_OUTPUT_DIRECTORY}"
   )
endforeach()

add_executable(Mau-MauTests
   ./test/Mau-MauTests.cpp
   ./test/catch.cpp
   ./test/catch.hpp
   ${core-files}
)

set(binaries
   Mau-Mau
   Mau-MauTests
)
 
foreach(target ${binaries})
   # Zapneme rozumnou sadu varování
   if ( CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang|GNU" )
      target_compile_options( Mau-Mau PRIVATE -Wall -g -Wextra -pedantic -Wunreachable-code -Wpedantic)
   endif()
   if ( CMAKE_CXX_COMPILER_ID MATCHES "MSVC" )
      target_compile_options( Mau-Mau PRIVATE /W4 )
   endif()
endforeach()

enable_testing()
add_test(NAME tests COMMAND Mau-MauTests)
