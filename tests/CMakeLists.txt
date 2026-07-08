set(CMAKE_AUTOMOC ON)

function(add_lingmo_test NAME)
    add_executable(${NAME} ${NAME}.cpp)
    target_link_libraries(${NAME} PRIVATE Lingmo::Theme Qt6::Test)
    set_target_properties(${NAME} PROPERTIES UNITY_BUILD OFF)
    add_test(NAME ${NAME} COMMAND ${NAME})
endfunction()

add_lingmo_test(tst_Theme)
add_lingmo_test(tst_ColorPalette)
add_lingmo_test(tst_Typography)
add_lingmo_test(tst_Metrics)
