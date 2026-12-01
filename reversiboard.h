#pragma once
#ifndef REVERSIBOARD_H
#define REVERSIBOARD_H

#include <stdint.h>
#include "graphic-game-board.h"
#include "colors.h"

void init_reversi_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE]);
void draw_reversi_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE]);

#endif // REVERSIBOARD_H
