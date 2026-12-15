cmake_minimum_required(VERSION 3.16)
project(sis VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# libpqxx is found with pkg-config (package: libpqxx-dev)
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

# Everything except main.cpp goes into a library,
# so the tests (Week 3) can link the same code.
add_library(sis_core STATIC
    src/db.cpp
    src/logger.cpp
    src/student_repository.cpp
    src/validation.cpp
)
target_include_directories(sis_core PUBLIC include ${PQXX_INCLUDE_DIRS})
target_link_libraries(sis_core PUBLIC ${PQXX_LIBRARIES})
target_compile_options(sis_core PRIVATE -Wall -Wextra)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)
target_compile_options(sis PRIVATE -Wall -Wextra)
