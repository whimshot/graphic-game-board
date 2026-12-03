#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#include "pico/stdlib.h"
#include "pico/bootrom.h"

#include "drivers/display.h"
#include "drivers/font.h"
#include "drivers/keyboard.h"
#include "drivers/lcd.h"
#include "drivers/onboard_led.h"
#include "drivers/picocalc.h"
#include "drivers/southbridge.h"

#include "battleshipboard.h"
#include "colors.h"
#include "third_party/picocalc-shell/picocalc_shell.h"
#include "screenshot/lcdshot.h"

#define RGB565(r, g, b) ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3))

#define DEFAULT_COLOR RGB565(255, 255, 255) // white lines
#define CARRIER_COLOR RGB565(255, 0, 0)     // red
#define BATTLESHIP_COLOR RGB565(0, 224, 0)  // green
#define CRUISER_COLOR RGB565(0, 0, 224)     // blue
#define SUBMARINE_COLOR RGB565(224, 224, 0) // yellow
#define DESTROYER_COLOR RGB565(224, 0, 224) // purple
#define FKEY_COLOR RGB565(0, 224, 224)      // lighter than blue blue

const int status_panel_column = 1;
const int status_panel_row = 12;

int selected_grid_row = 0;
int selected_grid_column = 0;

const ShipType SHIP_TYPES[] = {
    CARRIER,
    BATTLESHIP,
    CRUISER,
    SUBMARINE,
    DESTROYER,
};

const uint16_t SHIP_COLORS[] = {
    CARRIER_COLOR,
    BATTLESHIP_COLOR,
    CRUISER_COLOR,
    SUBMARINE_COLOR,
    DESTROYER_COLOR};

const int SHIP_SIZES[] = {5, 4, 3, 3, 2};

Ship player_ships[5];

// Now the function clearly returns a pointer to 'Row3'
Row10 *create_matrix(int rows)
{
    Row10 *matrix = malloc(rows * sizeof(Row10));
    if (matrix != NULL)
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < rows; j++)
            {
                matrix[i][j] = 0;
            }
        }
    }
    return matrix;
}

/*
    Set the properties of a ship based on its type, orientation, color, and size.
    Returns a struct Ship with the specified properties.
*/
Ship create_ship(ShipType type)
{
    Ship s;
    switch (type)
    {
    case CARRIER:
        s.color = CARRIER_COLOR;
        s.size = 5;
        s.type = CARRIER;
        strcpy(s.name, "Carrier");
        break;
    case BATTLESHIP:
        s.color = BATTLESHIP_COLOR;
        s.size = 4;
        s.type = BATTLESHIP;
        strcpy(s.name, "Battleship");
        break;
    case CRUISER:
        s.color = CRUISER_COLOR;
        s.size = 3;
        s.type = CRUISER;
        strcpy(s.name, "Cruiser");
        break;
    case SUBMARINE:
        s.color = SUBMARINE_COLOR;
        s.size = 3;
        s.type = SUBMARINE;
        strcpy(s.name, "Submarine");
        break;
    case DESTROYER:
        s.color = DESTROYER_COLOR;
        s.size = 2;
        s.type = DESTROYER;
        strcpy(s.name, "Destroyer");
        break;
    }
    s.row = 0;
    s.column = 0;
    s.damage = 0;
    s.orientation = VERTICAL;
    s.status = AFLOAT;

    return s;
}

void init_ships(Ship *ship_arr, int ship_count)
{
    for (int i = 0; i < ship_count; i++)
    {
        ship_arr[i] = create_ship(SHIP_TYPES[i]);
    }
}

int draw_big_ship(Ship *ship)
{
    int row = ship->row * 20 + 111;
    int column = ship->column * 20 + 111;
    for (int i = 0; i < ship->size; i++)
    {
        lcd_solid_rectangle(ship->color, column, row, 19, 19);
        if (ship->orientation == HORIZONTAL)
        {
            column += 20;
        }
        else
        {
            row += 20;
        }
    }
}

int erase_big_ship(Ship *ship)
{
    int row = ship->row * 20 + 111;
    int column = ship->column * 20 + 111;
    for (int i = 0; i < ship->size; i++)
    {
        lcd_solid_rectangle(GAMEBOARD_BLACK, column, row, 19, 19);
        if (ship->orientation == HORIZONTAL)
        {
            column += 20;
        }
        else
        {
            row += 20;
        }
    }
}

int draw_little_ship(Ship *ship)
{
    int row = ship->row * 8 + 101;
    int column = ship->column * 8 + 1;
    for (int i = 0; i < ship->size; i++)
    {
        lcd_solid_rectangle(ship->color, column, row, 7, 7);
        if (ship->orientation == HORIZONTAL)
        {
            column += 8;
        }
        else
        {
            row += 8;
        }
    }
}

int erase_little_ship(Ship *ship)
{
    int row = ship->row * 8 + 101;
    int column = ship->column * 8 + 1;
    for (int i = 0; i < ship->size; i++)
    {
        lcd_solid_rectangle(GAMEBOARD_BLACK, column, row, 7, 7);
        if (ship->orientation == HORIZONTAL)
        {
            column += 8;
        }
        else
        {
            row += 8;
        }
    }
}

void place_ship(Ship *ship, int row_delta, int column_delta)
{
    int old_row = ship->row;
    int old_column = ship->column;
    int new_row;
    int new_column;
    int row_offset = 10;
    int column_offset = 10;
    if (ship->orientation == HORIZONTAL)
    {
        column_offset = (column_offset - ship->size) + 1;
    }
    else
    {
        row_offset = (row_offset - ship->size) + 1;
    }

    if (row_delta < 0)
    {
        new_row = (ship->row + row_delta + row_offset) % row_offset;
    }
    else
    {
        new_row = (ship->row + row_delta) % row_offset;
    }

    if (column_delta < 0)
    {
        new_column = (ship->column + column_delta + column_offset) % column_offset;
    }
    else
    {
        new_column = (ship->column + column_delta) % column_offset;
    }

    erase_little_ship(ship);
    ship->row = new_row;
    ship->column = new_column;
    draw_little_ship(ship);
}

void draw_battleship_selector(int row, int column)
{
    int selector_size = 11; // Offset to make the selector slightly smaller than the grid cell
    int x = 115 + (column * 20);
    int y = 115 + (row * 20);
    lcd_solid_rectangle(DEFAULT_COLOR, x, y, selector_size, selector_size);
}

void erase_battleship_selector(int row, int column)
{
    int selector_size = 11; // Offset to make the selector slightly smaller than the grid cell
    int x = 115 + (column * 20);
    int y = 115 + (row * 20);
    lcd_solid_rectangle(GAMEBOARD_BLACK, x, y, selector_size, selector_size);
}

void move_battleship_selector(int row_delta, int column_delta)
{
    int old_row = selected_grid_row;
    int old_column = selected_grid_column;
    int new_row;
    int new_column;

    if (row_delta < 0)
    {
        new_row = (selected_grid_row + row_delta + 10) % 10;
    }
    else
    {
        new_row = (selected_grid_row + row_delta) % 10;
    }

    if (column_delta < 0)
    {
        new_column = (selected_grid_column + column_delta + 10) % 10;
    }
    else
    {
        new_column = (selected_grid_column + column_delta) % 10;
    }

    erase_battleship_selector(old_row, old_column);
    draw_battleship_selector(new_row, new_column);
    selected_grid_row = new_row;
    selected_grid_column = new_column;
    return;
}

void main_grid(void)
{
    int j = 110;
    int l = 200;
    for (int i = 110; i < 320; i += 20)
    {
        lcd_solid_rectangle(DEFAULT_COLOR, i, j, 1, l);
        lcd_solid_rectangle(DEFAULT_COLOR, j, i, l, 1);
    }

    char top[2];
    char c = 'A';

    for (int k = 24; k < 63; k += 4)
    {
        int foo = sprintf(top, "%c", c);
        lcd_putstr(k, 10, top);
        c++;
    }

    char side[2];
    int i = 1;
    for (int m = 12; m < 31; m += 2)
    {
        int foo = sprintf(side, "%d", i);
        if (i < 10)
        {
            lcd_putstr(20, m, side);
        }
        else
        {
            lcd_putstr(19, m, side);
        }
        i++;
    }
}

void main_panel(void)
{
    int left_column = 21;
    int top_row = 0;
    int menu_count = 4;
    struct MenuItem menu[menu_count];
    strcpy(menu[0].key, "F1");
    strcpy(menu[0].description, "Exit to UF2 Loader");
    strcpy(menu[1].key, "F4");
    strcpy(menu[1].description, "Take Screenshot");
    strcpy(menu[2].key, "F5");
    strcpy(menu[2].description, "Exit to BOOTSEL");
    strcpy(menu[3].key, "Enter");
    strcpy(menu[3].description, "Select Grid Point/Fire");

    lcd_set_bold(true);
    lcd_set_underscore(true);
    lcd_putstr(left_column, top_row, "B A T T L E S H I P");
    lcd_set_underscore(false);

    int row = top_row + 2;

    for (int i = 0; i < menu_count; i++)
    {
        lcd_set_foreground(FKEY_COLOR);
        lcd_putstr(left_column, row, menu[i].key);
        lcd_set_foreground(DEFAULT_COLOR);
        lcd_putstr(left_column + 6, row, menu[i].description);
        row++;
    }
}

void status_grid(void)
{
    int j = 100;
    int l = 81;
    for (int i = 0; i <= 80; i += 8)
    {
        lcd_solid_rectangle(DEFAULT_COLOR, i, j, 1, l); // vertical lines
    }
    for (int i = 100; i <= 180; i += 8)
    {
        lcd_solid_rectangle(DEFAULT_COLOR, 0, i, l, 1); // horizontal lines
    }

    // lcd_solid_rectangle(CARRIER_COLOR, 1, 1, 7, 7);
    // lcd_solid_rectangle(BATTLESHIP_COLOR, 17, 1, 7, 7);
    // lcd_solid_rectangle(CRUISER_COLOR, 9, 9, 7, 7);
    // lcd_solid_rectangle(SUBMARINE_COLOR, 1, 17, 7, 7);
    // lcd_solid_rectangle(DESTROYER_COLOR, 17, 17, 7, 7);
}

void status_panel(void)
{
    int row = 0;
    lcd_set_bold(true);
    lcd_set_underscore(true);
    char title[16];
    snprintf(title, sizeof(title), "%-5s%10s", "Ship", "Status");
    lcd_putstr(status_panel_column, row, title);
    lcd_set_underscore(false);
    row += 2;

    int ship_count = sizeof(player_ships) / sizeof(player_ships[0]);

    for (int i = 0; i < ship_count; i++)
    {
        char ship_string[16];
        snprintf(ship_string, sizeof(ship_string), "%-12s%d/%d", player_ships[i].name, player_ships[i].damage, player_ships[i].size);
        lcd_set_foreground(player_ships[i].color);
        lcd_putstr(status_panel_column, row, ship_string);
        row++;
    }

    lcd_set_foreground(DEFAULT_COLOR);
}

int draw_battleship_board()
{
    lcd_enable_cursor(false);
    lcd_set_font(&font_5x10);
    lcd_solid_rectangle(GAMEBOARD_BLACK, 0, 0, 320, 320);
    lcd_set_background(GAMEBOARD_BLACK);

    /*
        Create the grids needed to store
            - the opponent's ships
            - the opponent's shots
            - the player's ships
            - the player's shots
    */

    // Row10 *opponent_ship_grid = create_matrix(10);
    // Row10 *opponent_shot_grid = create_matrix(10);
    // Row10 *player_ship_grid = create_matrix(10);
    // Row10 *player_shot_grid = create_matrix(10);

    Ship *opponent_ship_grid[10][10];
    int *opponent_shot_grid[10][10];
    Ship *player_ship_grid[10][10];
    int *player_shot_grid[10][10];

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            opponent_ship_grid[i][j] = malloc(sizeof(Ship));
            opponent_ship_grid[i][j] = NULL;
            opponent_shot_grid[i][j] = malloc(sizeof(int));
            opponent_shot_grid[i][j] = 0;
            player_ship_grid[i][j] = malloc(sizeof(Ship));
            player_ship_grid[i][j] = NULL;
            player_shot_grid[i][j] = malloc(sizeof(int));
            player_shot_grid[i][j] = 0;
        }
    }

    init_ships(player_ships, 5);

    status_grid();
    main_grid();

    status_panel();
    main_panel();

    draw_battleship_selector(selected_grid_row, selected_grid_column);

    place_ship(&player_ships[0], 0, 0);

    int ship_index = 0;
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
            ship_index++;
            if (ship_index >= 5)
            {
                return 0;
            }
            else
            {
                place_ship(&player_ships[ship_index], 0, 0);
            }
            break;

        case 'r':
            erase_little_ship(&player_ships[ship_index]);
            if (player_ships[ship_index].orientation == HORIZONTAL)
            {
                player_ships[ship_index].orientation = VERTICAL;
            }
            else
            {
                player_ships[ship_index].orientation = HORIZONTAL;
            }
            place_ship(&player_ships[ship_index], 0, 0);
            break;
        case KEY_UP:
            place_ship(&player_ships[ship_index], -1, 0);
            break;

        case KEY_DOWN:
            place_ship(&player_ships[ship_index], 1, 0);
            break;

        case KEY_RIGHT:
            place_ship(&player_ships[ship_index], 0, 1);
            break;

        case KEY_LEFT:
            place_ship(&player_ships[ship_index], 0, -1);
            break;

        case KEY_F4:
            char saved[80];
            lcd_screenshot(PICO_PROGRAM_NAME, saved, sizeof saved);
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
