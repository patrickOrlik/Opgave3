#include <avr/io.h>
#include "I2C.h"
#include "ssd1306.h"

#include "SPI.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int main() {

    I2C_Init();
    InitializeDisplay(); 
    clear_display();
     SPI_MasterInit();
     char buffer[16];
    DDRB |= (1<<PB6);

    
     while(1){
    


     int rawtemp =  ReadTemperature();
     int tempMSB  = (rawtemp>> 5);
     int TEMPDecimal = (((rawtemp & 0x18) >>3)*25);

     sprintf(buffer,"temp: %02d.%02d",tempMSB,TEMPDecimal);

     sendStrXY(buffer,1,1);

    if (tempMSB > 37){ //VIGTIGT CHECK
      sendStrXY("OLE FOR FAEN",3,1);
        sendStrXY("DU HAR FEBER!",4,1); 
         PORTB |= (1<<PB6);// tænder LED
        _delay_ms(5000);
        clear_display(); 
    
    }
        else {
        PORTB &= ~(1<<PB6);// slukker LED
        }   
    
    
    memset(buffer,"\0",16);
    _delay_ms(500);
      

      


     }
     return(1);
     
    }
