/*----------------------------------------------------------------------------
 * Name:    sample.c
 * Purpose: to control led through EINT buttons and manage the bouncing effect
 *        	- key1 switches on the led at the left of the current led on, 
 *					- it implements a circular led effect. 	
  * Note(s): this version supports the LANDTIGER Emulator
 * Author: 	Paolo BERNARDI - PoliTO - last modified 15/12/2020
 *----------------------------------------------------------------------------
 *
 * This software is supplied "AS IS" without warranties of any kind.
 *
 * Copyright (c) 2017 Politecnico di Torino. All rights reserved.
 *----------------------------------------------------------------------------*/
                  
#include <stdio.h>
#include <stdlib.h>
#include "LPC17xx.h"                    /* LPC17xx definitions                */
//#include "led/led.h"
#include "button_EXINT/button.h"
#include "RIT/RIT.h"
#include "timer/timer.h"
#include "GLCD/GLCD.h" 
#include "joystick/joystick.h"
#include "../shared.h"
#include "game/field.h"
#include "game/tetromino.h"
#include "game/graphics.h"
#include "game/sprites.h"
#include "adc/adc.h"


#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif
/*----------------------------------------------------------------------------
  Main Program
 *----------------------------------------------------------------------------*/
int main (void) {
	


	SystemInit();

  LED_init();	
  // Inizializzazioni 
  LCD_Initialization();
  initField();
	LCD_Init_Tetris();
	
	BUTTON_init();
	joystick_init();
	
	
	ADC_init();               
 

  pauseFlag = 1;       // start in pausa
	gameOver = 0;
	init_RIT(0x004C4B40);									/* RIT Initialization 50 msec       */
	enable_RIT();													/* enable RIT to count 50ms				 */	
	
	LPC_PINCON->PINSEL1 |= (1<<21);
	LPC_PINCON->PINSEL1 &= ~(1<<20);
	LPC_GPIO0->FIODIR |= (1<<26);
	
	
	
  //Timer0: tick 50ms 
	// Clock del periferico: PCLK = 25 MHz
  // Prescaler = 2499
  // il timer incrementa di 1 ogni (Prescaler+1) cicli PCLK
  // 1 tick timer = ((2499 + 1)/25.000.000 = 2500/25.000.000 s = 0,1 ms
  uint32_t prescaler = 2499; // +1 incluso nel calcolo, quindi timer tick = 1 ms
  // Il contatore parte da 0, quindi: Match register MR0 = 499 vale a dire 500 tick totali
	// interrupt scatta quando il timer raggiunge MR0
  //  tempo interrupt = 500 tick × 0,1 ms/tick = 50 ms
  uint32_t match = 499;  // MR0 = 499 --> interrupt ogni 50 ms    
  init_timer(0, prescaler, 0, 3, match); // MR0, interrupt on match
  enable_timer(0);
	
	LPC_SC -> PCONP |= (1 << 22);  // TURN ON TIMER 2
	LPC_SC -> PCONP |= (1 << 23);  // TURN ON TIMER 3	

	
	LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
	LPC_SC->PCON &= ~(0x2);						
		
  while (1) {                           /* Loop forever                       */	
		__ASM("wfi");
		
  }

}

