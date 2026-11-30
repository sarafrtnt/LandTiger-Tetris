#include "tetromino.h"
#include "field.h"
#include "shared.h"
#include "sprites.h"
#include "graphics.h"
#include <stdlib.h>

Tetromino current;
uint8_t currentSpawned = 0;
volatile uint8_t justSpawned = 1;


void spawnTetromino(void){
    current.shape = rand()%7;
    current.rotation = 0;
    current.y = 0;
    current.x = rand() % (FIELD_WIDTH - 4 + 1); // evita fuori griglia

    currentSpawned = 1;
    justSpawned = 1;
	
    if(checkCollision(current.x,current.y,current.rotation)){
        pauseFlag = 1;
        gameOver = 1;
        currentSpawned = 0;
			  LCD_Display_State(gameOver, pauseFlag);
        return;
    }
}

/*
uint8_t checkCollision(int x,int y,int rotation){
	int i, j;
    for(i=0;i<4;i++)
        for(j=0;j<4;j++)
            if(tetrominos[current.shape][rotation][i][j]){
                int fx=x+j;
                int fy=y+i;
                if(fx<0 || fx>=FIELD_WIDTH || fy<0 || fy>=FIELD_HEIGHT) return 1;
                if(field[fy][fx]) return 1;
            }
    return 0;
}
*/

uint8_t checkCollision(int x,int y,int rotation){
	int i, j;
    for(i=0;i<4;i++)
        for(j=0;j<4;j++)
            if(tetrominos[current.shape][rotation][i][j]){
                int fx=x+j;
                int fy=y+i;
							
							/* dentro la griglia: controlla occupazione */
                if(field[fy][fx]) return 1;
                /* X fuori griglia = collisione */
                if(fx < 0 || fx >= FIELD_WIDTH) return 1;

                /* sotto il fondo = collisione */
                if(fy >= FIELD_HEIGHT) return 1;
                
							/* SOPRA il top (fy < 0): NON è collisione, ignoralo */
                if(fy < 0) continue;

            }
    return 0;
}
void lockTetromino(void){
	int i, j;
    for(i=0;i<4;i++)
        for(j=0;j<4;j++)
            if(tetrominos[current.shape][current.rotation][i][j])
                field[current.y+i][current.x+j] = current.shape+1;
    score+=10;
    removeFullLines();
}


void moveTetrominoDown(void){
	if(checkCollision(current.x,current.y+1,current.rotation)){
		if(justSpawned){
			// pezzo appena spawnato non può muoversi ? game over
        pauseFlag = 1;
        gameOver = 1;
        currentSpawned = 0;
				LCD_Display_State(gameOver, pauseFlag);
		} else {
			   lockTetromino();
         spawnTetromino();
		}
		
	} else {
   		current.y++;
      justSpawned=0;
  }
}

void moveTetrominoLeft(void){
    if(!checkCollision(current.x-1,current.y,current.rotation))
        current.x--;
}

void moveTetrominoRight(void){
    if(!checkCollision(current.x+1,current.y,current.rotation))
        current.x++;
}

void rotateTetromino(void){
    int nextRot=(current.rotation+1)%4;
    if(!checkCollision(current.x,current.y,nextRot))
        current.rotation=nextRot;
}
