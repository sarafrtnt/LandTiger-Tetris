
#include "music.h"

#include "../timer/timer.h"

volatile int soundEffect = 0;
void playNote(NOTE note)
{
	if(note.freq != nop)
	{
		reset_timer(1);
		init_timer(1, 0, 0, 3, FREQUENCY_SCALER*note.freq);
		enable_timer(1);
	}
	reset_timer(2);
	init_timer(2, 0, 0, 3, note.duration);
	enable_timer(2);
}

BOOL isNotePlaying(void)
{
	return ((LPC_TIM1->TCR != 0) || (LPC_TIM2->TCR != 0));
}
