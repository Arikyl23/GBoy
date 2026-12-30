/**
 * @file int_test_cpu.c
 * @brief File containing tests to verify the functionality Central Processing Unit (CPU). These
 * tests integrate the functionality of the registers and ALU as they are critical submodules of the
 * CPU.
 */
#include <stdbool.h>

#include "DEFINES.h"
#include "components/cpu/cpu.h"
#include "testing.h"

LOG_MODULE_SETUP_DEFAULT("INT TEST CPU");

static bool test_cpu_module(void);

static int load_test(byte opcode);

int main(void) {
    // 0 indicates a success, 1 a failure
    return (test_cpu_module() == true) ? 0 : 1;
}

static bool test_cpu_module(void) { return true; }

static int load_test(byte opcode) { struct registers reg = {0}; }
