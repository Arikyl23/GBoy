/**
 * @file assets.h
 * @brief API for handling external asset files like Images/Fonts/etc.
 */
#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif
    /**
     * @brief Structure defining an Asset. Assets are always statically loaded in the data section
     * of the program.
     */
    struct asset {
        /** @brief Byte Array containing the asset's data. */
        const char* data;
        /** @brief Length of `data` */
        size_t      size;
    };

    /**
     * @brief Fetches a reference to static memory containing an asset at the requested path. This
     * is always relative to the project's "assets" directory.
     * @param path Path to the asset relative to the project's "assets" directory.
     * @returns A valid asset object. If the asset does not exist (bad path), an empty asset is
     * returned instead (null char* and 0 size).
     */
    struct asset assets_get_file(const char* path);

#ifdef __cplusplus
}
#endif
