#include <avr/io.h>
#include "I2C.h"
#include "ssd1306.h"

#include "SPI.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int main() {
    int ReadTemperature(void);
   
    I2C_Init();
    InitializeDisplay(); 
    clear_display();
     SPI_MasterInit();
     char buffer[10];

    
     while(1){
        
        clear_display();

     int tempC  = (((ReadTemperature() >> 3) & 0x0FFF)* 0.25); //indlæser og konverterer værdien til grader celsius
     if (tempC > 37){ //VIGTIGT CHECK
        sendStrXY("OLE FOR FAEN",3,1);
        sendStrXY("DU HAR FEBER!",4,1);
     }
     
     itoa(tempC,buffer,10);//konverter int til str
      sendStrXY(buffer,2,1);
      _delay_ms(1000);
     }
     return(1);
     
    }

int ReadTemperature(void)
{
    int FirstByte, SecondByte, result;
    PORTB &= ~(1 << PB0);   //sætter SS lav

    SPDR = 0x00;            // Dummy byte
    while (!(SPSR & (1 << SPIF)));
    FirstByte = SPDR;

    SPDR = 0x00;            // Dummy byte
    while (!(SPSR & (1 << SPIF)));
    SecondByte = SPDR;

    PORTB |= (1 << PB0);    // sætter SS Høj

    result = (FirstByte << 8) | SecondByte; // kombinere de to bytes ved at bitshifte den første byte 8 bit til venstre også OR med den mindre byte

    return result;
}