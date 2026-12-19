
#include "monitoring.h"

/* Global flags shared between main and ISR */
volatile int status_flag=0;
volatile int overflow=0;

void init_config(void)
{
    /* ADC configuration */
    TRISAbits.TRISA0=1;

    ADCON1bits.PCFG=0b1110;
    ADCON1bits.VCFG1=0;
    ADCON1bits.VCFG0=0;

    ADCON0bits.CHS=0b0000;
    ADCON0bits.ADON=1;

    ADCON2bits.ADFM=1;
    ADCON2bits.ACQT=0b100;
    ADCON2bits.ADCS=0b010;

    /* Oscillator configuration */
    OSCCONbits.IRCF=0b111;
    OSCCONbits.SCS=0b10;

    /* Timer1 configuration */
    T1CONbits.TMR1ON=0;
    T1CONbits.TMR1CS=0;
    T1CONbits.T1CKPS1=1;
    T1CONbits.T1CKPS0=1;
    T1CONbits.RD16=1;

    TMR1H=0x3C;
    TMR1L=0xB0;

    /* Timer1 interrupt configuration */
    PIR1bits.TMR1IF=0;
    PIE1bits.TMR1IE=1;

    INTCONbits.PEIE=1;
    INTCONbits.GIE=1;

    T1CONbits.TMR1ON=1;

    /* LCD pin configuration */
    TRISD=0x03;
    TRISEbits.TRISE1=0;
    TRISEbits.TRISE2=0;

    /* UART configuration for 9600 baud */
    TRISCbits.TRISC6=0;
    TRISCbits.TRISC7=1;

    BAUDCONbits.BRG16=0;
    TXSTAbits.BRGH=1;

    SPBRG=51;

    TXSTAbits.SYNC=0;
    RCSTAbits.SPEN=1;
    TXSTAbits.TXEN=1;
    RCSTAbits.CREN=1;

    /* Initialize LCD */
    lcd_initial();
    lcd_print("VOLTAGE MONITOR");
}

void main(void)
{
    init_config();

    while(1)
    {
        /* Perform ADC sampling when the Timer1 flag is set */
        if(status_flag)
        {
            status_flag=0;

            /* Start ADC conversion and wait for completion */
            ADCON0bits.GO=1;
            while(ADCON0bits.GO==1);

            /* Read the 10-bit ADC result */
            unsigned int adc_value;
            adc_value=((unsigned int)ADRESH<<8)|ADRESL;

            /* Convert ADC reading into input voltage */
            float input_voltage=(float)adc_value*5/1023;

            char arr[100];
            sprintf(arr,"%.2f",input_voltage);

            /* Check voltage against critical threshold */
            if(input_voltage>=CRITICAL_THRESHOLD)
            {
                lcd_command(0x01);
                lcd_print("CRITICAL VOLTAGE");

                uart_print("VOLTAGE : ");
                uart_print(arr);
                uart_print(" CRITICAL VOLTAGE\r\n");
            }
            /* Check voltage against warning threshold */
            else if(input_voltage>=WARNING_THRESHOLD)
            {
                lcd_command(0x01);
                lcd_print("WARNING VOLTAGE");

                uart_print("VOLTAGE : ");
                uart_print(arr);
                uart_print(" WARNING VOLTAGE\r\n");
            }
            /* Display normal voltage reading */
            else
            {
                lcd_command(0x01);
                lcd_print(arr);

                uart_print("VOLTAGE : ");
                uart_print(arr);
                uart_print("\r\n");
            }
        }
    }
}
