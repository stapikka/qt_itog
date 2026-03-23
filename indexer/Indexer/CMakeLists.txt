cmake_minimum_required(VERSION 3.5)

project(Indexer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Sql)

add_executable(Indexer
    main.cpp
    db.cpp
    db.h
    config.h config.cpp
    fileprocessor.h fileprocessor.cpp
    textprocessor.h textprocessor.cpp
    db_utils.h db_utils.cpp
)

target_link_libraries(Indexer
    Qt6::Core
    Qt6::Sql
)

include(GNUInstallDirs)
install(TARGETS Indexer
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
