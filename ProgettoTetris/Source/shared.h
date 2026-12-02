#ifndef SHARED_H
#define SHARED_H

#include <stdint.h>

// FIELD DIMENSIONS 
#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20
#define BLOCK_SIZE 14
#define ROWS FIELD_HEIGHT
#define COLS FIELD_WIDTH
#define FIELD_X_OFF 10
#define FIELD_Y_OFF 10

// GAME VARIABLES 
extern uint8_t field[FIELD_HEIGHT][FIELD_WIDTH];
extern uint8_t powerups[FIELD_HEIGHT][FIELD_WIDTH]; // matrice powerup
extern int score;
extern int highScore;
extern int linesCleared;

extern volatile uint8_t pauseFlag;
extern volatile uint8_t gameOver;
extern volatile uint8_t nextInput;

extern volatile int soundEffect; // 0=nulla, 1=linea, 2=powerup, 3=drop, 4=gameover

// CURRENT PIECE STRUCT 
typedef struct {
    int x;
    int y;
    int shape;
    int rotation;
} Tetromino;

// Powerup types
typedef enum {
    NONE = 0,
    CLEAR_BOTTOM,
    SLOW_DOWN
} PowerupType;

extern Tetromino current;

#endif
