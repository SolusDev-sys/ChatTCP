cmake_minimum_required(VERSION 4.0)
project(tcp_sockets C)

set(CMAKE_C_STANDARD 11)

find_package(Threads REQUIRED)

add_executable(server server.c)
add_executable(client client.c)