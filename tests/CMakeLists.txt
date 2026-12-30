macro(register_test EXEC_NAME TYPE TEST_NAME CODE_FILES)
    add_executable(${EXEC_NAME} ${CODE_FILES})
    target_link_libraries(${EXEC_NAME} PRIVATE GBoy_Internal_Test)
    add_test(
        NAME ${TEST_NAME}
        COMMAND ${EXEC_NAME}
    )
    set_tests_properties(${TEST_NAME} PROPERTIES LABELS "${TYPE}")
endmacro()

add_subdirectory(cpu)
add_subdirectory(memory)