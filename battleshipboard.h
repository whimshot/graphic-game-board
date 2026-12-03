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
    DESTROYER,
    SHIP_COUNT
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

typedef struct
{
    /* data */
    char name[16];
    int damage;
    int size;
    int row;
    int column;
    ShipOrientation orientation;
    ShipStatus status;
    ShipType type;
    uint16_t color;
} Ship;

struct MenuItem
{
    char key[8];
    char description[24];
};

// Define 'Row10' as an array of 10 integers
typedef int Row10[10];

// Now the function clearly returns a pointer to 'Row3'
Row10 *create_matrix(int rows);
Ship create_ship(ShipType type);
void main_grid(void);
void main_panel(void);
void status_grid(void);
void status_panel(void);
void draw_battleship_selector(int row, int column);
void erase_battleship_selector(int row, int column);
void move_battleship_selector(int row_delta, int column_delta);
int draw_big_ship(Ship *ship);
int draw_battleship_board();

#endif // BATTLESHIP_H