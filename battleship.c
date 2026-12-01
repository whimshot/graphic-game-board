#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#include "pico/stdlib.h"
#include "pico/bootrom.h"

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

// Screenshot support is only available on RP2350 builds.
#if PICO_RP2350
#include "lcdshot.h"
#endif

// volatile bool user_interrupt = false;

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

typedef enum
{
    NOBOAT,
    CARRIER,
    BATTLESHIP,
    CRUISER,
    SUBMARINE,
    DESTROYER
} ShipType;

typedef enum
{
    VERTICAL,
    HORIZONTAL
} ShipOrientation;

typedef enum
{
    AFLOAT,
    SUNK
} ShipStatus;

struct Ship
{
    /* data */
    char name[16];
    int damage;
    int size;
    ShipOrientation orientation;
    ShipStatus status;
    ShipType type;
    uint16_t color;
};

struct MenuItem
{
    char key[8];
    char description[24];
};

// Define 'Row10' as an array of 10 integers
typedef int Row10[10];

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
                matrix[i][j] = NOBOAT;
            }
        }
    }
    return matrix;
}

struct Ship create_ship(ShipType type, ShipOrientation orientation, int color, int size)
{
    struct Ship s;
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
    s.damage = 0;
    s.orientation = VERTICAL;
    s.status = AFLOAT;

    return s;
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

    lcd_solid_rectangle(CARRIER_COLOR, 111, 111, 19, 19);
    lcd_solid_rectangle(BATTLESHIP_COLOR, 151, 111, 19, 19);
    lcd_solid_rectangle(CRUISER_COLOR, 131, 131, 19, 19);
    lcd_solid_rectangle(SUBMARINE_COLOR, 111, 151, 19, 19);
    lcd_solid_rectangle(DESTROYER_COLOR, 151, 151, 19, 19);
}

void main_panel(void)
{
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
    lcd_putstr(24, 1, "BATTLESHIP");
    lcd_set_underscore(false);

    int row = 3;

    for (int i = 0; i < menu_count; i++)
    {
        lcd_set_foreground(FKEY_COLOR);
        lcd_putstr(24, row, menu[i].key);
        lcd_set_foreground(DEFAULT_COLOR);
        lcd_putstr(30, row, menu[i].description);
        row++;
    }
}

void status_grid(void)
{
    int j = 0;
    int l = 81;
    for (int i = 0; i <= 80; i += 8)
    {
        lcd_solid_rectangle(DEFAULT_COLOR, i, j, 1, l);
        lcd_solid_rectangle(DEFAULT_COLOR, j, i, l, 1);
    }

    lcd_solid_rectangle(CARRIER_COLOR, 1, 1, 7, 7);
    lcd_solid_rectangle(BATTLESHIP_COLOR, 17, 1, 7, 7);
    lcd_solid_rectangle(CRUISER_COLOR, 9, 9, 7, 7);
    lcd_solid_rectangle(SUBMARINE_COLOR, 1, 17, 7, 7);
    lcd_solid_rectangle(DESTROYER_COLOR, 17, 17, 7, 7);
}

void status_panel(void)
{
    int row = status_panel_row;
    lcd_set_bold(true);
    lcd_set_underscore(true);
    lcd_putstr(status_panel_column, row, "Status");
    lcd_set_underscore(false);
    row += 2;

    lcd_set_foreground(CARRIER_COLOR);
    char carrier[16];
    snprintf(carrier, sizeof(carrier), "Carrier     %d/%d", 0, 5);
    lcd_putstr(status_panel_column, row, carrier);
    row++; // increment to move to next row
    lcd_set_foreground(BATTLESHIP_COLOR);
    char battleship[16];
    snprintf(battleship, sizeof(battleship), "Battleship  %d/%d", 0, 4);
    lcd_putstr(status_panel_column, row, battleship);
    row++; // increment to move to next row
    lcd_set_foreground(CRUISER_COLOR);
    char cruiser[16];
    snprintf(cruiser, sizeof(cruiser), "Cruiser     %d/%d", 0, 3);
    lcd_putstr(status_panel_column, row, cruiser);
    row++; // increment to move to next row
    lcd_set_foreground(SUBMARINE_COLOR);
    char submarine[16];
    snprintf(submarine, sizeof(submarine), "Submarine   %d/%d", 0, 3);
    lcd_putstr(status_panel_column, row, submarine);
    row++; // increment to move to next row
    lcd_set_foreground(DESTROYER_COLOR);
    char destroyer[16];
    snprintf(destroyer, sizeof(destroyer), "Destroyer   %d/%d", 0, 2);
    lcd_putstr(status_panel_column, row, destroyer);
    lcd_set_foreground(DEFAULT_COLOR);
}

int draw_ship(int ship, int orientation, int row, int column)
{
}

// int main()
// {
//     /*
//         Setup the Pico, PicoCalc, screen, and keyboard
//     */
//     stdio_init_all();
//     picocalc_init();

//     sb_write_keyboard_backlight(255);
//     sb_write_lcd_backlight(255);

//     lcd_enable_cursor(false);
//     lcd_set_font(&font_5x10);

//     /*
//         Create the grids needed to store
//             - the opponent's ships
//             - the opponent's shots
//             - the player's ships
//             - the player's shots
//     */

//     Row10 *opponent_ships = create_matrix(10);
//     Row10 *opponent_shots = create_matrix(10);
//     Row10 *player_ships = create_matrix(10);
//     Row10 *player_shots = create_matrix(10);

//     status_grid();
//     main_grid();

//     status_panel();
//     main_panel();

//     while (true)
//     {
//         uint8_t key = (uint8_t)keyboard_get_key(); // Wait for and read the next key press
//         switch (key)
//         {
//         case KEY_F1:
//             picocalc_shell_exit();
//             break;
//         case KEY_F4:
//             char saved[80];
//             lcd_screenshot(PICO_PROGRAM_NAME, saved, sizeof saved);
//             break;
//         case KEY_F5:
//             reset_usb_boot(0, 0);
//             break;
//         }
//     }
// }
