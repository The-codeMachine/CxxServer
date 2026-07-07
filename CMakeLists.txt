cmake_minimum_required(VERSION 3.25)

project(CxxServer
    VERSION 0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_TOOLCHAIN_FILE "D:/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "vcpkg toolchain")
set(VCPKG_TARGET_TRIPLET "x64-windows-static" CACHE STRING "vcpkg triplet")

add_library(CxxServer STATIC)

target_sources(CxxServer
    PRIVATE
        src/context.cpp
        src/database.cpp
        src/logger.cpp
        src/route.cpp
        src/router.cpp
        src/session.cpp
        src/webserver.cpp
        src/middleware/authentication.cpp
        src/middleware/requestlogging.cpp
)

target_include_directories(CxxServer
    PUBLIC
        include
)

find_package(spdlog CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(libpqxx CONFIG REQUIRED)

target_link_libraries(CxxServer
    PUBLIC
        spdlog::spdlog
        OpenSSL::SSL
        OpenSSL::Crypto
        nlohmann_json::nlohmann_json
        libpqxx::pqxx
)

if (WIN32)
    target_compile_definitions(CxxServer
        PUBLIC
            _WIN32_WINNT=0x0A00
            WINVER=0x0A00
    )
endif()

enable_testing()

option(CXXSERVER_BUILD_TESTS "Build tests" ON)

if (CXXSERVER_BUILD_TESTS)
    add_subdirectory(tests)
endif()