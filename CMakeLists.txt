cmake_minimum_required(VERSION 3.20)
project(testElvis CXX)

set(CMAKE_CXX_STANDARD 20)

set( srcs
    main.cc
    TcpConnection.cc
    TcpListener.cc
    FdWrapper.cc
)
add_executable(testElvis ${srcs})
