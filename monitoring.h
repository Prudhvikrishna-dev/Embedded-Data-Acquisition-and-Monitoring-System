
#ifndef MONITORING_H
#define MONITORING_H

#include <xc.h>
#include <stdio.h>
#define _XTAL_FREQ 8000000UL

#define RS LATEbits.LATE2
#define EN LATEbits.LATE1

#define WARNING_THRESHOLD 3.5
#define CRITICAL_THRESHOLD 4.5
/*
 * Header file for Embedded Data Acquisition
 * and Monitoring System
 */
extern volatile int status_flag;
extern volatile int overflow;

void init_config(void);

void lcd_initial(void);
void lcd_command(unsigned char command);
void lcd_write(unsigned char data);
void lcd_print(const char *str);
void uart_transmit(unsigned char data);
void uart_print(const char *s);


#endif
