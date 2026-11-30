#include "shared.h"
#include "tetromino.h"
#include "../RIT/RIT.h" 

void processInput(void) {
    switch(nextInput) {
        case 1: moveTetrominoDown(); break;
        case 2: moveTetrominoLeft(); break;
        case 3: rotateTetromino(); break;
        case 4: moveTetrominoRight(); break;
    }
    nextInput = 0;  // resetta il flag
}
