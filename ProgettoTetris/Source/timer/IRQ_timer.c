#include "LPC17xx.h"
#include "timer.h"
#include "shared.h"
#include "../game/tetromino.h"
#include "../game/field.h"
#include "../game/graphics.h"
#include "../music/music.h"
#include "../adc/adc.h"

extern volatile int currentNote;
#define DEBOUNCE_TICKS   2      // 2 * 50ms = 100ms
volatile int down_0;
volatile int down_1;
volatile int down_2;

// --- AGGIUNTA PER POWERUP SLOW DOWN ---
volatile int slowDownTimer = 0;

static uint8_t key1_cnt = 0;
static uint8_t key2_cnt = 0;
static uint8_t key2_wait_release = 0;
static uint8_t key1_wait_release = 0;

volatile uint8_t nextInput = 0;

// caduta pezzo
volatile uint8_t drop_cnt = 0;
volatile uint8_t softDropCounter = 0;

// Rendering
static uint8_t needRender = 0;

// velocità dinamica
static uint8_t drop_ticks_dynamic = 20;
static uint8_t soft_drop_ticks_dynamic = 10;

// adc
extern volatile uint8_t gameSpeed;
extern volatile uint8_t audioVolume;

// Sinusoidale DAC per Timer1
uint16_t SinTable[45] =
{
    410, 467, 523, 576, 627, 673, 714, 749, 778,
    799, 813, 819, 817, 807, 789, 764, 732, 694,
    650, 602, 550, 495, 438, 381, 324, 270, 217,
    169, 125, 87 , 55 , 30 , 12 , 2  , 0  , 6  ,
    20 , 41 , 70 , 105, 146, 193, 243, 297, 353
};

void TIMER0_IRQHandler(void) {

    
    if (!(LPC_TIM0->IR & 1)) return;
    LPC_TIM0->IR = 1;   // clear interrupt subito
     // KEY1: attesa rilascio (GPIO P2.11) 
    if (key1_wait_release) {
        if ((LPC_GPIO2->FIOPIN & (1 << 11)) != 0) {   // rilasciato

            key1_wait_release = 0;

            // rimetti EINT1
            LPC_PINCON->PINSEL4 |= (1 << 22);

            // clear + enable IRQ
            LPC_SC->EXTINT = (1 << 1);
            NVIC_ClearPendingIRQ(EINT1_IRQn);
            NVIC_EnableIRQ(EINT1_IRQn);
        }
    }

      if (down_1 && !key1_wait_release) {
          if (++key1_cnt >= DEBOUNCE_TICKS) {
              down_1 = 0;
						  key1_cnt = 0;
              key1_wait_release = 1;   // ora aspetta rilascio
              

              // AZIONE KEY1 
              if (gameOver) {
								  init_random_seed();  // <--- RANDOM SEED AL RESTART
                  clearField(); // è una initField() + reset punteggio corrente e linee
                  spawnTetromino();
                  pauseFlag = 0;
                  gameOver = 0;
								  currentNote = 0;  // riparte musica
								  
              }
              else if (pauseFlag) {
                init_random_seed();  // <--- RANDOM SEED ALLO START
                if (!currentSpawned) spawnTetromino();
                pauseFlag = 0;
             }          
              else {
                    pauseFlag = 1;
              }
              LCD_Display_State(gameOver, pauseFlag);
              return;
         }
     }
      // KEY2: aspetta rilascio (GPIO P2.12) 
    if (key2_wait_release) {
        if ((LPC_GPIO2->FIOPIN & (1 << 12)) != 0) {   // rilasciato
            key2_wait_release = 0;

            // rimetti P2.12 come EINT2
            LPC_PINCON->PINSEL4 |= (1 << 24);

            // clear pending + enable
            LPC_SC->EXTINT = (1 << 2);
            NVIC_ClearPendingIRQ(EINT2_IRQn);
            NVIC_EnableIRQ(EINT2_IRQn);
        }
    }
     // KEY2 : HARD DROP (debounce + one-shot) 
    if (down_2 && !key2_wait_release) {
        if (++key2_cnt >= DEBOUNCE_TICKS) {

            // consuma il press
            down_2 = 0;
            key2_cnt = 0;
            key2_wait_release = 1;

            // se in pausa/gameover non fare drop
            if (pauseFlag || gameOver || !currentSpawned) return;

            // HARD DROP: eseguilo UNA SOLA VOLTA
            while (!checkCollision(current.x, current.y + 1, current.rotation))
                current.y++;
           
            lockTetromino();
            spawnTetromino();

            // reset contatori per evitare “secondo step” nello stesso tick
            drop_cnt = 0;
            softDropCounter = 0;
            nextInput = 0;

            tetris_render();
            return;
        }
    }

    // POLLING JOYSTICK 
    static int j_left=0, j_right=0, j_down=0, j_up=0;

    if (j_left == 0 && j_right == 0 && j_down == 0 && j_up == 0)
        nextInput = 0;

    // DOWN
    if ((LPC_GPIO1->FIOPIN & (1<<26)) == 0) {
        if (j_down == 0) nextInput = 1;
        j_down++;
    } else j_down = 0;

    // LEFT
    if ((LPC_GPIO1->FIOPIN & (1<<27)) == 0) {
        if (j_left == 0) nextInput = 2;
        j_left++;
    } else j_left = 0;

    // RIGHT
    if ((LPC_GPIO1->FIOPIN & (1<<28)) == 0) {
        if (j_right == 0) nextInput = 4;
        j_right++;
    } else j_right = 0;

    // UP
    if ((LPC_GPIO1->FIOPIN & (1<<29)) == 0) {
        if (j_up == 0) nextInput = 3;
        j_up++;
    } else j_up = 0;
   if (pauseFlag || gameOver || !currentSpawned) return;

    // calcolo velocità da ADC
    int v = gameSpeed;
		// Gestione Powerup Slow Down (15 secondi = 300 tick da 50ms)
    if (slowDownTimer > 0) {
        slowDownTimer--;
        v = 1; // Forza velocità a 1 square/sec (Spec 2)
    }
    if (v < 1) v = 1; if (v > 5) v = 5;
    drop_ticks_dynamic = 20 / v;
    if (drop_ticks_dynamic < 1) drop_ticks_dynamic = 1;
    soft_drop_ticks_dynamic = drop_ticks_dynamic / 2;
    if (soft_drop_ticks_dynamic < 1) soft_drop_ticks_dynamic = 1;

    int softDropPressed = (nextInput == 1); // DOWN

    // CADUTA PEZZO
    if (softDropPressed) {
        if (++softDropCounter >= soft_drop_ticks_dynamic) {
            moveTetrominoDown();
            softDropCounter = 0;
            needRender = 1;
        }
    } else {
        softDropCounter = 0;
        if (++drop_cnt >= drop_ticks_dynamic) {
            moveTetrominoDown();
            drop_cnt = 0;
            needRender = 1;
        }
    }

    // INPUT (LEFT/RIGHT/UP)
    if (nextInput && nextInput != 1) {
        processInput();
        nextInput = 0;
        needRender = 1;
    }

    if (needRender) {
        tetris_render();
        needRender = 0;
    }
}

void TIMER1_IRQHandler(void)
{
    // Verifica quale match ha generato l'interrupt
    if (LPC_TIM1->IR & 1) // MR0
    { 
        static int sineticks = 0;
        static int currentValue;
        
        // Output DAC sinusoidale
        currentValue = SinTable[sineticks] * (audioVolume / 7.0);
        currentValue -= 410;
        currentValue /= 1;
        currentValue += 410;
			  
			  
        LPC_DAC->DACR = currentValue << 6;

        sineticks++;
        if (sineticks >= 45) sineticks = 0;

        LPC_TIM1->IR = 1; // clear interrupt flag MR0
    }
    else 
    {
        // Altri MR1-MR3, se vuoi aggiungere effetti extra
        if (LPC_TIM1->IR & 2) LPC_TIM1->IR = 2;
        if (LPC_TIM1->IR & 4) LPC_TIM1->IR = 4;
        if (LPC_TIM1->IR & 8) LPC_TIM1->IR = 8;
    }
}


void TIMER2_IRQHandler(void)
{
    if (LPC_TIM2->IR & 1) // MR0: fine durata nota
    {
        // stop nota
        disable_timer(1);   // ferma Timer1 (DAC)
        disable_timer(2);   // ferma Timer2 stessa
        LPC_TIM2->IR = 1;   // clear interrupt
    }
}



