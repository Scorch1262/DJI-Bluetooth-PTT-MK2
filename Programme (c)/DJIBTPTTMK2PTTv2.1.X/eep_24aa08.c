/*
 * File:   eeprom.c
 * Author: Torben
 *
 * Created on January 21, 2021, 7:31 AM
 */

// eeprom
#define FCY 32000000UL

#include <xc.h>
#include <assert.h>
#include <stdbool.h>
#include <libpic30.h>
#include "mcc_generated_files/i2c1.h"
#include "eep_24aa08.h"
#include "command.h"

#if defined(__dsPIC33E__)
	#include <p33exxxx.h>
#elif defined(__dsPIC33F__)
	#include <p33fxxxx.h>
#elif defined(__dsPIC30F__)
	#include <p30fxxxx.h>
#elif defined(__PIC24E__)
	#include <p24exxxx.h>
#elif defined(__PIC24H__)
	#include <p24hxxxx.h>
#elif defined(__PIC24F__) || defined(__PIC24FK__)
	#include <p24fxxxx.h>
#endif

#define EEP_24AA08_ADDR     0x50 

extern I2C1_MESSAGE_STATUS status;                                      // 
extern uint8_t Slave_Address;                                           // definiert "Slave_Address" 
extern uint8_t writeBuffer[3];                                          // definiert "writeBuffer"
extern uint8_t readBuffer[2];                                           // definiert "readBuffer" 

void EEP_24AA08_SetByte(uint8_t data_addresse, uint8_t data_load){      // "EEP_24AA08_SetByte"  
    Slave_Address = EEP_24AA08_ADDR;                                    // schreibt "EEP_24AA08_ADDR" in "Slave_Address"
    
    writeBuffer[0] = data_addresse;                                     // schreibt "data_addresse" in "writeBuffer[0]"
    writeBuffer[1] = data_load;                                         // schreibt "data_load" in "writeBuffer[1]"
    I2C1_MasterWrite(&writeBuffer[0], 2, Slave_Address, &status);       // schreibt 2 Byte (writeBuffer[0]) an I2C1
    i2c1_message_pending_100();                                         // ruft "i2c1_message_pending_100" auf 
    
    __delay_ms(10);
}                                                                       // 

uint8_t EEP_24AA08_GetByte(uint8_t data_addresse){                      // "EEP_24AA08_GetByte"  
    Slave_Address = EEP_24AA08_ADDR;                                    // schreibt "EEP_24AA08_ADDR" in "Slave_Address"
    uint8_t dataOut = 0;                                                // definiert "dataOut" 
    
    I2C1_MasterWrite(&data_addresse, 1, Slave_Address, &status);        // schreibt 1 Byte (data_addresse) an I2C1                      ???
    i2c1_message_pending_100();                                         // ruft "i2c1_message_pending_100" auf 
    
    I2C1_MasterRead(&readBuffer[0], 1, Slave_Address, &status);         // liest von I2C1 in 1 Byte (readBuffer[0]) 
    i2c1_message_pending_100();                                         // ruft "i2c1_message_pending_100" auf
    
    dataOut = readBuffer[0];                                            // schreibt "dataOut" in "readBuffer[0]"
    __delay_us(500);                                                    // warte 500us
    return dataOut;                                                     // gibt "dataOut" zurück
}                                                                       // 