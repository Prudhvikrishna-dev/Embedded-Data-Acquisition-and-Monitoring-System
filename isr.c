#include "monitoring.h"

extern volatile int overflow;
extern volatile int status_flag;

/* Timer1 interrupt service routine */
void __interrupt()isr()
{
    if(PIR1bits.TMR1IF)
    {
        /* Count Timer1 overflows and reload the timer */
        overflow++;
        TMR1H=0x3C;
        TMR1L=0xB0;

        /* Generate a sampling flag after five overflows */
        if(overflow==5)
        {
            status_flag=1;
            overflow=0;
        }

        PIR1bits.TMR1IF=0;
    }
}