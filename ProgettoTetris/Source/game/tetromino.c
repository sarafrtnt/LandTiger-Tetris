#include "tetromino.h"
#include "field.h"
#include "shared.h"
#include "sprites.h"
#include "graphics.h"
#include "music/music.h"
#include "RIT/RIT.h"
#include <stdlib.h>

Tetromino current;
uint8_t currentSpawned = 0;
volatile uint8_t justSpawned = 1;
extern volatile int currentNote;

void spawnTetromino(void){
    current.shape = rand()%7;
    current.rotation = 0;
    current.y = 0;
    current.x = rand() % (FIELD_WIDTH - 4 + 1); // evita fuori griglia

    currentSpawned = 1;
    justSpawned = 1;
	
    if(checkCollision(current.x,current.y,current.rotation)){
			  soundEffect = 4;
			  
        pauseFlag = 1;
        gameOver = 1;
        currentSpawned = 0;
				
			  LCD_Display_State(gameOver, pauseFlag);
				
        return;
    }
}
void spawnPowerup(void) {
    int r, c, attempts = 0;
    
    while (attempts < 100) {
        r = rand() % FIELD_HEIGHT;
        c = rand() % FIELD_WIDTH;

        // 1. Deve esserci un blocco e la cella deve essere libera
        if (field[r][c] != 0 && powerups[r][c] == NONE) {
            
            // 2. Controlliamo se nella riga c'è già un power-up
            int hasPowerupInRow = 0;
            int j;
            for(j = 0; j < FIELD_WIDTH; j++) {
                if(powerups[r][j] != NONE) {
                    hasPowerupInRow = 1;
                    break;
                }
            }

            if(!hasPowerupInRow) {
                // Riga vuota: 50% Rosso, 50% Blu
                powerups[r][c] = (rand() % 2 == 0) ? CLEAR_BOTTOM : SLOW_DOWN;
            } else {
                // C'è già qualcosa: metti sempre un ROSSO per permettere l'effetto raddoppio
                // (Evitiamo di mettere due Blu che non servirebbero a nulla)
                powerups[r][c] = CLEAR_BOTTOM;
            }
						soundEffect = 2; // qui il powerup è stato piazzato 
            return;
        }
        attempts++;
    }
}


uint8_t checkCollision(int x, int y, int rotation) {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (tetrominos[current.shape][rotation][i][j]) {

                int fx = x + j;
                int fy = y + i;

                // fuori orizzontale
                if (fx < 0 || fx >= FIELD_WIDTH)
                    return 1;

                // sotto il fondo
                if (fy >= FIELD_HEIGHT)
                    return 1;

                // SOPRA il campo ? ignora
                if (fy < 0)
                    continue;

                // SOLO ORA controllo occupazione
                if (field[fy][fx])
                    return 1;
            }
        }
    }
    return 0;
}

void lockTetromino(void){
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (tetrominos[current.shape][current.rotation][i][j]) {
                int fy = current.y + i;
                int fx = current.x + j;

                if (fy >= 0 && fy < FIELD_HEIGHT &&
                    fx >= 0 && fx < FIELD_WIDTH) {

                    field[fy][fx] = current.shape + 1;
                }
            }
        }
    }
    score += 10;
    removeFullLines();
}


void moveTetrominoDown(void){

    if (checkCollision(current.x, current.y + 1, current.rotation)) {

        if (justSpawned) {
					  soundEffect = 4;
					  
            pauseFlag = 1;
            gameOver = 1;
            currentSpawned = 0;
            LCD_Display_State(gameOver, pauseFlag);
						 currentNote = 0;
            return;
        }

        lockTetromino();
        spawnTetromino();
    }
    else {
        current.y++;
        justSpawned = 0;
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
