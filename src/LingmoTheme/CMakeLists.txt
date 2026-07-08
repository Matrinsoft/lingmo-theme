set(PRIVATE_HEADERS
    private/ColorPalette_p.h
    private/Typography_p.h
    private/Metrics_p.h
    private/Theme_p.h
)

set(SOURCES
    ColorPalette.cpp
    Typography.cpp
    Metrics.cpp
    Theme.cpp
    ThemeValidator.cpp
)

set(PUBLIC_HEADERS
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/Theme.h
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/ThemeValidator.h
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/ColorPalette.h
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/Typography.h
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/Metrics.h
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/Types.h
)

add_library(LingmoTheme SHARED ${SOURCES} ${PUBLIC_HEADERS})
add_library(Lingmo::Theme ALIAS LingmoTheme)

target_include_directories(LingmoTheme
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(LingmoTheme
    PUBLIC
        Qt6::Core
        Qt6::Gui
)

set_target_properties(LingmoTheme PROPERTIES
    VERSION               ${PROJECT_VERSION}
    SOVERSION             1
    EXPORT_NAME           LingmoTheme
    DEFINE_SYMBOL         LINGMOTHEME_LIBRARY
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
    AUTOMOC               ON
    UNITY_BUILD           OFF
)

configure_file(
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/LingmoThemeExport.h.in
    ${CMAKE_BINARY_DIR}/include/LingmoTheme/LingmoThemeExport.h
    @ONLY
)

configure_file(
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/LingmoThemeVersion.h.in
    ${CMAKE_BINARY_DIR}/include/LingmoTheme/LingmoThemeVersion.h
    @ONLY
)

include(CMakePackageConfigHelpers)
configure_package_config_file(
    ${CMAKE_SOURCE_DIR}/cmake/LingmoThemeConfig.cmake.in
    ${CMAKE_BINARY_DIR}/cmake/LingmoThemeConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LingmoTheme
)

target_include_directories(LingmoTheme
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/include>
)

install(TARGETS LingmoTheme
    EXPORT  LingmoThemeTargets
    LIBRARY COMPONENT LingmoTheme RUNTIME COMPONENT LingmoTheme
    RUNTIME COMPONENT LingmoTheme
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/LingmoTheme
)

install(FILES
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/ColorPalette.h
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/Typography.h
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/Metrics.h
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/Types.h
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/Theme.h
    ${CMAKE_SOURCE_DIR}/include/LingmoTheme/ThemeValidator.h
    ${CMAKE_BINARY_DIR}/include/LingmoTheme/LingmoThemeVersion.h
    ${CMAKE_BINARY_DIR}/include/LingmoTheme/LingmoThemeExport.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/LingmoTheme
)

install(EXPORT LingmoThemeTargets
    FILE      LingmoThemeTargets.cmake
    NAMESPACE Lingmo::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LingmoTheme
)

install(FILES
    ${CMAKE_BINARY_DIR}/cmake/LingmoThemeConfig.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LingmoTheme
)
