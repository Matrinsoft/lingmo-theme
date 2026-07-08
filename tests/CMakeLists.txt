set(CMAKE_AUTOMOC ON)

function(add_lingmo_test NAME)
    add_executable(${NAME} ${NAME}.cpp)
    target_link_libraries(${NAME} PRIVATE Lingmo::Theme Qt6::Test)
    target_compile_definitions(${NAME} PRIVATE
        DATA_DIR="${CMAKE_SOURCE_DIR}/data"
    )
    set_target_properties(${NAME} PROPERTIES UNITY_BUILD OFF)
    add_test(NAME ${NAME} COMMAND ${NAME})
endfunction()

add_lingmo_test(tst_Theme)
add_lingmo_test(tst_ColorPalette)
add_lingmo_test(tst_Typography)
add_lingmo_test(tst_Metrics)
add_lingmo_test(tst_Validator)
add_lingmo_test(tst_DefaultThemes)

if(Qt6Quick_FOUND)
    add_lingmo_test(tst_QmlImport)
    target_link_libraries(tst_QmlImport PRIVATE Qt6::Quick Qt6::Qml)
    target_compile_definitions(tst_QmlImport PRIVATE
        QML_IMPORT_PATH="${CMAKE_BINARY_DIR}/qml/LingmoTheme"
    )
endif()
