# CMakeList.txt: проект CMake для scanner; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#

cmake_minimum_required(VERSION 3.8)
project("scanner")


if (MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(scanner_core SHARED
    md5/md5.cpp
    src/HashStorage.cpp
    src/FileScannerImpl.cpp
    src/DirectoryScannerImpl.cpp
    src/ILoggerImpl.cpp
    src/ThreadPool.cpp
)

target_compile_definitions(scanner_core PRIVATE SCANNER_CORE_EXPORTS)

target_include_directories(scanner_core PUBLIC
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/md5
)

add_executable(scanner
    src/scanner.cpp
)

target_link_libraries(scanner PRIVATE scanner_core)

target_include_directories(scanner PRIVATE ${CMAKE_SOURCE_DIR}/include)

if(WIN32)
    add_custom_command(TARGET scanner POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:scanner_core>
        $<TARGET_FILE_DIR:scanner>/
    )
endif()

option(BUILD_TESTS "Build unit tests" ON)

if (BUILD_TESTS)
    enable_testing()

    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )

    FetchContent_MakeAvailable(googletest)

    add_executable(unit_tests
        tests/Gtests.cpp
    )

    target_include_directories(unit_tests PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/md5
    )
    target_link_libraries(unit_tests PRIVATE scanner_core gtest_main)
    if(WIN32)
        add_custom_command(TARGET unit_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
            $<TARGET_FILE:scanner_core>
            $<TARGET_FILE_DIR:unit_tests>/
        )
    endif()


    target_compile_definitions(unit_tests PRIVATE TEST_DATA_DIR=\"${CMAKE_SOURCE_DIR}/tests/data\")


    add_test(NAME unit_tests COMMAND unit_tests)
endif()