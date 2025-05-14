#define FCY 32000000UL
#include <assert.h>
#include <stdbool.h>
#include "mcc_generated_files/system.h"
#include "mcc_generated_files/mcc.h"
#include <stdio.h>
#include <stdlib.h>
#include <libpic30.h>
#include <xc.h>
#include <string.h>
#include "command.h"
#include "proteus2.h"
#include "eep_24aa08.h"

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

uint8_t DeviceName[50] = "DJI_Bluetooth-PTT_MK2";                       // defienert "DeviceName"
char HardwareV[7] = "V1.0";                                             // definiert "HardwareV"
char SoftwareV[7] = "V2.1";                                             // definiert "SoftwareV"
bool Bluetooth_ConnectStatus = false;                                   // definiert "Bluetooth_ConnectStatus"
bool Bluetooth_Connect = false;                                         // definiert "Bluetooth_Connect"
uint8_t Target_BTMAC_1[13];                                             // definiert "Target_BTMAC_1"
uint8_t Target_BTMAC_2[13];                                             // definiert "Target_BTMAC_2"
uint8_t Target_BTMAC_3[13];                                             // definiert "Target_BTMAC_3"
uint8_t Target_BTMAC_4[13];                                             // definiert "Target_BTMAC_4"
uint8_t Target_BTMAC_5[13];                                             // definiert "Target_BTMAC_5"

#define SecurityMode_none       0
#define SecurityMode_JustWorks  2
#define SecurityMode_Passkey    3

/*
                         Main application
 */
int main(void){                                                             // "main"
    SYSTEM_Initialize();                                                    // ruft "SYSTEM_Initialize" auf
    Proteus_Init();                                                         // ruft "Proteus_Init" auf
    //Proteus_Factoryreset();                                                  // ruft "Proteus_Factoryreset" auf
    Proteus_SetDeviceName(DeviceName);                                      // ruft "Proteus_SetDeviceName" mit "DeviceName" auf
    Proteus_SecurityMode(SecurityMode_JustWorks);                           // ruft "Proteus_SecurityMode" mit "SecurityMode_JustWorks" auf
    __delay_ms(600);                                                        // warte 600ms
    //Proteus_Connect((uint8_t *)"786020DA1800");                             // Verbinden mit "786020DA1800"     Albrecht Bluetooth-Audio MK1 Hauptboard V1.4
    //Proteus_Connect((uint8_t *)"8DC122DA1800");                             // Verbinden mit "D81C22DA1800"     Albrecht Bluetooth-Audio MK1 Hauptboard V2.0                           
    //Proteus_Connect((uint8_t *)"766020DA1800");                             // Verbinden mit "766020DA1800"     Albrecht Bluetooth-PTT MK1 Hauptboard V1.0
    //Proteus_Connect((uint8_t *)"813E20DA1800");                             // Verbinden mit "813E20DA1800"     Testboard Proteus-II MK3  
    
    if(PTT_1_GetValue() == false){                                          // wenn "PTT_1" gleich "false" ist
        EEPROM_MAC_Read();                                                  // ruft "EEPROM_MAC_Read" auf
        while(Bluetooth_Connect ==  false){
            if(Target_BTMAC_1[0] != 'X'){                                   // wenn "Target_BTMAC_1" position "0" nicht gleich "X" ist
                if(Proteus_Connect((uint8_t *)Target_BTMAC_1) == true){     // wenn Verbindung mit "Target_BTMAC_1" erfolgreich ist
                    Blinkmuster_1();                                        // rudt "Blinkmuster_1" auf
                    Bluetooth_Connect = true;                               // setzt "Bluetooth_Connect" auf "true"
                    System_Status_SetHigh();                                // setzt "System_Status" auf ON
                    break;                                                  // Fertig
                }                                                           // 
            }                                                               // 
            if(Target_BTMAC_2[0] != 'X'){                                   // wenn "Target_BTMAC_2" position "0" nicht gleich "X" ist
                if(Proteus_Connect((uint8_t *)Target_BTMAC_2) == true){     // wenn Verbindung mit "Target_BTMAC_2" erfolgreich ist
                    Blinkmuster_2();                                        // rudt "Blinkmuster_2" auf
                    Bluetooth_Connect = true;                               // setzt "Bluetooth_Connect" auf "true"
                    System_Status_SetHigh();                                // setzt "System_Status" auf ON
                    break;                                                  // Fertig
                }                                                           // 
            }                                                               // 
            if(Target_BTMAC_3[0] != 'X'){                                   // wenn "Target_BTMAC_3" position "0" nicht gleich "X" ist
                if(Proteus_Connect((uint8_t *)Target_BTMAC_3) == true){     // wenn Verbindung mit "Target_BTMAC_3" erfolgreich ist
                    Blinkmuster_3();                                        // rudt "Blinkmuster_3" auf
                    Bluetooth_Connect = true;                               // setzt "Bluetooth_Connect" auf "true"
                    System_Status_SetHigh();                                // setzt "System_Status" auf ON
                    break;                                                  // Fertig
                }                                                           // 
            }                                                               // 
            if(Target_BTMAC_4[0] != 'X'){                                   // wenn "Target_BTMAC_4" position "0" nicht gleich "X" ist
                if(Proteus_Connect((uint8_t *)Target_BTMAC_4) == true){     // wenn Verbindung mit "Target_BTMAC_4" erfolgreich ist
                    Blinkmuster_4();                                        // rudt "Blinkmuster_4" auf
                    Bluetooth_Connect = true;                               // setzt "Bluetooth_Connect" auf "true"
                    System_Status_SetHigh();                                // setzt "System_Status" auf ON
                    break;                                                  // Fertig
                }                                                           // 
            }                                                               // 
            if(Target_BTMAC_5[0] != 'X'){                                   // wenn "Target_BTMAC_5" position "0" nicht gleich "X" ist
                if(Proteus_Connect((uint8_t *)Target_BTMAC_5) == true){     // wenn Verbindung mit "Target_BTMAC_5" erfolgreich ist
                    Blinkmuster_5();                                        // rudt "Blinkmuster_5" auf
                    Bluetooth_Connect = true;                               // setzt "Bluetooth_Connect" auf "true"
                    System_Status_SetHigh();                                // setzt "System_Status" auf ON
                    break;                                                  // Fertig
                }                                                           // 
            }                                                               // 
        }                                                                   // 
    }                                                                       // 
    
    while(1){                                                               // Endloschleif
        Proteus_Read();                                                     // ruft "Proteus_Read" auf
        if(PTT_1_GetValue() == true){                                       // wenn "PTT_1" gleich "true" ist
            Proteus_Write((uint8_t *)"PTT_1_ON");                           // schreibt "PTT_1_ON"
            __delay_ms(50);                                                 // warte 50ms
            Proteus_Write((uint8_t *)"PTT_ON");                             // schreibt "PTT_ON"
            while(PTT_1_GetValue() == true);                                // warte solange "PTT_1" gleich "true" ist
            Proteus_Write((uint8_t *)"PTT_1_OFF");                          // schreibt "PTT_1_OFF"
            __delay_ms(50);                                                 // warte 50ms
            Proteus_Write((uint8_t *)"PTT_OFF");                            // schreibt "PTT_OFF"
        }                                                                   // 
        if(PTT_2_GetValue() == true){                                       // wenn "PTT_2" gleich "true" ist
            Proteus_Write((uint8_t *)"PTT_2_ON");                           // schreibt "PTT_2_ON"
            __delay_ms(50);                                                 // warte 50ms
            Proteus_Write((uint8_t *)"PTT_ON");                             // schreibt "PTT_ON"
            while(PTT_2_GetValue() == true);                                // warte solange "PTT_2" gleich "true" ist
            Proteus_Write((uint8_t *)"PTT_2_OFF");                          // schreibt "PTT_2_OFF"
            __delay_ms(50);                                                 // warte 50ms
            Proteus_Write((uint8_t *)"PTT_OFF");                            // schreibt "PTT_OFF"
        }                                                                   //
    }                                                                       //
}                                                                           //
