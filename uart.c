#include "monitoring.h"

/* Transmit a single character through UART */
void uart_transmit(unsigned char data)
{
    while(TXSTAbits.TRMT==0);
    TXREG=data;
}

/* Transmit a complete string through UART */
void uart_print(const char *s)
{
    while(*s)
    {
        uart_transmit(*s);
        s++;
    }
}