#include "field.h"
#include "tetromino.h"
#include "shared.h"
#include "../music/music.h"
#include <stdlib.h>  // rand()

uint8_t field[FIELD_HEIGHT][FIELD_WIDTH];
uint8_t powerups[FIELD_HEIGHT][FIELD_WIDTH]; // matrice powerup

extern volatile int currentNote;

int score = 0;
int highScore = 0;
int linesCleared = 0;
volatile uint8_t pauseFlag = 1;
volatile uint8_t gameOver = 0;
volatile uint8_t gameRunning = 0;

void initField(void){
	int i, j;
    for(i=0;i<FIELD_HEIGHT;i++){
        for(j=0;j<FIELD_WIDTH;j++){
            field[i][j]=0;
	          powerups[i][j]=NONE;
				}
		}
}

void clearField(void){
    initField();
    score=0;
    linesCleared=0;
}

uint8_t checkLineFull(int row){
	int i;
    for(i=0;i<FIELD_WIDTH;i++)
        if(!field[row][i]) return 0;
    return 1;
}


void checkPowerupInLine(int row) {
    int j;
    int clearBottomCount = 0;
    int attivato = 0; // <--- Variabile di supporto

    for (j = 0; j < FIELD_WIDTH; j++) {
        if (powerups[row][j] == CLEAR_BOTTOM) {
            clearBottomCount++;
            attivato = 1; // <--- Segnamo che abbiamo attivato qualcosa
        } else if (powerups[row][j] == SLOW_DOWN) {
            extern volatile int slowDownTimer;
            slowDownTimer = 300; 
            attivato = 1; // <--- Segnamo che abbiamo attivato qualcosa
        }
        powerups[row][j] = NONE; 
    }

    // Se abbiamo trovato almeno un powerup rosso, attiviamo l'effetto
    if (clearBottomCount > 0) {
        executeClearBottom(row, clearBottomCount);
    }

    // --- TRIGGER SUONO 5: ATTIVAZIONE ---
    if (attivato) {
    // L'attivazione vince su linea e spawn
    if (soundEffect == 0 || soundEffect == 1 || soundEffect == 2) {
        soundEffect = 5; 
    }
}
}

void removeFullLines(void) {
    int i, j, k;
    int linesThisMove = 0;
    static int nextPowerupAt = 5; 
    static int nextMalusAt = 10; 

    /* --- 1. CONTROLLO E RIMOZIONE LINEE PIENE --- */
    for (i = 0; i < FIELD_HEIGHT; i++) {
        if (checkLineFull(i)) {
            linesThisMove++;

            // Attiva eventuali powerup presenti in questa riga (CLEAR_BOTTOM o SLOW_DOWN)
            checkPowerupInLine(i); 

            // Shift del campo verso il basso (Sia blocchi che powerups)
            for (k = i; k > 0; k--) {
                for (j = 0; j < FIELD_WIDTH; j++) {
                    field[k][j] = field[k - 1][j];
                    powerups[k][j] = powerups[k - 1][j];
                }
            }
            // Svuota la riga 0 che è appena "scesa"
            for (j = 0; j < FIELD_WIDTH; j++) {
                field[0][j] = 0;
                powerups[0][j] = NONE;
            }
						
						i--;
        }
    }

    /* --- 2. AGGIORNAMENTO PUNTEGGIO E LINEE --- */
    if (linesThisMove > 0) {
			if (soundEffect == 0) { // Metti il suono linea SOLO se non c'è già un effetto (tipo powerup)
        soundEffect = 1;
      }
			 
        linesCleared += linesThisMove;
        
        // Punteggio standard (Specifica 9)
        if (linesThisMove == 1)      score += 100;
        else if (linesThisMove == 2) score += 200;
        else if (linesThisMove == 3) score += 300;
        else if (linesThisMove >= 4) score += 600;

        if (score > highScore) highScore = score;
    }

    /* --- 3. SPECIFICA 2: SPAWN POWERUP OGNI 5 LINEE --- */
    if (linesCleared >= nextPowerupAt) {
        spawnPowerup(); 
        nextPowerupAt += 5; //5
    }

    /* --- 4. SPECIFICA 3: RANDOM MALUS OGNI 10 LINEE --- */
    while (linesCleared >= nextMalusAt) {
			soundEffect = 6;
        // Controllo Lose Condition: se la riga 0 ha blocchi, lo shift verso l'alto causa Game Over
        for (j = 0; j < FIELD_WIDTH; j++) {
            if (field[0][j] != 0) {
							  
							  soundEffect = 4;
							
                gameOver = 1;
                pauseFlag = 1;
                LCD_Display_State(gameOver, pauseFlag);
								currentNote = 0;
                return; 
            }
        }

        // Shift di tutto il campo verso l'ALTO
        for (i = 0; i < FIELD_HEIGHT - 1; i++) {
            for (j = 0; j < FIELD_WIDTH; j++) {
                field[i][j] = field[i + 1][j];
                powerups[i][j] = powerups[i + 1][j];
            }
        }

        // Crea la riga di Malus in fondo (Riga 19) con 7 blocchi casuali
        for (j = 0; j < FIELD_WIDTH; j++) {
            field[FIELD_HEIGHT - 1][j] = 0;
            powerups[FIELD_HEIGHT - 1][j] = NONE;
        }

        int placed = 0;
        while (placed < 7) {
            int pos = rand() % 10;
            if (field[FIELD_HEIGHT - 1][pos] == 0) {
                field[FIELD_HEIGHT - 1][pos] = (rand() % 7) + 1;
                placed++;
            }
        }

        nextMalusAt += 10; 
    }
}
void executeClearBottom(int triggerRow, int multiplier) {
    int r, c, k;
    int occupiedBelow = 0;
    int linesToClear = 0;
    int linesActuallyCleared = 0;

    // 1. Conta quante righe sono occupate ESCLUSIVAMENTE sotto la riga del powerup
    for (r = triggerRow + 1; r < FIELD_HEIGHT; r++) {
        for (c = 0; c < FIELD_WIDTH; c++) {
            if (field[r][c] != 0) {
                occupiedBelow++;
                break; 
            }
        }
    }

    if (occupiedBelow == 0) return;

    // 2. Calcola quante righe eliminare (metà * moltiplicatore)
    linesToClear = (occupiedBelow / 2) * multiplier;
    if (linesToClear <= 0) linesToClear = 1;
    if (linesToClear > occupiedBelow) linesToClear = occupiedBelow;

    // 3. Eliminazione partendo dal fondo verso l'alto
    for (r = FIELD_HEIGHT - 1; r > triggerRow && linesActuallyCleared < linesToClear; r--) {
        int hasBlocks = 0;
        for (c = 0; c < FIELD_WIDTH; c++) {
            if (field[r][c] != 0) {
                hasBlocks = 1;
                break;
            }
        }

        if (hasBlocks) {
            linesActuallyCleared++;
            // Shift verso il basso
            for (k = r; k > 0; k--) {
                for (c = 0; c < FIELD_WIDTH; c++) {
                    field[k][c] = field[k - 1][c];
                    powerups[k][c] = powerups[k - 1][c];
                }
            }
            // Pulizia riga 0
            for (c = 0; c < FIELD_WIDTH; c++) {
                field[0][c] = 0;
                powerups[0][c] = NONE;
            }
            r++; // Ricontrolla la posizione dopo lo shift
        }
    }

    // 4. Punteggio a gruppi di 4 (Specifica 2)
    if (linesActuallyCleared > 0) {
        linesCleared += linesActuallyCleared;
        int temp = linesActuallyCleared;
        while (temp > 0) {
            if (temp >= 4) { score += 600; temp -= 4; }
            else { score += (temp * 100); temp = 0; }
        }
    }
}