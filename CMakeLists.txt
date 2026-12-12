cmake_minimum_required(VERSION 3.16)
project(sis VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# libpqxx is found with pkg-config (package: libpqxx-dev)
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

add_executable(sis
    src/main.cpp
    src/db.cpp
)

target_include_directories(sis PRIVATE include ${PQXX_INCLUDE_DIRS})
target_link_libraries(sis PRIVATE ${PQXX_LIBRARIES})
target_compile_options(sis PRIVATE -Wall -Wextra)
