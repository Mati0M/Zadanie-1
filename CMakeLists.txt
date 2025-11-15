cmake_minimum_required(VERSION 3.16)
project(DoublyLinkedListFactoryIterator LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include)

add_library(listlib
    src/DoublyLinkedList.cpp
    src/ConcreteListFactory.cpp)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE listlib)
