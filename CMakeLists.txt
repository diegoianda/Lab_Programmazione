cmake_minimum_required(VERSION 3.30)
project(Lab_informatica)

set(CMAKE_CXX_STANDARD 20)

add_executable(Lab_informatica app/main.cpp
        src/Attivita.cpp
        src/Attivita.h
        src/ListaAtivita.cpp
        src/ListaAtivita.h
        src/NcursesUI.cpp
        src/NcursesUI.h
        test/main_gtest.cpp
        test/test_Attivita.cpp
        test/test_ListaAttivita.cpp)
