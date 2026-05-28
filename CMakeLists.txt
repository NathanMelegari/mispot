cmake_minimum_required(VERSION 3.16)

project(mispot VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(mispot
	src/main.cpp
	src/client/client.cpp
	src/server/server.cpp
)

install(TARGETS mispot DESTINATION /usr/local/bin)
