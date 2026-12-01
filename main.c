/**
 * @file main.c
 * @brief Main entry point and input loop for a two-player board game on PicoCalc.
 *
 * Summary:
 * Initializes the PicoCalc display, backlights, and initial board state, then
 * runs a blocking keyboard loop to handle game actions:
 * - Arrow Keys: Move the selection cursor within board boundaries.
 * - Return / Enter: Place the active player's disc (alternating white and black)
 *   at the current cursor position.
 * - Escape / Q / q: Exit back to the PicoCalc shell.
 */

#include "pico/bootrom.h"

#include "graphic-game-board.h"
#include "screenshot/lcdshot.h"

enum MenuColors
{
    MENU_WHITE = RGB565(255, 255, 255),
    MENU_RED = RGB565(255, 0, 0),
    MENU_GREEN = RGB565(0, 255, 0),
    MENU_BLUE = RGB565(0, 0, 255),
    MENU_CYAN = RGB565(0, 255, 255),
    MENU_MAGENTA = RGB565(255, 0, 255),
    MENU_YELLOW = RGB565(255, 255, 0),
    MENU_ORANGE = RGB565(255, 165, 0),
    MENU_PURPLE = RGB565(128, 0, 128),
    MENU_PINK = RGB565(255, 192, 203),
    MENU_BROWN = RGB565(165, 42, 42),
    MENU_GRAY = RGB565(128, 128, 128),
    MENU_LIGHT_GRAY = RGB565(211, 211, 211),
    MENU_DARK_GRAY = RGB565(169, 169, 169),
    MENU_LIGHT_BLUE = RGB565(173, 216, 230),
    MENU_DARK_BLUE = RGB565(0, 0, 139),
    MENU_LIGHT_GREEN = RGB565(144, 238, 144),
    MENU_DARK_GREEN = RGB565(0, 100, 0),
    MENU_LIGHT_RED = RGB565(255, 182, 193),
    MENU_DARK_RED = RGB565(139, 0, 0),
    MENU_LIGHT_YELLOW = RGB565(255, 255, 224),
    MENU_DARK_YELLOW = RGB565(204, 204, 0),
    MENU_CREAM = RGB565(255, 253, 208), // light squares are cream
    MENU_ROYAL_BLUE = RGB565(65, 105, 225),
    MENU_CHARCOAL = RGB565(54, 69, 79),
    MENU_CLASSIC_RED = RGB565(192, 36, 0), // red checkers
    MENU_CLASSIC_BLUE = RGB565(0, 36, 192) // blue checkers
};

// Menu definition
const char *menu_items[] = {
    "None",
    "Checkers",
    "Reversi"};
const int MENU_COUNT = sizeof(menu_items) / sizeof(menu_items[0]);

enum MenuColors menu_colors[] = {
    MENU_WHITE,
    MENU_RED,
    MENU_GREEN,
    MENU_BLUE,
    MENU_CYAN,
    MENU_MAGENTA,
    MENU_YELLOW,
    MENU_ORANGE,
    MENU_PURPLE,
    MENU_PINK,
    MENU_BROWN,
    MENU_GRAY,
    MENU_LIGHT_GRAY,
    MENU_DARK_GRAY,
    MENU_LIGHT_BLUE,
    MENU_DARK_BLUE,
    MENU_LIGHT_GREEN,
    MENU_DARK_GREEN,
    MENU_LIGHT_RED,
    MENU_DARK_RED,
    MENU_LIGHT_YELLOW,
    MENU_DARK_YELLOW
};

bool pause = true; // pause after completing an action

// Draws the menu using ANSI escape codes supported by the display driver
void draw_menu(int selected)
{
    // \033[H moves cursor to top-left (home); \033[?25l hides the blinking cursor
    printf("\033[H\033[?25l");
    printf("\r\n\r\n");

    for (int i = 0; i < MENU_COUNT; i++)
    {
        if (i == selected)
        {
            lcd_set_foreground(menu_colors[i]);
            lcd_set_reverse(true);
            printf("%-16s\r\n", menu_items[i]);
            lcd_set_reverse(false); // Reset to normal colors after printing the selected item
        }
        else
        {
            lcd_set_foreground(menu_colors[i]);
            printf("%-16s\r\n", menu_items[i]);
        }
        lcd_set_foreground(MENU_WHITE); // Reset foreground color to white for subsequent text
    }

    printf("\r\nUp, Down & Enter to select an option\n");
    printf("Esc to exit.\r\n");
    fflush(stdout);
}

int main()
{
    // Initialize standard I/O, PicoCalc hardware, and hide the text cursor
    stdio_init_all();
    picocalc_init();
    lcd_enable_cursor(false);

    // Set both LCD and keyboard backlights to maximum brightness (255)
    sb_write_lcd_backlight(255);
    sb_write_keyboard_backlight(255);

    BoardType board_type = NONE; // Default to no board selected
    draw_menu(0);                // Draw the initial menu with the first item selected
    int item_selected = 0;          // Track the currently selected menu item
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
            break; // Exit the loop to proceed with the selected board type
        }
    }
    // Set up the initial game board and game state
    //
    // void init_board(uint8_t (*b)[BOARD_SIZE][BOARD_SIZE], int board_type);
    //
    // Options for boardtype are
    //      CHECKERS
    //      REVERSI

    //lcd_clear_screen(); // Clear the display before rendering the board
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
        // Exit the application when Escape or Q/q is pressed
        case KEY_F1:
            picocalc_shell_exit();
            break;

        // Place a piece at the current selector position and switch turns
        case KEY_RETURN:
        case KEY_ENTER:
            select_square(&board, selector_r, selector_c);
            break;

        case KEY_UP:
            if (selector_r > 0)
            {
                move_selector(selector_r - 1, selector_c);
            }
            break;

        case KEY_DOWN:
            if (selector_r < BOARD_SIZE - 1)
            {
                move_selector(selector_r + 1, selector_c);
            }
            break;

        case KEY_RIGHT:
            if (selector_c < BOARD_SIZE - 1)
            {
                move_selector(selector_r, selector_c + 1);
            }
            break;

        case KEY_LEFT:
            if (selector_c > 0)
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
