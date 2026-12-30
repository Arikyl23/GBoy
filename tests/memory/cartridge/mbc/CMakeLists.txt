register_test(unit_test_memory_cartridge_mbc_dld
    "Unit"
    "[UNIT] Memory/Cartridge/MBC/DLD"
    unit_test_dld.c
)
register_test(unit_test_memory_cartridge_mbc_mbc1
    "Unit"
    "[UNIT] Memory/Cartridge/MBC/MBC1"
    unit_test_mbc1.c
)
register_test(int_test_memory_cartridge_mbc
    "Integration"
    "[INT] Memory/Cartridge/MBC"
    int_test_mbc.c
)