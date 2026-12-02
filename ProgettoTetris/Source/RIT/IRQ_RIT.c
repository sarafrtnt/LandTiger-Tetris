/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Descriptions:        RIT handler per musica ed effetti sonori
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "RIT.h"
#include "../led/led.h"
#include "../shared.h"
#include "../GLCD/GLCD.h"
#include "../music/music.h"
#include "../game/graphics.h"
#include "../game/field.h"
#include "../game/tetromino.h"

extern NOTE song[];
extern int songlength;
volatile int currentNote = 0;
static int ticks = 0;

#define UPTICKS 1   // velocità cambio note
void RIT_IRQHandler (void){
    // 1. Se una nota sta suonando, lasciala finire (Protegge Game Over e Malus)
    if (isNotePlaying()) {
        // Non fare nulla
    } 
    else {
        // 2. Gestione Effetti con le nuove durate udibili
        if (soundEffect != 0) {
            if (soundEffect == 1)      playNote((NOTE){c5, time_semiminima}); // LINEA
            else if (soundEffect == 2) playNote((NOTE){b4, time_semicroma});  // SPAWN (Acuto)
            else if (soundEffect == 4) playNote((NOTE){a2, time_semibreve}); // GAME OVER (Solenne)
            else if (soundEffect == 5) playNote((NOTE){e4, time_minima});    // POWERUP (Lungo)
            else if (soundEffect == 6) playNote((NOTE){a2, time_minima});    // MALUS (Grave)
            
            soundEffect = 0; 
        }
        // 3. Musica (Solo se gioco attivo)
        else if (!pauseFlag && !gameOver) {
            ticks++;
            if (ticks >= UPTICKS) {
                ticks = 0;
                playNote(song[currentNote++]);
                if (currentNote >= (songlength / sizeof(NOTE))) currentNote = 0;
            }
        }
        // 4. Se tutto è fermo, spegni
        else {
            disable_timer(1);
            disable_timer(2);
       }
    }

    ADC_start_conversion();
    reset_RIT();
    LPC_RIT->RICTRL |= 0x1;
}
/*
void RIT_IRQHandler (void){
    // 1. GESTIONE EFFETTI (Semplice, come all'inizio)
    if (soundEffect != 0) {
        if (soundEffect == 1)      playNote((NOTE){e3, time_semiminima});  // LINEA: Nota bassa e lunga (NON fischia)
        else if (soundEffect == 2) playNote((NOTE){a3, time_biscroma});    // SPAWN
        else if (soundEffect == 3) playNote((NOTE){c2, time_biscroma});    // HARD DROP (Quello che avevi nel Timer 0)
        else if (soundEffect == 4) playNote((NOTE){a1, time_semibreve});   // GAME OVER
        else if (soundEffect == 5) playNote((NOTE){e3, time_semiminima});  // ATTIVAZIONE POWERUP
        else if (soundEffect == 6) playNote((NOTE){g1, time_croma});       // MALUS
        
        soundEffect = 0; 
    }
    // 2. MUSICA (Senza troppi fronzoli)
    else if (!pauseFlag && !gameOver) {
        if (!isNotePlaying()) {
            ticks++;
            if (ticks >= UPTICKS) {
                ticks = 0;
                playNote(song[currentNote++]);
                if (currentNote >= (songlength / sizeof(NOTE))) {
                    currentNote = 0;
                }
            }
        }
    } 
    // 3. SE IN PAUSA O GAME OVER: Spegni e basta (come avevi prima)
    else {
        disable_timer(1);
        disable_timer(2);
    }
    
    ADC_start_conversion();
    reset_RIT();
    LPC_RIT->RICTRL |= 0x1;
}
*/
/*
void RIT_IRQHandler (void){
    // 1. PRIORITÀ ASSOLUTA: EFFETTI SONORI
    if (soundEffect != 0) {
        if (soundEffect == 1)      playNote((NOTE){c5, time_semiminima}); // LINEA (da semicroma a semiminima: più corposa)
        else if (soundEffect == 2) playNote((NOTE){e4, time_croma});      // SPAWN (da biscroma a croma: un "pop" più chiaro)
        else if (soundEffect == 4) playNote((NOTE){a1, time_semibreve}); // GAME OVER (resta semibreve, è già la più lunga)
        else if (soundEffect == 5) playNote((NOTE){g4, time_minima});    // ATTIVAZIONE (Nota lunga e solenne)
        else if (soundEffect == 6) playNote((NOTE){c2, time_semiminima}); // MALUS (Un colpo basso ben udibile)
        
        soundEffect = 0; 
    }
    // 2. MUSICA (Eseguita solo se il gioco è attivo)
    else if (!pauseFlag && !gameOver) {
        if (!isNotePlaying()) {
            ticks++;
            if (ticks >= UPTICKS) {
                ticks = 0;
                playNote(song[currentNote++]);
                if (currentNote >= (songlength / sizeof(NOTE))) {
                    currentNote = 0;
                }
            }
        }
    } 
    // 3. PROTEZIONE AUDIO: Fondamentale per il GameOver
    else {
        // Se una nota sta ancora suonando (es. il rintocco del GameOver),
        // NON spegnere i timer finché isNotePlaying non diventa FALSE.
        if (!isNotePlaying()) {
            disable_timer(1);
            disable_timer(2);
        }
    }
    
    ADC_start_conversion();
    reset_RIT();
    LPC_RIT->RICTRL |= 0x1;
}*/
/******************************************************************************
** End Of File
******************************************************************************/