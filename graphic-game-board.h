#pragma once
#ifndef GRAPHIC_GAME_BOARD_H
#define GRAPHIC_GAME_BOARD_H

// --- Includes ---

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "pico/stdlib.h"

#if PICO_RP2350
#include "third_party/picocalc-shell/picocalc_shell.h"
#endif

#include "drivers/display.h"
#include "drivers/font.h"
#include "drivers/keyboard.h"
#include "drivers/lcd.h"
#include "drivers/onboard_led.h"
#include "drivers/picocalc.h"
#include "drivers/southbridge.h"

#include "screenshot/lcdshot.h"

#include "colors.h"

// --- Constants / Macros ---

// Board layout constants (8x8 grid of 36x36 px cells = 288x288 px)
// The board is square so we don't have to store separate x and y
// constants.
#define BOARD_SIZE 8 // 8x8 board = 64 squares
#define CELL_SIZE 36
#define SCREEN_PX 320
#define BOARD_PX (BOARD_SIZE * CELL_SIZE) + 2      // 288x288 pixel board
#define OFFSET_PX ((SCREEN_PX - BOARD_PX) / 2) - 1 // 16px margin left, right, top, and bottom
#define SPRITE_SIZE 34

/*
   Initial starting positions for the selection box on the board.
   The selection box is used to select a square on the board for placing a piece.
*/
/* Reversi */
#define REVERSI_START_ROW 2
#define REVERSI_START_COLUMN 2

/* Checkers */
#define CHECKERS_START_ROW 4
#define CHECKERS_START_COLUMN 3

// --- typedefs and declarations ---

extern const uint16_t white_disc[SPRITE_SIZE * SPRITE_SIZE];
extern const uint16_t black_disc[SPRITE_SIZE * SPRITE_SIZE];
extern const uint16_t red_checker[SPRITE_SIZE * SPRITE_SIZE];
extern const uint16_t blue_checker[SPRITE_SIZE * SPRITE_SIZE];

// grid square states

typedef enum
{
    EMPTY, // square is empty
    WHITE, // white piece
    BLACK, // black piece
    RED,   // red checker
    BLUE   // blue checker
} GridSquareStates;

typedef enum
{
    NONE,       // no board selected
    BATTLESHIP, // battleship board
    CHECKERS,   // checkers board
    CHESS,      // chess board
    REVERSI,    // reversi board
} BoardType;

static const char *const BOARD_NAMES[] = {
    [NONE] = "NONE",
    [BATTLESHIP] = "BATTLESHIP",
    [CHECKERS] = "CHECKERS",
    [CHESS] = "CHESS",
    [REVERSI] = "REVERSI",
};

extern int selector_r;
extern int selector_c;

extern uint8_t board[BOARD_SIZE][BOARD_SIZE];

// --- Function Prototypes ---

void init_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE], int board_type);
void place_piece(const uint16_t (*piece)[SPRITE_SIZE * SPRITE_SIZE], int c, int r);
void erase_selector(uint16_t color);
void draw_selector(int new_r, int new_c);
void move_selector(int new_r, int new_c);
void render_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE]);
void redraw_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE]);
void draw_checkers_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE]);
void init_checkers_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE]);
void init_reversi_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE]);
void select_square(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE], int r, int c);
void remove_piece(int r, int c);

#endif