#include "graphic-game-board.h"
#include "colors.h"
#include "checkerboard.h"
#include "reversiboard.h"
#include "battleshipboard.h"

volatile bool user_interrupt = false;

int board_type;
bool piece_picked = false; // true when a square with a piece present is selected
int selected_piece = 0;
int selected_square_row = 0;
int selected_square_col = 0;

typedef enum
{
    PLAIN,
    KING
} CheckerType;

struct Checker
{
    CheckerType type;
    uint16_t color;
};

// Game state
// create the board array
// static uint8_t board[BOARD_SIZE][BOARD_SIZE];
// starting position for the selection box
int selector_r = REVERSI_START_ROW;
int selector_c = REVERSI_START_COLUMN;

// setup the starting positions
uint8_t board[BOARD_SIZE][BOARD_SIZE];

void init_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE], int bt)
{
    board_type = bt; // set the board for use elswhere
    if (board_type == REVERSI)
        init_reversi_board(b);
    else if (board_type == CHECKERS)
        init_checkers_board(b);
}

int get_piece(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE], int r, int c)
{
    return (*b)[r][c];
}

void place_piece(const uint16_t (*piece)[SPRITE_SIZE * SPRITE_SIZE], int r, int c)
{
    int x = (OFFSET_PX + CELL_SIZE * c) + 2;
    int y = (OFFSET_PX + CELL_SIZE * r) + 2;
    lcd_blit((*piece), x, y, SPRITE_SIZE, SPRITE_SIZE);
    sleep_ms(8);
}

void select_square(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE], int r, int c)
{
    int square_contents = get_piece(b, r, c);
    if (board_type == CHECKERS)
    {
        // Only place a selected piece on a square that is
        // empty and green
        if (piece_picked && (square_contents == EMPTY) && ((c + r) % 2 != 0))
        {
            switch (selected_piece)
            {
            case BLUE:
                place_piece(&blue_checker, r, c);
                (*b)[r][c] = BLUE;
                break;
            case RED:
                place_piece(&red_checker, r, c);
                (*b)[r][c] = RED;
                break;
            default:
                break;
            }
            piece_picked = false;
            remove_piece(selected_square_row, selected_square_col);
            (*b)[selected_square_row][selected_square_col] = EMPTY;
            draw_selector(r, c);
        }
        else if (!piece_picked && square_contents != EMPTY)
        {
            selected_piece = square_contents;
            piece_picked = true;
            selected_square_col = c;
            selected_square_row = r;
        }
    }
}
void remove_piece(int r, int c)
{
    switch (board_type)
    {
    case CHECKERS:
        int x = (OFFSET_PX + CELL_SIZE * c) + 1;
        int y = (OFFSET_PX + CELL_SIZE * r) + 1;
        if ((c + r) % 2 == 0)
        {
            lcd_solid_rectangle(GAMEBOARD_CREAM, x, y, CELL_SIZE, CELL_SIZE);
        }
        else
        {
            lcd_solid_rectangle(GAMEBOARD_DARK_GREEN, x, y, CELL_SIZE, CELL_SIZE);
        }
        break;
    }
}

// remove the selector box from the current location
void erase_selector(uint16_t color)
{
    int lx = CELL_SIZE * selector_c + OFFSET_PX + 2;       // left selection box bar
    int rx = CELL_SIZE * (selector_c + 1) + OFFSET_PX - 1; // right selection box bar
    int ly = CELL_SIZE * selector_r + OFFSET_PX + 2;       // top selection box bar
    int ry = CELL_SIZE * (selector_r + 1) + OFFSET_PX - 1; // bottom selection box bar
    int l = SPRITE_SIZE;                                   // selection box border bar length
    int w = 1;                                             // selection box border bar width
    lcd_solid_rectangle(color, lx, ly, w, l);              // Left
    lcd_solid_rectangle(color, lx, ly, l, w);              // Top
    lcd_solid_rectangle(color, rx, ly, w, l);              // Right
    lcd_solid_rectangle(color, lx, ry, l, w);              // Bottom
}

void draw_selector(int new_r, int new_c)
{
    int lx = CELL_SIZE * new_c + OFFSET_PX + 2;           // left selection box bar
    int rx = CELL_SIZE * (new_c + 1) + OFFSET_PX - 1;     // right selection box bar
    int ly = CELL_SIZE * new_r + OFFSET_PX + 2;           // top selection box bar
    int ry = CELL_SIZE * (new_r + 1) + OFFSET_PX - 1;     // bottom selection box bar
    int l = SPRITE_SIZE;                                  // selection box border bar length
    int w = 1;                                            // selection box border bar width
    lcd_solid_rectangle(GAMEBOARD_MAGENTA, lx, ly, w, l); // Left
    lcd_solid_rectangle(GAMEBOARD_MAGENTA, lx, ly, l, w); // Top
    lcd_solid_rectangle(GAMEBOARD_MAGENTA, rx, ly, w, l); // Right
    lcd_solid_rectangle(GAMEBOARD_MAGENTA, lx, ry, l, w); // Bottom
}

void move_selector(int new_r, int new_c)
{
    if ((new_r < BOARD_SIZE && new_r >= 0) && (new_c < BOARD_SIZE && new_c >= 0))
    {
        if (board_type == REVERSI)
        {
            erase_selector(GAMEBOARD_DARK_GREEN);
        }
        else if (board_type == CHECKERS)
        {
            if ((selector_r + selector_c) % 2 == 0)
            {
                erase_selector(GAMEBOARD_CREAM);
            }
            else if (!piece_picked || (selector_r != selected_square_row) || (selector_c != selected_square_col))
            {
                erase_selector(GAMEBOARD_DARK_GREEN);
            }
        }
        draw_selector(new_r, new_c);
        // set new selection box position
        selector_c = new_c;
        selector_r = new_r;
    }
}

// void draw_reversi_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE])
// {
//     int draw_delay = 0;
//     lcd_solid_rectangle(GAMEBOARD_LIGHT_BLACK, OFFSET_PX, OFFSET_PX, BOARD_PX, BOARD_PX);
//     for (int r = 0; r < BOARD_SIZE; r++)
//     {
//         for (int c = 0; c < BOARD_SIZE; c++)
//         {
//             int x = (OFFSET_PX + CELL_SIZE * c) + 2;
//             int y = (OFFSET_PX + CELL_SIZE * r) + 2;
//             lcd_solid_rectangle(GAMEBOARD_DARK_GREEN, x, y, SPRITE_SIZE, SPRITE_SIZE);
//             sleep_ms(draw_delay);
//         }
//     }
//     for (int r = 0; r < BOARD_SIZE; r++)
//     {
//         for (int c = 0; c < BOARD_SIZE; c++)
//         {
//             if ((*b)[r][c] == EMPTY)
//                 continue;
//             else if ((*b)[r][c] == BLACK)
//             {
//                 place_piece(&black_disc, r, c);
//             }
//             else
//             {
//                 place_piece(&white_disc, r, c);
//             }
//         }
//     }
//     move_selector(selector_r, selector_c);
// }

void render_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE])
{
    lcd_clear_screen(); // Clear the display before rendering the board

    if (board_type == REVERSI)
        draw_reversi_board(b);
    else if (board_type == CHECKERS)
        draw_checkers_board(b);
    else if (board_type == BATTLESHIP_BOARD)
        draw_battleship_board();
}

void redraw_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE])
{
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            if ((*b)[r][c] == EMPTY)
            {
                continue;
            }
            else if ((*b)[r][c] == BLACK)
            {
                place_piece(&black_disc, r, c);
            }
            else
            {
                place_piece(&white_disc, r, c);
            }
        }
    }
    move_selector(selector_r, selector_c);
}
