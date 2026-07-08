add_executable(lingmo-theme-validator main.cpp)
target_link_libraries(lingmo-theme-validator PRIVATE Lingmo::Theme Qt6::Core)
target_include_directories(lingmo-theme-validator PRIVATE ${CMAKE_SOURCE_DIR}/include)

install(TARGETS lingmo-theme-validator
    RUNTIME COMPONENT LingmoTheme
    DESTINATION ${CMAKE_INSTALL_BINDIR}
)
