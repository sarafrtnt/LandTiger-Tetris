#ifndef TETROMINO_H 
#define TETROMINO_H 

#include <stdint.h> 
#include "shared.h" 

//extern volatile uint8_t hardDropUsed;
extern volatile uint8_t justSpawned; 
extern uint8_t currentSpawned;

void spawnTetromino(void); 
void spawnPowerup(void);
void moveTetrominoDown(void); 
void moveTetrominoLeft(void); 
void moveTetrominoRight(void); 
void rotateTetromino(void); 
uint8_t checkCollision(int x,int y,int rotation); 
void lockTetromino(void); 

#endif
