/**
 * @file int_test_cpu.c
 * @brief File containing tests to verify the functionality Central Processing Unit (CPU). These
 * tests integrate the functionality of the registers and ALU as they are critical submodules of the
 * CPU.
 */
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>
#include <cJSON.h>
#include <stdbool.h>

#include "DEFINES.h"
#include "components/cpu/cpu.h"
#include "components/memory/mmu.h"
#include "testing.h"
#include "utility/macros.h"

LOG_MODULE_SETUP_DEFAULT("INT TEST CPU");

#define LOG_SDL_ERROR(log)                                                                         \
    do {                                                                                           \
        log_error("SDL Error: %s\n\tReason: %s", log, SDL_GetError());                             \
        SDL_ClearError();                                                                          \
    } while (0);

struct ram_entry {
    word addr;
    byte value;
};

struct memory_state {
    struct registers  reg;
    struct ram_entry* ram_entries;
    size_t            ram_entry_count;
    byte              ie;
    byte              ei;
};

struct bus_access {
    enum bus source;
    word     addr;
    byte     value;
    char     action;
    bool     valid;
};

static struct {
    char*       json_text;
    size_t      json_text_length;
    const char* json_text_next_test;

    byte opcode;
    bool cb;
    struct {
        char*               name;
        struct memory_state initial;
        struct memory_state expected;
    } curr_test;

    struct {
        byte              mem[0x10000];
        bool              defined[0x10000];
        struct bus_access bus_log[16];
        size_t            log_count;
    } io;
} m_ctx;

static int  init(void);
static bool test_cpu_module(void);
static bool test_core_opcodes(void);
static bool test_cb_opcodes(void);

static int  load_test_set(const char* filename);
static int  unload_test_set(void);
static bool run_test_set(void);

static int  load_next_test(void);
static int  setup_test_env(void);
static bool run_test(void);
static int  clear_curr_test(void);

static size_t get_object_length(void);
static int    parse_state(const cJSON* property, struct memory_state* state);

static byte read_hook(const enum bus source, const word addr);
static void write_hook(const enum bus source, const word addr, const byte value);
static void log_io(
    const enum bus source,
    const word     addr,
    const byte     value,
    const char     action,
    const bool     valid
);

int main(void) {
    // 0 indicates a success, 1 a failure
    return (test_cpu_module() == true) ? 0 : 1;
}

static bool test_cpu_module(void) {
    ASSERT_OK(init(), "Failed to initialize testing module");

    ASSERT_TRUE(test_core_opcodes(), "Core Opcode(s) Failed");
    ASSERT_TRUE(test_cb_opcodes(), "CB Opcode(s) Failed");

    return true;
}

static bool test_core_opcodes(void) {
    int rc;

    // Skip 0xCB and any undefined opcodes
    const byte skip_opcodes[] =
        {0xCB, 0xD3, 0xDB, 0xDD, 0xE3, 0xE4, 0xEB, 0xEC, 0xED, 0xF4, 0xFC, 0xFD};

    m_ctx.cb = false;
    for (word opcode = 0x0000; opcode < 0x0100; opcode++) {
        bool skip = false;
        for (int i = 0; i < GB_ARRAY_SIZEOF(skip_opcodes); i++) {
            if (opcode == skip_opcodes[i]) {
                skip = true;
                break;
            }
        }
        if (skip == true) { continue; }

        m_ctx.opcode = (byte)opcode;

        char* filepath;
        rc = SDL_asprintf(&filepath, "%s%.2x.json", TEST_DATA_DIR, opcode);
        if (rc < 0) {
            LOG_SDL_ERROR("Failed to construct filepath.");
            return false;
        } else if (rc == 0) {
            log_error("Test file \"%s\" is empty?");
            return false;
        }

        rc = load_test_set(filepath);
        if (rc != 0) {
            log_error("Failed to load test set for opcode 0x%.2X", opcode);
            SDL_free(filepath);
            return false;
        }

        SDL_free(filepath);
        filepath = NULL;

        ASSERT_TRUE(run_test_set(), "Test set for opcode 0x%.2X failed", opcode);

        unload_test_set();
    }

    return true;
}

static bool test_cb_opcodes(void) {
    int rc;

    m_ctx.cb = true;
    for (word opcode = 0x0000; opcode < 0x0100; opcode++) {
        m_ctx.opcode = (byte)opcode;

        char* filepath;
        rc = SDL_asprintf(&filepath, "%scb %.2x.json", TEST_DATA_DIR, opcode);
        if (rc < 0) {
            LOG_SDL_ERROR("Failed to construct filepath.");
            return false;
        } else if (rc == 0) {
            log_error("Test file \"%s\" is empty?");
            return false;
        }

        rc = load_test_set(filepath);
        if (rc != 0) {
            log_error("Failed to load test set for opcode 0xCB%.2X", opcode);
            SDL_free(filepath);
            return false;
        }

        SDL_free(filepath);
        filepath = NULL;

        ASSERT_TRUE(run_test_set(), "Test set for opcode 0xCB%.2X failed", opcode);

        unload_test_set();
    }

    return true;
}

static int init(void) {
    m_ctx.json_text           = NULL;
    m_ctx.json_text_length    = 0;
    m_ctx.json_text_next_test = NULL;

    m_ctx.opcode             = 0x00;
    m_ctx.cb                 = false;
    m_ctx.curr_test.name     = NULL;
    m_ctx.curr_test.initial  = (struct memory_state){0};
    m_ctx.curr_test.expected = (struct memory_state){0};

    mmu_testing_set_io_hooks(read_hook, write_hook);

    return 0;
}

static int load_test_set(const char* filepath) {
    int rc;

    if (m_ctx.json_text != NULL) {
        log_error("Attempted to load next test set without clearing old set");
        return -1;
    }

    if (SDL_GetPathInfo(filepath, NULL) == false) {
        log_error("Testing file \"%s\" was not found.", filepath);
        return -1;
    }

    m_ctx.json_text = (char*)SDL_LoadFile(filepath, &m_ctx.json_text_length);
    if (m_ctx.json_text == NULL) {
        LOG_SDL_ERROR("Failed to load data from file.");
        return -1;
    } else if (m_ctx.json_text_length == 0) {
        log_error("Loaded file has zero size.");
        return -1;
    }

    m_ctx.json_text_next_test = SDL_strchr(m_ctx.json_text, '{');
    if (m_ctx.json_text_next_test == NULL) {
        log_error("No initial JSON object detected in file data");
        return -1;
    }

    return 0;
}
static int unload_test_set(void) {
    SDL_free(m_ctx.json_text);
    m_ctx.json_text           = NULL;
    m_ctx.json_text_next_test = NULL;
    m_ctx.json_text_length    = 0;

    return 0;
}
static bool run_test_set(void) {
    do {
        load_next_test();
        ASSERT_TRUE(run_test(), "Test \"%s\" failed.", m_ctx.curr_test.name);
        clear_curr_test();
    } while (m_ctx.json_text_next_test != NULL);

    return true;
}

static int load_next_test(void) {
    cJSON* json_obj = NULL;
    cJSON* property = NULL;

    // Ensure old data is cleaned up
    if (m_ctx.curr_test.name != NULL) {
        log_error("Previous test was not cleaned up before loading next.");
        return -1;
    }

    size_t obj_length = get_object_length();
    if (obj_length <= 0) {
        log_error("Failed compute object length.");
        return -1;
    }

    json_obj = cJSON_ParseWithLength(m_ctx.json_text_next_test, obj_length);
    if (json_obj == NULL) {
        log_error("Failed to parse test's JSON object.");
        return -1;
    }

    // Get Test Name
    property = cJSON_GetObjectItemCaseSensitive(json_obj, "name");
    if (cJSON_IsString(property) == false || property->valuestring == NULL) {
        log_error("Test name was not a valid string");
        goto cleanup;
    }
    m_ctx.curr_test.name = SDL_strndup(property->valuestring, obj_length);
    if (m_ctx.curr_test.name == NULL) {
        log_error("Failed to copy test name out of JSON object");
        goto cleanup;
    }

    // Get Iniital State
    property = cJSON_GetObjectItemCaseSensitive(json_obj, "initial");
    if (cJSON_IsObject(property) == false) {
        log_error("Failed to find initial state settings for test \"%s\".", m_ctx.curr_test.name);
        goto cleanup;
    }
    if (parse_state(property, &m_ctx.curr_test.initial) != 0) {
        log_error("Failed to parse initial state settings for test \"%s\".", m_ctx.curr_test.name);
        goto cleanup;
    }

    // Get Final State
    property = cJSON_GetObjectItemCaseSensitive(json_obj, "final");
    if (cJSON_IsObject(property) == false) {
        log_error("Failed to find final state settings for test \"%s\".", m_ctx.curr_test.name);
        goto cleanup;
    }
    if (parse_state(property, &m_ctx.curr_test.expected) != 0) {
        log_error("Failed to parse final state settings for test \"%s\".", m_ctx.curr_test.name);
        goto cleanup;
    }

    // Update next test pointer
    m_ctx.json_text_next_test = SDL_strchr(m_ctx.json_text_next_test + obj_length, '{');

    cJSON_Delete(json_obj);

    return 0;

cleanup:
    if (json_obj != NULL) { cJSON_Delete(json_obj); }
    clear_curr_test();
    return -1;
}
static int setup_test_env(void) {
    cpu_testing_set_registers(&m_ctx.curr_test.initial.reg);

    SDL_zero(m_ctx.io);
    for (int i = 0; i < m_ctx.curr_test.initial.ram_entry_count; i++) {
        word addr              = m_ctx.curr_test.initial.ram_entries[i].addr;
        byte value             = m_ctx.curr_test.initial.ram_entries[i].value;
        m_ctx.io.defined[addr] = true;
        m_ctx.io.mem[addr]     = value;
    }

    return 0;
}
static bool run_test(void) {
    ASSERT_OK(setup_test_env(), "Failed to setup test environment for test");

    // Execute opcode and ensure CPU reports success
    ASSERT_OK(cpu_execute(), "CPU reported error status.");
    struct registers results  = cpu_snapshot_registers();
    struct registers expected = m_ctx.curr_test.expected.reg;

#define ASSERT_REG(_reg)                                                                           \
    do {                                                                                           \
        ASSERT_EQ(                                                                                 \
            results._reg,                                                                          \
            expected._reg,                                                                         \
            #_reg " Mismatch:\n\tExpected: 0x%.4X\n\tActual: 0x%.4X",                              \
            expected._reg,                                                                         \
            results._reg                                                                           \
        );                                                                                         \
    } while (0)

    // Validate Registers
    ASSERT_REG(PC);
    ASSERT_REG(SP);
    ASSERT_REG(BC);
    ASSERT_REG(DE);
    ASSERT_REG(HL);
    ASSERT_REG(AF);
    ASSERT_REG(IME);

    // Validate Bus Operations
    for (int i = 0; i < m_ctx.io.log_count; i++) {
        struct bus_access log = m_ctx.io.bus_log[i];
        ASSERT_TRUE(
            log.valid,
            "Invalid Bus Operation (%c):\n\tSource: %s\n\tADDR: 0x%.4X\n\tValue: 0x%.2X",
            log.action,
            bus_to_string(log.source),
            log.addr,
            log.value
        );
    }

    // Validate Final Memory
    for (int i = 0; i < m_ctx.curr_test.expected.ram_entry_count; i++) {
        word addr  = m_ctx.curr_test.expected.ram_entries[i].addr;
        byte value = m_ctx.curr_test.expected.ram_entries[i].value;
        ASSERT_EQ(
            m_ctx.io.mem[addr],
            value,
            "Memory Mismatch:\n\tExpected: 0x%.2X\n\tActual: 0x%.2X",
            value,
            m_ctx.io.mem[addr]
        );
    }

    return true;
}
static int clear_curr_test(void) {
    SDL_free(m_ctx.curr_test.name);
    SDL_free(m_ctx.curr_test.initial.ram_entries);
    SDL_free(m_ctx.curr_test.expected.ram_entries);

    SDL_zero(m_ctx.curr_test);
}

static size_t get_object_length(void) {
    const char* start = m_ctx.json_text_next_test;
    const char* end   = m_ctx.json_text + m_ctx.json_text_length;
    int         depth = 0;

    for (const char* c = start; c < end && *c != '\0'; c++) {
        switch (*c) {
        case '{':
            depth++;
            break;
        case '}':
            depth--;
            if (depth == 0) { return (size_t)(c - start) + 1; }
            break;
        }
    }

    log_error("Malformed object. Unable to find end of object.");
    return 0;
}

static int parse_state(const cJSON* property, struct memory_state* state) {
    cJSON* item = NULL;

    if (state == NULL) {
        log_error("No memory state given to fill in.");
        return -1;
    }

    cJSON_ArrayForEach(item, property) {
        if (cJSON_IsNumber(item) == true) {
            if (SDL_strcmp(item->string, "pc") == 0) {
                state->reg.PC = item->valueint;
            } else if (SDL_strcmp(item->string, "sp") == 0) {
                state->reg.SP = item->valueint;
            } else if (SDL_strcmp(item->string, "a") == 0) {
                state->reg.A = item->valueint;
            } else if (SDL_strcmp(item->string, "b") == 0) {
                state->reg.B = item->valueint;
            } else if (SDL_strcmp(item->string, "c") == 0) {
                state->reg.C = item->valueint;
            } else if (SDL_strcmp(item->string, "d") == 0) {
                state->reg.D = item->valueint;
            } else if (SDL_strcmp(item->string, "e") == 0) {
                state->reg.E = item->valueint;
            } else if (SDL_strcmp(item->string, "f") == 0) {
                state->reg.F = item->valueint;
            } else if (SDL_strcmp(item->string, "h") == 0) {
                state->reg.H = item->valueint;
            } else if (SDL_strcmp(item->string, "l") == 0) {
                state->reg.L = item->valueint;
            } else if (SDL_strcmp(item->string, "ie") == 0) {
                state->ie = item->valueint;
            } else if (SDL_strcmp(item->string, "ime") == 0) {
                state->reg.IME = item->valueint == 1;
            } else if (SDL_strcmp(item->string, "ei") == 0) {
                state->ei = item->valueint;
            } else {
                log_error("Unknown Integral property \"%s\" found in test JSON", item->string);
                goto cleanup;
            }
        } else if (cJSON_IsArray(item) == true) {
            if (SDL_strcmp(item->string, "ram") == 0) {
                cJSON* ram_entry = NULL;

                state->ram_entry_count = cJSON_GetArraySize(item);
                state->ram_entries = SDL_calloc(state->ram_entry_count, sizeof(struct ram_entry));
                if (state->ram_entries == NULL) {
                    log_error("Failed to allocated space for RAM entires");
                    goto cleanup;
                }

                int i = 0;
                cJSON_ArrayForEach(ram_entry, item) {
                    if (cJSON_GetArraySize(ram_entry) != 2) {
                        log_error("Malformed ram entry found in JSON");
                        goto cleanup;
                    }
                    state->ram_entries[i].addr  = cJSON_GetArrayItem(ram_entry, 0)->valueint;
                    state->ram_entries[i].value = cJSON_GetArrayItem(ram_entry, 1)->valueint;
                    i++;
                }
            }
        } else {
            log_error("Unknown property \"%s\" found in test JSON", item->string);
            goto cleanup;
        }
    }

    return 0;

cleanup:
    if (state->ram_entries != NULL) { SDL_free(state->ram_entries); }
    return -1;
}

static byte read_hook(const enum bus source, const word addr) {
    bool defined = m_ctx.io.defined[addr];
    byte value   = m_ctx.io.mem[addr];
    log_io(source, addr, value, 'r', defined);
    return value;
}
static void write_hook(const enum bus source, const word addr, const byte value) {
    bool defined = m_ctx.io.defined[addr];
    log_io(source, addr, value, 'w', defined);
    m_ctx.io.mem[addr] = value;
}
static void log_io(
    const enum bus source,
    const word     addr,
    const byte     value,
    const char     action,
    const bool     valid
) {
    if (m_ctx.io.log_count >= GB_ARRAY_SIZEOF(m_ctx.io.bus_log)) {
        log_fatal(-1, true, "Bus Log Overflowed. Unable to track io operations.");
    }

    m_ctx.io.bus_log[m_ctx.io.log_count++] = (struct bus_access){
        .source = source,
        .addr   = addr,
        .value  = value,
        .action = action,
        .valid  = valid,
    };
}
