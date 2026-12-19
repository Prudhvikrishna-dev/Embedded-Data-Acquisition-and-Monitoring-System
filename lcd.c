#include "monitoring.h"

/* Send a command to the LCD in 4-bit mode */
void lcd_command(unsigned char command)
{
    RS=0;

    LATD=(LATD&0xC3)|((command&0xF0)>>2);
    EN=1;
    EN=0;

    LATD=(LATD&0xC3)|((command&0x0F)<<2);
    EN=1;
    EN=0;

    __delay_ms(2);
}

/* Initialize the LCD in 4-bit, 2-line mode */
void lcd_initial()
{
    __delay_ms(15);

    RS=0;

    LATD=0x0C;
    EN=1;
    EN=0;
    __delay_ms(5);

    LATD=0x0C;
    EN=1;
    EN=0;
    __delay_ms(1);

    LATD=0x0C;
    EN=1;
    EN=0;

    LATD=0x08;
    EN=1;
    EN=0;

    lcd_command(0x28);
    lcd_command(0x0C);
    lcd_command(0x01);
    lcd_command(0x06);
}

/* Send a character to the LCD */
void lcd_write(unsigned char data)
{
    RS=1;

    LATD=(LATD&0xC3)|((data&0xF0)>>2);
    EN=1;
    EN=0;

    LATD=(LATD&0xC3)|((data&0x0F)<<2);
    EN=1;
    EN=0;

    __delay_ms(2);
}

/* Display a string on the LCD */
void lcd_print(const char *str)
{
    while(*str)
    {
        lcd_write(*str);
        str++;
    }
}