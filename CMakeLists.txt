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

# ---------- Tests ----------
# Unit tests need GoogleTest (package: libgtest-dev).
# Integration tests also need a running PostgreSQL: set TEST_DB_NAME
# (and DB_HOST, DB_PORT, DB_USER, DB_PASSWORD), otherwise they are skipped.
# Run:  cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
option(SIS_BUILD_TESTS "Build the unit and integration tests" ON)

if(SIS_BUILD_TESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests")
    find_package(GTest QUIET)
    if(GTest_FOUND)
        enable_testing()
        include(GoogleTest)

        add_executable(unit_tests
            tests/test_validation.cpp
            tests/test_db_config.cpp
        )
        target_link_libraries(unit_tests PRIVATE sis_core GTest::gtest GTest::gtest_main)
        gtest_discover_tests(unit_tests)

        add_executable(integration_tests tests/test_repository.cpp)
        target_link_libraries(integration_tests PRIVATE sis_core GTest::gtest GTest::gtest_main)
        gtest_discover_tests(integration_tests)

        # CLI smoke tests (no database needed)
        add_test(NAME cli_version COMMAND sis version)
        set_tests_properties(cli_version PROPERTIES PASS_REGULAR_EXPRESSION "sis version")
        add_test(NAME cli_unknown_command COMMAND sis no-such-command)
        set_tests_properties(cli_unknown_command PROPERTIES WILL_FAIL TRUE)
    else()
        message(WARNING "GoogleTest not found (apt install libgtest-dev): tests are not built")
    endif()
endif()
