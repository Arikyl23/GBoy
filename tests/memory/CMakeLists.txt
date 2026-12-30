# Add lower level tests first
add_subdirectory(cartridge)

register_test(unit_test_mmu
    "Unit"
    "[UNIT] MMU"
    unit_test_mmu.c
)

register_test(int_test_mmu
    "Integration"
    "[INT] MMU"
    int_test_mmu.c
)