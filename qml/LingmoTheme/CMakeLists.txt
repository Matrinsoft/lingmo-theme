set(CMAKE_AUTOMOC ON)

qt_add_qml_module(LingmoThemeQml
    URI LingmoTheme
    VERSION 1.0
    QML_FILES
        LingmoThemeSingleton.qml
    SOURCES
        LingmoThemePlugin.cpp
    CLASS_NAME LingmoThemePlugin
    IMPORT_PATH ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(LingmoThemeQml
    PUBLIC
        Qt6::Qml
        Qt6::Quick
        Lingmo::Theme
)

install(TARGETS LingmoThemeQml
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/qt6/qml/LingmoTheme
)
