#include "LPC17xx.h"
#include "adc.h"

/*----------------------------------------------------------------------------
  Function that initializes ADC
 *----------------------------------------------------------------------------*/
void ADC_init (void) {

  LPC_PINCON->PINSEL3 |=  (3UL<<30);      /* P1.31 is AD0.5                     */

  LPC_SC->PCONP       |=  (1<<12);      /* Enable power to ADC block          */

  LPC_ADC->ADCR        =  (1<< 5) |     /* select AD0.5 pin                   */
                          (4<< 8) |     /* ADC clock is 25MHz/5               */
                          (1<<21);      /* enable ADC                         */ 

  LPC_ADC->ADINTEN     =  (1<< 8);      /* global enable interrupt            */

  NVIC_EnableIRQ(ADC_IRQn);             /* enable ADC Interrupt               */
	NVIC_SetPriority(ADC_IRQn, 3);        // Potenziometro
}

void ADC_start_conversion (void) {
	LPC_ADC->ADCR |=  (1<<24);            /* Start A/D Conversion 				*/
}


void init_random_seed(void) {
    // Piccola attesa per permettere almeno una conversione ADC
    // Serve perché subito dopo leggiamo AD_current, e vogliamo un valore “maturo”
	  // (l'ADC ha bisogno di un po’ di tempo per fare una conversione corretta.)
    volatile int i;
    for (i = 0; i < 100000; i++);  // ciclo vuoto di attesa (tempo per un ADC)

    // Generazione del seme pseudo-casuale combinando più sorgenti di entropia
    uint32_t seed =
        AD_current ^           // Valore corrente dell'ADC (rumore analogico)
        (AD_current << 4) ^        // Volume shiftato: aggiunge variabilità basata su input utente
        LPC_TIM0->TC ^         // Contatore corrente di Timer0: varia con il tempo di esecuzione
        LPC_GPIO1->FIOPIN;     // Stato corrente dei pin GPIO1: varia con l'ambiente e input esterni

    srand(seed);  // Inizializza il generatore pseudo-casuale standard con il seme calcolato
}
