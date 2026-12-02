#include "../music/music.h"

NOTE song[] = 
{
 // Parte 1
    {e4, time_semiminima}, {b3, time_croma}, {c4, time_croma}, {d4, time_semiminima}, {c4, time_croma}, {b3, time_croma},
    {a3, time_semiminima}, {a3, time_croma}, {c4, time_croma}, {e4, time_semiminima}, {d4, time_croma}, {c4, time_croma},
    {b3, time_semiminima}, {b3, time_croma}, {c4, time_croma}, {d4, time_semiminima}, {e4, time_semiminima},
    {c4, time_semiminima}, {a3, time_semiminima}, {a3, time_semiminima}, {nop, time_semiminima},

    // Parte 2
    {d4, time_semiminima}, {f4, time_croma}, {a4, time_semiminima}, {g4, time_croma}, {f4, time_croma},
    {e4, time_semiminima}, {c4, time_croma}, {e4, time_semiminima}, {d4, time_croma}, {c4, time_croma},
    {b3, time_semiminima}, {b3, time_croma}, {c4, time_croma}, {d4, time_semiminima}, {e4, time_semiminima},
    {c4, time_semiminima}, {a3, time_semiminima}, {a3, time_semiminima}, {nop, time_semiminima}
};

int songlength = sizeof(song);
extern volatile int sfx_to_play; // 0=nulla, 1=linea, 2=powerup, 3=drop, 4=gameover