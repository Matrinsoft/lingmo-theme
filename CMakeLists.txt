cmake_minimum_required(VERSION 3.21)

cmake_policy(SET CMP0077 NEW)
cmake_policy(SET CMP0092 NEW)
cmake_policy(SET CMP0128 NEW)

project(LingmoTheme
    VERSION 1.0.0
    DESCRIPTION "Lingmo Desktop - Design Token System"
    HOMEPAGE_URL "https://lingmo.org"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(GNUInstallDirs)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(LingmoCompilerSettings)
include(LingmoSanitizers)
include(LingmoPCH)

option(BUILD_TESTING "Build tests" ON)
option(LINGMO_ENABLE_SANITIZERS "Enable sanitizers" OFF)
option(LINGMO_ENABLE_UNITY_BUILD "Enable unity builds" OFF)
option(BUILD_EXAMPLES "Build example programs" OFF)

if(LINGMO_ENABLE_UNITY_BUILD AND NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_UNITY_BUILD ON)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui)
find_package(Qt6 COMPONENTS Qml Quick Test QUIET)

add_subdirectory(src)

if(Qt6Qml_FOUND)
    add_subdirectory(qml)
endif()

add_subdirectory(tools)

if(BUILD_EXAMPLES AND Qt6Quick_FOUND)
    add_subdirectory(examples)
endif()

if(BUILD_TESTING AND Qt6Test_FOUND)
    enable_testing()
    add_subdirectory(tests)
endif()

# Install default themes
install(DIRECTORY data/
    DESTINATION ${CMAKE_INSTALL_DATADIR}/LingmoTheme
)

# Install JSON schema
install(FILES schemas/theme.schema.json
    DESTINATION ${CMAKE_INSTALL_DATADIR}/LingmoTheme/schemas
)
