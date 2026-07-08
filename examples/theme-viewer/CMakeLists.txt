set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

qt_add_executable(theme-viewer
    main.cpp
    main.qml
)

target_link_libraries(theme-viewer PRIVATE
    Lingmo::Theme
    Qt6::Quick
    Qt6::Qml
)

target_compile_definitions(theme-viewer PRIVATE
    DATA_DIR="${CMAKE_SOURCE_DIR}/data"
)

install(TARGETS theme-viewer
    RUNTIME COMPONENT LingmoTheme
    DESTINATION ${CMAKE_INSTALL_BINDIR}
)
