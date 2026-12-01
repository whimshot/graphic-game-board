#pragma once
#ifndef BATTLESHIP_H
#define BATTLESHIP_H

#include <stdint.h>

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
Row10 *create_matrix(int rows);
struct Ship create_ship(ShipType type, ShipOrientation orientation, int color, int size);
void main_grid(void);
void main_panel(void);
void status_grid(void);
void status_panel(void);
int draw_ship(int ship, int orientation, int row, int column);
int draw_battleship_board();

#endif // BATTLESHIP_H