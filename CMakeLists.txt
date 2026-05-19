cmake_minimum_required(VERSION 3.10.0)
project(Portfoljeprojekt VERSION 0.1.0 LANGUAGES C CXX)

add_executable(Portfoljeprojekt
    main.cpp
    sqlite3.c                      
    Menus.h    
    menus.cpp                    
    sqlite3.h
)

include(CTest)
enable_testing()

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)                     # <- CPack tager ingen ekstra argumenter