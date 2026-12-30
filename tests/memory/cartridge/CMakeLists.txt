# Add lower level tests first
add_subdirectory(mbc)

register_test(int_test_memory_cartridge
    "Integration"
    "[INT] Memory/Cartridge"
    int_test_cartridge.c
)
target_link_libraries(int_test_memory_cartridge
PRIVATE
    SDL3::SDL3
)