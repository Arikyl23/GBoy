/**
 * @file ppu.h
 * @brief API for the Gameboy's Pixel Processing Unit (PPU)
 */
#pragma once

#include "DEFINES.h"

/**
 * @brief Processes the next Pixel and pushes it to the LCD.
 * @returns Status of the PPU. 0 if okay; otherwise, non-zero.
 */
int ppu_execute(void);

/**
 * @brief Handles side effect behaviours of writing to LCDC.
 * @param old_value Value before write.
 * @param new_value Value after write.
 * @returns Status Code. 0 if okay; otherwise, non-zero.
 */
int ppu_lcdc_write(byte old_value, byte new_value);

/**
 * @brief Gets the current scanlines dot count.
 */
int ppu_get_scanline_dot_count(void);
