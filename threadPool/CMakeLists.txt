cmake_minimum_required(VERSION 3.0)
project(ThreadPoolCXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(threadpool_test
    main.cpp
    threadPool.cpp
)

target_include_directories(threadpool_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(threadpool_test PRIVATE Threads::Threads)
