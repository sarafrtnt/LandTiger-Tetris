/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_adc.c
** Last modified Date:  20184-12-30
** Last Version:        V1.00
** Descriptions:        functions to manage A/D interrupts
** Correlated files:    adc.h
**--------------------------------------------------------------------------------------------------------       
*********************************************************************************************************/

#include "LPC17xx.h"
#include "adc.h"
#include "../led/led.h"

/*----------------------------------------------------------------------------
  A/D IRQ: Executed when A/D Conversion is ready (signal from ADC peripheral)
 *----------------------------------------------------------------------------*/

unsigned short AD_current;   
unsigned short AD_last = 0xFF;     

volatile uint8_t gameSpeed;    // 1..5 squares/sec
volatile uint8_t audioVolume;  // 0..7 DAC volume

void ADC_IRQHandler(void) {
  	
  AD_current = ((LPC_ADC->ADGDR>>4) & 0xFFF);/* Read Conversion Result             */
  if(AD_current != AD_last){
		/* i valori vanno da 0x000 a 0xFFF */
		
		// VELOCITÀ GIOCO: 1..5
    gameSpeed = 1 + (AD_current * 4) / 0xFFF;
    if (gameSpeed > 5) gameSpeed = 5;
		
		// VOLUME AUDIO: 0..7
    audioVolume = (AD_current * 7) / 0xFFF;
		
		AD_last = AD_current;
  }	
}