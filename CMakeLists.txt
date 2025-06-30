cmake_minimum_required(VERSION 3.16)
project(Lab_programmazione)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Trova GoogleTest
find_package(GTest REQUIRED)

# Trova ncurses per la UI
find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})

# Includi cartelle header
include_directories(src)
include_directories(app)

# Eseguibile principale todo
add_executable(todo
        app/app_main.cpp
        src/Attivita.cpp
        src/ListaAttivita.cpp
        src/NcursesUI.cpp
)

target_link_libraries(todo PRIVATE ${CURSES_LIBRARIES})

# Eseguibile dei test
add_executable(maintest
        test/main_gtest.cpp
        test/test_Attivita.cpp
        test/test_ListaAttivita.cpp
        src/Attivita.cpp
        src/ListaAttivita.cpp
        src/NcursesUI.cpp
)

target_include_directories(maintest PRIVATE src app test)

target_link_libraries(maintest PRIVATE GTest::gtest GTest::gtest_main ${CURSES_LIBRARIES})

# Abilita i test con CTest
enable_testing()
add_test(NAME AllTests COMMAND maintest)
