cmake_minimum_required(VERSION 3.20)
project(http_server_cpp)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(http_server_cpp main.cpp
        Socket.cpp
        Server.cpp
        HttpRequest.cpp
        HttpRequest.h
        HttpResponse.h
        HttpResponse.cpp
        RequestHandler.h)