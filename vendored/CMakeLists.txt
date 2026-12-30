# Log.c
add_library(Logc STATIC log.c-master/src/log.c)
target_include_directories(Logc SYSTEM
PUBLIC
    log.c-master/include
)

# cJSON
add_library(cJSON STATIC cJSON_1.7.19/cJSON.c)
target_include_directories(cJSON SYSTEM
PUBLIC
    cJSON_1.7.19
)

# SDL3 and SDL_TTF
set(SDL_SHARED ON)
set(SDL_STATIC OFF)
set(SDL_TEST_LIBRARY OFF)
set(SDL_TESTS OFF)
set(SDL_EXAMPLES OFF)
set(SDL_INSTALL OFF)
set(SDL_CAMERA OFF)
set(SDL_HAPTIC OFF)
set(SDL_SENSOR OFF)
add_subdirectory(SDL-release-3.4.22 EXCLUDE_FROM_ALL)
set(SDLTTF_VENDORED ON)
add_subdirectory(SDL_ttf-release-3.2.2 EXCLUDE_FROM_ALL)