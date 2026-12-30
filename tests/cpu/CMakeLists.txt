register_test(unit_test_cpu_registers
    "Unit"
    "[UNIT] CPU/Registers"
    unit_test_registers.c
)

register_test(unit_test_cpu_alu
    "Unit"
    "[UNIT] CPU/ALU"
    unit_test_alu.c
)

register_test(int_test_cpu
    "Integration"
    "[INT] CPU"
    int_test_cpu.c
)
target_compile_definitions(int_test_cpu
PRIVATE
    TEST_DATA_DIR="${CMAKE_SOURCE_DIR}/vendored/SingleStepTests_sm83/v1/"
)
target_link_libraries(int_test_cpu
PRIVATE
    SDL3::SDL3
)