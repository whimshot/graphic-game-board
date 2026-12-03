/**
 * @file main.c
 * @brief Deomonstrates the different board types available in the library.
 *
 * Summary:
 * Initializes the PicoCalc display, backlights, and initial board state, then
 * runs a blocking keyboard loop to handle game actions:
 * - Arrow Keys: Move the selection cursor within board boundaries.
 * - Return / Enter: Select the highlighted square to place a piece (if valid).
 *   at the current cursor position.
 * - F1: Exit back to the PicoCalc shell.
 * - F4: Capture a screenshot of the current board and save it to the SD card.
 * - F5: Reset the PicoCalc to BOOTSELECT mode.
 */

#include <stdio.h>
#include "pico/bootrom.h"
#include "pico/time.h"
#include "pico/stdlib.h"

/*
    drivers
*/
#include "audio.h"

/*
    screenshot
*/
#include "lcdshot.h"

#include "gameboard.h"
#include "colors.h"
#include "music.h"
#include "battleshipboard.h"

const int MENU_COUNT = sizeof(BOARD_NAMES) / sizeof(BOARD_NAMES[0]); // Number of board types available

bool pause = true; // pause after completing an action

// Draws the menu using ANSI escape codes supported by the display driver
void draw_menu(int selected)
{
    // \033[H moves cursor to top-left (home); \033[?25l hides the blinking cursor
    printf("\033[H\033[?25l");
    lcd_set_underscore(true);
    printf("%-40s\n\n", "Game Board Demonstrations");
    lcd_set_underscore(false);

    for (int i = 0; i < MENU_COUNT; i++)
    {
        if (i == selected)
        {
            lcd_set_foreground(GAMEBOARD_COLORS[i]); // Set foreground color for the selected item
            lcd_set_reverse(true);
            printf("%2s%-12s\r\n", "", BOARD_NAMES[i]);
            lcd_set_reverse(false); // Reset to normal colors after printing the selected item
        }
        else
        {
            lcd_set_foreground(GAMEBOARD_COLORS[i]);
            printf("%2s%-12s\r\n", "", BOARD_NAMES[i]);
        }
        lcd_set_foreground(GAMEBOARD_WHITE); // Reset foreground color to white for subsequent text
    }

    printf("\nUp, Down & Enter to select.\n");
    printf("F1 to exit.\n");
    printf("F5 to reset to BOOTSELECT mode.\n");
    fflush(stdout);
}

int main()
{
    // Initialize standard I/O, PicoCalc hardware, and hide the text cursor
    stdio_init_all();
    picocalc_init();
    audio_init();
    lcd_enable_cursor(false);

    // Set both LCD and keyboard backlights to maximum brightness (255)
    sb_write_lcd_backlight(255);
    sb_write_keyboard_backlight(255);

    BoardType board_type = NONE; // Default to no board selected
    draw_menu(0);                // Draw the initial menu with the first item selected
    int item_selected = 0;       // Track the currently selected menu item
    while (board_type == NONE)   // Loop until a valid board type is selected
    {
        uint8_t key = (uint8_t)keyboard_get_key(); // Wait for and read the next key press
        switch (key)
        {
        case KEY_UP:
            item_selected = (item_selected - 1 + MENU_COUNT) % MENU_COUNT;
            draw_menu(item_selected);
            break;
        case KEY_DOWN:
            item_selected = (item_selected + 1) % MENU_COUNT;
            draw_menu(item_selected);
            break;
        case KEY_RETURN:
        case KEY_ENTER:
            board_type = (BoardType)item_selected; // Set the selected board type
            break;                                 // Exit the loop to proceed with the selected board type
        case KEY_F1:
            picocalc_shell_exit();
            break;
        case KEY_F5:
            audio_play_song_blocking(&why_cant_we_be_friends_song); // Play the "Why Can't We Be Friends?" song before exiting
            reset_usb_boot(0, 0);
            break;
        default:
            break; // Ignore any unmapped keys
        }
    }
    /*
        Set up the initial game board and game state

        void init_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE], int board_type);

        Working options for boardtype are
            CHECKERS
            REVERSI
    */
    const char *board_name = BOARD_NAMES[board_type];
    init_board(&board, board_type);
    render_board(&board);

    // Track current turn: -1 represents white disc, 1 represents black disc
    int disc_color = -1;

    // Main game loop: continuously poll for keyboard input
    while (true)
    {
        uint8_t key = (uint8_t)keyboard_get_key(); // Wait for and read the next key press

        switch (key)
        {
        case KEY_F1:
            picocalc_shell_exit();
            break;

        // Place a piece at the current selector position and switch turns
        case KEY_RETURN:
        case KEY_ENTER:
            select_square(&board, selector_r, selector_c);
            break;

        case KEY_UP:
            if (board_type == BATTLESHIP_BOARD)
            {   
                move_battleship_selector(-1, 0);
            }
            else if (selector_r > 0)
            {
                move_selector(selector_r - 1, selector_c);
            }
            break;

        case KEY_DOWN:
            if (board_type == BATTLESHIP_BOARD)
            {
                move_battleship_selector(1, 0);
            }
            else if (selector_r < BOARD_SIZE - 1)
            {
                move_selector(selector_r + 1, selector_c);
            }
            break;

        case KEY_RIGHT:
            if (board_type == BATTLESHIP_BOARD)
            {
                move_battleship_selector(0, 1);
            }
            else if (selector_c < BOARD_SIZE - 1)
            {
                move_selector(selector_r, selector_c + 1);
            }
            break;

        case KEY_LEFT:
            if (board_type == BATTLESHIP_BOARD)
            {
                move_battleship_selector(0, -1);
            }
            else if (selector_c > 0)
            {
                move_selector(selector_r, selector_c - 1);
            }
            break;

        case KEY_F4:
            char saved[80];
            lcd_screenshot(board_name, saved, sizeof saved);
            break;

        case KEY_F5:
            reset_usb_boot(0, 0);
            break;

        // Ignore any unmapped keys
        default:
            break;
        }
    }
}
