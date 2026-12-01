#pragma once
#ifndef CHECKERBOARD_H
#define CHECKERBOARD_H

#include "graphic-game-board.h"

void init_checkers_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE]);
void draw_checkers_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE]);

#endif // CHECKERBOARD_H
