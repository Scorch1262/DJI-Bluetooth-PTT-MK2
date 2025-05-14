/** Includes **************************************************/
#define FCY 32000000UL

#include <xc.h>
#include <assert.h>
#include <stdbool.h>
#include <libpic30.h>
#include "mcc_generated_files/system.h"
#include "mcc_generated_files/mcc.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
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

#define EEPROM_MAC_1_Byte1     0x01
#define EEPROM_MAC_1_Byte2     0x02 
#define EEPROM_MAC_1_Byte3     0x03 
#define EEPROM_MAC_1_Byte4     0x04 
#define EEPROM_MAC_1_Byte5     0x05 
#define EEPROM_MAC_1_Byte6     0x06 
#define EEPROM_MAC_1_Byte7     0x07 
#define EEPROM_MAC_1_Byte8     0x08 
#define EEPROM_MAC_1_Byte9     0x09 
#define EEPROM_MAC_1_Byte10    0x0A  
#define EEPROM_MAC_1_Byte11    0x0B
#define EEPROM_MAC_1_Byte12    0x0C

#define EEPROM_MAC_2_Byte1     0x11
#define EEPROM_MAC_2_Byte2     0x12 
#define EEPROM_MAC_2_Byte3     0x13 
#define EEPROM_MAC_2_Byte4     0x14 
#define EEPROM_MAC_2_Byte5     0x15 
#define EEPROM_MAC_2_Byte6     0x16 
#define EEPROM_MAC_2_Byte7     0x17 
#define EEPROM_MAC_2_Byte8     0x18 
#define EEPROM_MAC_2_Byte9     0x19 
#define EEPROM_MAC_2_Byte10    0x1A  
#define EEPROM_MAC_2_Byte11    0x1B
#define EEPROM_MAC_2_Byte12    0x1C

#define EEPROM_MAC_3_Byte1     0x21
#define EEPROM_MAC_3_Byte2     0x22 
#define EEPROM_MAC_3_Byte3     0x23 
#define EEPROM_MAC_3_Byte4     0x24 
#define EEPROM_MAC_3_Byte5     0x25 
#define EEPROM_MAC_3_Byte6     0x26 
#define EEPROM_MAC_3_Byte7     0x27 
#define EEPROM_MAC_3_Byte8     0x28 
#define EEPROM_MAC_3_Byte9     0x29 
#define EEPROM_MAC_3_Byte10    0x2A  
#define EEPROM_MAC_3_Byte11    0x2B
#define EEPROM_MAC_3_Byte12    0x2C

#define EEPROM_MAC_4_Byte1     0x31
#define EEPROM_MAC_4_Byte2     0x32 
#define EEPROM_MAC_4_Byte3     0x33 
#define EEPROM_MAC_4_Byte4     0x34 
#define EEPROM_MAC_4_Byte5     0x35 
#define EEPROM_MAC_4_Byte6     0x36 
#define EEPROM_MAC_4_Byte7     0x37 
#define EEPROM_MAC_4_Byte8     0x38 
#define EEPROM_MAC_4_Byte9     0x39 
#define EEPROM_MAC_4_Byte10    0x3A  
#define EEPROM_MAC_4_Byte11    0x3B
#define EEPROM_MAC_4_Byte12    0x3C

#define EEPROM_MAC_5_Byte1     0x41
#define EEPROM_MAC_5_Byte2     0x42 
#define EEPROM_MAC_5_Byte3     0x43 
#define EEPROM_MAC_5_Byte4     0x44 
#define EEPROM_MAC_5_Byte5     0x45 
#define EEPROM_MAC_5_Byte6     0x46 
#define EEPROM_MAC_5_Byte7     0x47 
#define EEPROM_MAC_5_Byte8     0x48 
#define EEPROM_MAC_5_Byte9     0x49 
#define EEPROM_MAC_5_Byte10    0x4A  
#define EEPROM_MAC_5_Byte11    0x4B
#define EEPROM_MAC_5_Byte12    0x4C

I2C1_MESSAGE_STATUS status;                                             // 

uint8_t  writeBuffer[3] = {0x00, 0x00, 0x00};                           // definiert "writeBuffer"
uint8_t  readBuffer[10] = {0x00, 0x00};                                 // definiert "readBuffer" 

uint8_t Slave_Address;                                                  // definiert "Slave_Address" 

uint16_t retryTimeOut1;                                                 // definiert "retryTimeOut1" 
uint16_t retryTimeOut2;                                                 // definiert "retryTimeOut2" 

extern uint8_t DeviceName[50];                                          // defienert "DeviceName"
extern uint8_t Host_BTMAC[13];                                          // definiert "Host_BTMAC"
extern uint8_t Target_BTMAC_1[13];                                      // definiert "Target_BTMAC_1"
extern uint8_t Target_BTMAC_2[13];                                      // definiert "Target_BTMAC_2"
extern uint8_t Target_BTMAC_3[13];                                      // definiert "Target_BTMAC_3"
extern uint8_t Target_BTMAC_4[13];                                      // definiert "Target_BTMAC_4"
extern uint8_t Target_BTMAC_5[13];                                      // definiert "Target_BTMAC_5"
extern char HardwareV[7];                                               // definiert "HardwareV"
extern char SoftwareV[7];                                               // definiert "SoftwareV"
uint8_t proteus_data_send[100];                                         // definiert "proteus_data_send"
uint8_t Target_BTMAC[13];                                               // definiert "Target_BTMAC"

/** Programm **************************************************/

void command_execute_std(uint8_t data[40]){                             // "command_execute_std"
    if(0 == strncmp((char *)data, "Status?", 7) ||                      // wenn in den ersten 7 byte von "date" "Status?" steht dann
       0 == strncmp((char *)data, "status?", 7) ||                      // oder wenn in den ersten 7 byte von "date" "status?" steht dann
       0 == strncmp((char *)data, "STATUS?", 7)){                       // oder wenn in den ersten 7 byte von "date" "STATUS?" steht dann  
        command_execute_Status();                                       // ruft "command_execute_Status" auf
    }                                                                   //
    
    else if(0 == strncmp((char *)data, "Help?", 5) ||                   // wenn in den ersten 5 byte von "date" "Help?" steht dann
       0 == strncmp((char *)data, "help?", 5) ||                        // oder wenn in den ersten 5 byte von "help" "status?" steht dann
       0 == strncmp((char *)data, "HELP?", 5) ||                        // oder wenn in den ersten 5 byte von "HELP" "status?" steht dann
       0 == strncmp((char *)data, "hilfe?", 6) ||                       // oder wenn in den ersten 6 byte von "hilfe" "status?" steht dann
       0 == strncmp((char *)data, "Hilfe?", 6) ||                       // oder wenn in den ersten 6 byte von "Hilfe" "status?" steht dann
       0 == strncmp((char *)data, "HILFE?", 6)){                        // oder wenn in den ersten 6 byte von "HILFE" "STATUS?" steht dann  
        command_execute_Help();                                         // ruft "command_execute_Help" auf
    }                                                                   //
    
    else if(0 == strncmp((char *)data, "BT-MAC?", 7) ||                 // wenn in den ersten 7 byte von "date" "BT-MAC?" steht dann
            0 == strncmp((char *)data, "bt-mac?", 7) ||                 // oder wenn in den ersten 7 byte von "date" "bt-mac?" steht dann
            0 == strncmp((char *)data, "BT-mac?", 7) ||                 // oder wenn in den ersten 7 byte von "date" "BT-mac?" steht dann
            0 == strncmp((char *)data, "bt-MAC?", 7)){                  // oder wenn in den ersten 7 byte von "date" "bt-MAC?" steht dann  
        Proteus_MAC_GetValue();                                         // ruft "Proteus_MAC_GetValue" auf 
        command_execute_BT_MAC_Output();                                // ruft "command_execute_BT_MAC_Output" auf
    }                                                                   //
    
    else if(0 == strncmp((char *)data, "HOST:", 5) ||                   // wenn in den ersten 5 byte von "date" "HOST:" steht dann
            0 == strncmp((char *)data, "host:", 5) ||                   // oder wenn in den ersten 5 byte von "date" "host:" steht dann
            0 == strncmp((char *)data, "Host:", 5)){                    // oder wenn in den ersten 5 byte von "date" "Host:" steht dann  
        Target_BTMAC[10] = data[5];                                     // schreibt "data" position "5" in "Target_BTMAC" position "10"
        Target_BTMAC[11] = data[6];                                     // schreibt "data" position "6" in "Target_BTMAC" position "11" 
        Target_BTMAC[8] = data[8];                                      // schreibt "data" position "8" in "Target_BTMAC" position "8"
        Target_BTMAC[9] = data[9];                                      // schreibt "data" position "9" in "Target_BTMAC" position "9"  
        Target_BTMAC[6] = data[11];                                     // schreibt "data" position "11" in "Target_BTMAC" position "6"
        Target_BTMAC[7] = data[12];                                     // schreibt "data" position "12" in "Target_BTMAC" position "7"
        Target_BTMAC[4] = data[14];                                     // schreibt "data" position "14" in "Target_BTMAC" position "4"
        Target_BTMAC[5] = data[15];                                     // schreibt "data" position "15" in "Target_BTMAC" position "5"
        Target_BTMAC[2] = data[17];                                     // schreibt "data" position "17" in "Target_BTMAC" position "2"
        Target_BTMAC[3] = data[18];                                     // schreibt "data" position "18" in "Target_BTMAC" position "3"
        Target_BTMAC[0] = data[20];                                     // schreibt "data" position "20" in "Target_BTMAC" position "0"
        Target_BTMAC[1] = data[21];                                     // schreibt "data" position "21" in "Target_BTMAC" position "1"
        EEPROM_MAC_Write();                                             // ruft "EEPROM_MAC_Write" auf  
        EEPROM_MAC_Read();                                              // ruft "EEPROM_MAC_Read" auf
        Proteus_Write((uint8_t *)"Neue Host MAC gespeichert!");         // ruft "Proteus_Write" mit "Neue Host MAC gespeichert!" auf
    }                                                                   // 
    
    else if(0 == strncmp((char *)data, "HOST-BT-MAC-CLEAR", 17) ||      // wenn in den ersten 13 byte von "date" "HOST-BT-MAC-CLEAR" steht dann
            0 == strncmp((char *)data, "host-bt-mac-clear", 17) ||      // oder wenn in den ersten 13 byte von "date" "host-bt-mac-clear" steht dann
            0 == strncmp((char *)data, "HOST-bt-mac-clear", 17) ||      // oder wenn in den ersten 13 byte von "date" "HOST-bt-mac-clear" steht dann
            0 == strncmp((char *)data, "host-BT-mac-clear", 17) ||      // oder wenn in den ersten 13 byte von "date" "host-BT-mac-clear" steht dann
            0 == strncmp((char *)data, "host-bt-MAC-clear", 17) ||      // oder wenn in den ersten 13 byte von "date" "host-BT-MAC-clear" steht dann
            0 == strncmp((char *)data, "host-bt-mac-CLEAR", 17)){       // oder wenn in den ersten 13 byte von "date" "host-bt-mac-Clear" steht dann
        EEPROM_MAC_Clear();                                             // ruft "EEPROM_MAC_Clear" auf
        EEPROM_MAC_Read();                                              // ruft "EEPROM_MAC_Read" auf
        Proteus_Write((uint8_t *)"Alle Host MACs entfernt!");           // ruft "Proteus_Write" mit "Alle Host MACs entfernt!" auf
    }                                                                   //
    
    else if(0 == strncmp((char *)data, "HOST-BT-MAC?:", 13) ||          // wenn in den ersten 13 byte von "date" "HOST-BT-MAC?" steht dann
            0 == strncmp((char *)data, "host-bt-mac?:", 13) ||          // oder wenn in den ersten 13 byte von "date" "host-bt-mac?" steht dann
            0 == strncmp((char *)data, "HOST-bt-mac?:", 13) ||          // oder wenn in den ersten 13 byte von "date" "HOST-bt-mac?" steht dann
            0 == strncmp((char *)data, "host-BT-mac?:", 13) ||          // oder wenn in den ersten 13 byte von "date" "host-BT-mac?" steht dann
            0 == strncmp((char *)data, "host-bt-MAC?:", 13)){           // oder wenn in den ersten 13 byte von "date" "host-bt-MAC?" steht dann  
        EEPROM_MAC_Read();                                              // ruft "EEPROM_MAC_Read" auf
        switch(data[13]){                                               // Fragt "data" position "13" ab
            case '1':                                                   // wenn 1 
                sprintf((char *)proteus_data_send, "Host 1 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c",// schreibt "Host 1 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c" in "proteus_data_send"
                        Target_BTMAC_1[10],Target_BTMAC_1[11],          // 
                        Target_BTMAC_1[8],Target_BTMAC_1[9],            // 
                        Target_BTMAC_1[6],Target_BTMAC_1[7],            // 
                        Target_BTMAC_1[4],Target_BTMAC_1[5],            // 
                        Target_BTMAC_1[2],Target_BTMAC_1[3],            // 
                        Target_BTMAC_1[0],Target_BTMAC_1[1]);           // 
                Proteus_Write(proteus_data_send);                       // ruft "Proteus_Write" mit "proteus_data_send" auf
                ArraysLoeschen();                                       // ruft "ArraysLoeschen" auf
                break;                                                  // fertig
            case '2':                                                   // wenn 2 
                sprintf((char *)proteus_data_send, "Host 2 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c",// schreibt "Host 2 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c" in "proteus_data_send"
                        Target_BTMAC_2[10],Target_BTMAC_2[11],          // 
                        Target_BTMAC_2[8],Target_BTMAC_2[9],            // 
                        Target_BTMAC_2[6],Target_BTMAC_2[7],            // 
                        Target_BTMAC_2[4],Target_BTMAC_2[5],            // 
                        Target_BTMAC_2[2],Target_BTMAC_2[3],            // 
                        Target_BTMAC_2[0],Target_BTMAC_2[1]);           // 
                Proteus_Write(proteus_data_send);                       // ruft "Proteus_Write" mit "proteus_data_send" auf
                ArraysLoeschen();                                       // ruft "ArraysLoeschen" auf
                break;                                                  // fertig
            case '3':                                                   // wenn 3 
                sprintf((char *)proteus_data_send, "Host 3 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c",// schreibt "Host 3 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c" in "proteus_data_send"
                        Target_BTMAC_3[10],Target_BTMAC_3[11],          // 
                        Target_BTMAC_3[8],Target_BTMAC_3[9],            // 
                        Target_BTMAC_3[6],Target_BTMAC_3[7],            // 
                        Target_BTMAC_3[4],Target_BTMAC_3[5],            // 
                        Target_BTMAC_3[2],Target_BTMAC_3[3],            // 
                        Target_BTMAC_3[0],Target_BTMAC_3[1]);           // 
                Proteus_Write(proteus_data_send);                       // ruft "Proteus_Write" mit "proteus_data_send" auf
                ArraysLoeschen();                                       // ruft "ArraysLoeschen" auf
                break;                                                  // fertig
            case '4':                                                   // wenn 4 
                sprintf((char *)proteus_data_send, "Host 4 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c",// schreibt "Host 4 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c" in "proteus_data_send"
                        Target_BTMAC_4[10],Target_BTMAC_4[11],          // 
                        Target_BTMAC_4[8],Target_BTMAC_4[9],            // 
                        Target_BTMAC_4[6],Target_BTMAC_4[7],            // 
                        Target_BTMAC_4[4],Target_BTMAC_4[5],            // 
                        Target_BTMAC_4[2],Target_BTMAC_4[3],            // 
                        Target_BTMAC_4[0],Target_BTMAC_4[1]);           // 
                Proteus_Write(proteus_data_send);                       // ruft "Proteus_Write" mit "proteus_data_send" auf
                ArraysLoeschen();                                       // ruft "ArraysLoeschen" auf
                break;                                                  // fertig
            case '5':                                                   // wenn 5 
                sprintf((char *)proteus_data_send, "Host 5 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c",// schreibt "Host 5 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c" in "proteus_data_send"
                        Target_BTMAC_5[10],Target_BTMAC_5[11],          // 
                        Target_BTMAC_5[8],Target_BTMAC_5[9],            // 
                        Target_BTMAC_5[6],Target_BTMAC_5[7],            // 
                        Target_BTMAC_5[4],Target_BTMAC_5[5],            // 
                        Target_BTMAC_5[2],Target_BTMAC_5[3],            // 
                        Target_BTMAC_5[0],Target_BTMAC_5[1]);           // 
                Proteus_Write(proteus_data_send);                       // ruft "Proteus_Write" mit "proteus_data_send" auf
                ArraysLoeschen();                                       // ruft "ArraysLoeschen" auf
                break;                                                  // fertig
            default:                                                    // sonst
                Proteus_Write((uint8_t *)"ERROR:\r\nFalscher Befehl");  // ruft "Proteus_Write" mit "ERROR:\r\nFalscher Befehl" auf
                break;                                                  // fertig                             
        }                                                               // 
    }                                                                   //
    
    else if(0 == strncmp((char *)data, "HOST-BT-MACs?", 13) ||          // wenn in den ersten 13 byte von "date" "HOST-BT-MAC?s" steht dann
            0 == strncmp((char *)data, "host-bt-macs?", 13) ||          // oder wenn in den ersten 13 byte von "date" "host-bt-macs?" steht dann
            0 == strncmp((char *)data, "HOST-bt-macs?", 13) ||          // oder wenn in den ersten 13 byte von "date" "HOST-bt-macs?" steht dann
            0 == strncmp((char *)data, "host-BT-macs?", 13) ||          // oder wenn in den ersten 13 byte von "date" "host-BT-macs?" steht dann
            0 == strncmp((char *)data, "host-bt-MACs?", 13)){           // oder wenn in den ersten 13 byte von "date" "host-bt-MACs?" steht dann  
        EEPROM_MAC_Read();                                              // ruft "EEPROM_MAC_Read" auf
        sprintf((char *)proteus_data_send, "Host 1 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c",// schreibt "Host 1 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c" in "proteus_data_send"
                Target_BTMAC_1[10],Target_BTMAC_1[11],                  // 
                Target_BTMAC_1[8],Target_BTMAC_1[9],                    // 
                Target_BTMAC_1[6],Target_BTMAC_1[7],                    // 
                Target_BTMAC_1[4],Target_BTMAC_1[5],                    // 
                Target_BTMAC_1[2],Target_BTMAC_1[3],                    // 
                Target_BTMAC_1[0],Target_BTMAC_1[1]);                   // 
        Proteus_Write(proteus_data_send);                               // ruft "Proteus_Write" mit "proteus_data_send" auf
        ArraysLoeschen();                                               // ruft "ArraysLoeschen" auf
        sprintf((char *)proteus_data_send, "Host 2 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c",// schreibt "Host 2 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c" in "proteus_data_send"
                Target_BTMAC_2[10],Target_BTMAC_2[11],                  // 
                Target_BTMAC_2[8],Target_BTMAC_2[9],                    // 
                Target_BTMAC_2[6],Target_BTMAC_2[7],                    // 
                Target_BTMAC_2[4],Target_BTMAC_2[5],                    // 
                Target_BTMAC_2[2],Target_BTMAC_2[3],                    // 
                Target_BTMAC_2[0],Target_BTMAC_2[1]);                   // 
        Proteus_Write(proteus_data_send);                               // ruft "Proteus_Write" mit "proteus_data_send" auf
        ArraysLoeschen();                                               // ruft "ArraysLoeschen" auf
        sprintf((char *)proteus_data_send, "Host 3 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c",// schreibt "Host 3 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c" in "proteus_data_send"
                Target_BTMAC_3[10],Target_BTMAC_3[11],                  // 
                Target_BTMAC_3[8],Target_BTMAC_3[9],                    // 
                Target_BTMAC_3[6],Target_BTMAC_3[7],                    // 
                Target_BTMAC_3[4],Target_BTMAC_3[5],                    // 
                Target_BTMAC_3[2],Target_BTMAC_3[3],                    // 
                Target_BTMAC_3[0],Target_BTMAC_3[1]);                   // 
        Proteus_Write(proteus_data_send);                               // ruft "Proteus_Write" mit "proteus_data_send" auf
        ArraysLoeschen();                                               // ruft "ArraysLoeschen" auf
        sprintf((char *)proteus_data_send, "Host 4 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c",// schreibt "Host 4 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c" in "proteus_data_send"
                Target_BTMAC_4[10],Target_BTMAC_4[11],                  // 
                Target_BTMAC_4[8],Target_BTMAC_4[9],                    // 
                Target_BTMAC_4[6],Target_BTMAC_4[7],                    // 
                Target_BTMAC_4[4],Target_BTMAC_4[5],                    // 
                Target_BTMAC_4[2],Target_BTMAC_4[3],                    // 
                Target_BTMAC_4[0],Target_BTMAC_4[1]);                   // 
        Proteus_Write(proteus_data_send);                               // ruft "Proteus_Write" mit "proteus_data_send" auf
        ArraysLoeschen();                                               // ruft "ArraysLoeschen" auf
        sprintf((char *)proteus_data_send, "Host 5 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c",// schreibt "Host 5 MAC:\r\n%c%c:%c%c:%c%c:%c%c:%c%c:%c%c" in "proteus_data_send"
                Target_BTMAC_5[10],Target_BTMAC_5[11],                  // 
                Target_BTMAC_5[8],Target_BTMAC_5[9],                    // 
                Target_BTMAC_5[6],Target_BTMAC_5[7],                    // 
                Target_BTMAC_5[4],Target_BTMAC_5[5],                    // 
                Target_BTMAC_5[2],Target_BTMAC_5[3],                    // 
                Target_BTMAC_5[0],Target_BTMAC_5[1]);                   // 
        Proteus_Write(proteus_data_send);                               // ruft "Proteus_Write" mit "proteus_data_send" auf
        ArraysLoeschen();                                               // ruft "ArraysLoeschen" auf       
    }                                                                   //
    
    else{                                                               // sonst 
        Proteus_Write((uint8_t *)"ERROR:\r\nFalscher Befehl");          // ruft "Proteus_Write" mit "ERROR:\r\nFalscher Befehl" auf
    }                                                                   // 
}                                                                       // 

void command_execute_Status(void){                                      // "command_execute_Status"
    sprintf((char *)proteus_data_send, "Hardware-Version = %s\r\nSoftware-Version = %s",// schreibt "Hardware-Version = %s\r\nSoftware-Version = %s" in "proteus_data_send"
        HardwareV,                                                      // 
        SoftwareV);                                                     // 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
}                                                                       // 

void command_execute_Help(void){                                        // "command_execute_Help"
    sprintf((char *)proteus_data_send, "\"Status?\"\r\nAbfrage von Hardware und Software Version");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
    
    sprintf((char *)proteus_data_send, "\"Help?\"\r\nAuflistung aller moeglichen Befehle");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
    
    sprintf((char *)proteus_data_send, "\"BT-MAC?\"\r\nAbfrage von BT-MAC des Geraetes");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
    
    sprintf((char *)proteus_data_send, "\"Host:xx:xx:xx:xx:xx:xx\"\r\nEinspeichern einer neuen Host BT-MAC");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
    
    sprintf((char *)proteus_data_send, "\"host-bt-mac-clear\"\r\nLoeschen aller BT-MACs im Speicher");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
    
    sprintf((char *)proteus_data_send, "\"HOST-BT-MAC?:x\"\r\nEinzelen Abfrage aller gespeicherten BT-MACs\r\nx = 1-5");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
    
    sprintf((char *)proteus_data_send, "\"HOST-BT-MACs?\"\r\nAbfrage aller gespeicherten BT-MACs");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
}                                                                       //

void command_execute_BT_MAC_Output(void){                               // "command_execute_BT_MAC_Output"
    sprintf((char *)proteus_data_send, "Bluetooth MAC:\r\n%s",          // schreibt "Bluetooth MAC:\r\n%s" in "proteus_data_send"
        Host_BTMAC);                                                    // 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
}                                                                       // 

void EEPROM_MAC_Write(void){                                            // "EEPROM_MAC_Write"
    // Target_BTMAC_4 > Target_BTMAC_5
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte1, Target_BTMAC_4[0]);          // schreibt "Target_BTMAC_4[0]"  in EEPROM "EEPROM_5_MAC_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte2, Target_BTMAC_4[1]);          // schreibt "Target_BTMAC_4[1]"  in EEPROM "EEPROM_5_MAC_Byte2"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte3, Target_BTMAC_4[2]);          // schreibt "Target_BTMAC_4[2]"  in EEPROM "EEPROM_5_MAC_Byte3"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte4, Target_BTMAC_4[3]);          // schreibt "Target_BTMAC_4[3]"  in EEPROM "EEPROM_5_MAC_Byte4"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte5, Target_BTMAC_4[4]);          // schreibt "Target_BTMAC_4[4]"  in EEPROM "EEPROM_5_MAC_Byte5"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte6, Target_BTMAC_4[5]);          // schreibt "Target_BTMAC_4[5]"  in EEPROM "EEPROM_5_MAC_Byte6"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte7, Target_BTMAC_4[6]);          // schreibt "Target_BTMAC_4[6]"  in EEPROM "EEPROM_5_MAC_Byte7"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte8, Target_BTMAC_4[7]);          // schreibt "Target_BTMAC_4[7]"  in EEPROM "EEPROM_5_MAC_Byte8"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte9, Target_BTMAC_4[8]);          // schreibt "Target_BTMAC_4[8]"  in EEPROM "EEPROM_5_MAC_Byte9"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte10, Target_BTMAC_4[9]);         // schreibt "Target_BTMAC_4[9]"  in EEPROM "EEPROM_5_MAC_Byte10"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte11, Target_BTMAC_4[10]);        // schreibt "Target_BTMAC_4[10]" in EEPROM "EEPROM_5_MAC_Byte11"
    EEP_24AA08_SetByte(EEPROM_MAC_5_Byte12, Target_BTMAC_4[11]);        // schreibt "Target_BTMAC_4[11]" in EEPROM "EEPROM_5_MAC_Byte12"
    
    // Target_BTMAC_3 > Target_BTMAC_4
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte1, Target_BTMAC_3[0]);          // schreibt "Target_BTMAC_3[0]"  in EEPROM "EEPROM_4_MAC_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte2, Target_BTMAC_3[1]);          // schreibt "Target_BTMAC_3[1]"  in EEPROM "EEPROM_4_MAC_Byte2"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte3, Target_BTMAC_3[2]);          // schreibt "Target_BTMAC_3[2]"  in EEPROM "EEPROM_4_MAC_Byte3"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte4, Target_BTMAC_3[3]);          // schreibt "Target_BTMAC_3[3]"  in EEPROM "EEPROM_4_MAC_Byte4"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte5, Target_BTMAC_3[4]);          // schreibt "Target_BTMAC_3[4]"  in EEPROM "EEPROM_4_MAC_Byte5"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte6, Target_BTMAC_3[5]);          // schreibt "Target_BTMAC_3[5]"  in EEPROM "EEPROM_4_MAC_Byte6"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte7, Target_BTMAC_3[6]);          // schreibt "Target_BTMAC_3[6]"  in EEPROM "EEPROM_4_MAC_Byte7"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte8, Target_BTMAC_3[7]);          // schreibt "Target_BTMAC_3[7]"  in EEPROM "EEPROM_4_MAC_Byte8"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte9, Target_BTMAC_3[8]);          // schreibt "Target_BTMAC_3[8]"  in EEPROM "EEPROM_4_MAC_Byte9"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte10, Target_BTMAC_3[9]);         // schreibt "Target_BTMAC_3[9]"  in EEPROM "EEPROM_4_MAC_Byte10"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte11, Target_BTMAC_3[10]);        // schreibt "Target_BTMAC_3[10]" in EEPROM "EEPROM_4_MAC_Byte11"
    EEP_24AA08_SetByte(EEPROM_MAC_4_Byte12, Target_BTMAC_3[11]);        // schreibt "Target_BTMAC_3[11]" in EEPROM "EEPROM_4_MAC_Byte12"
    
    // Target_BTMAC_2 > Target_BTMAC_3
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte1, Target_BTMAC_2[0]);          // schreibt "Target_BTMAC_2[0]"  in EEPROM "EEPROM_3_MAC_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte2, Target_BTMAC_2[1]);          // schreibt "Target_BTMAC_2[1]"  in EEPROM "EEPROM_3_MAC_Byte2"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte3, Target_BTMAC_2[2]);          // schreibt "Target_BTMAC_2[2]"  in EEPROM "EEPROM_3_MAC_Byte3"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte4, Target_BTMAC_2[3]);          // schreibt "Target_BTMAC_2[3]"  in EEPROM "EEPROM_3_MAC_Byte4"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte5, Target_BTMAC_2[4]);          // schreibt "Target_BTMAC_2[4]"  in EEPROM "EEPROM_3_MAC_Byte5"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte6, Target_BTMAC_2[5]);          // schreibt "Target_BTMAC_2[5]"  in EEPROM "EEPROM_3_MAC_Byte6"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte7, Target_BTMAC_2[6]);          // schreibt "Target_BTMAC_2[6]"  in EEPROM "EEPROM_3_MAC_Byte7"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte8, Target_BTMAC_2[7]);          // schreibt "Target_BTMAC_2[7]"  in EEPROM "EEPROM_3_MAC_Byte8"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte9, Target_BTMAC_2[8]);          // schreibt "Target_BTMAC_2[8]"  in EEPROM "EEPROM_3_MAC_Byte9"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte10, Target_BTMAC_2[9]);         // schreibt "Target_BTMAC_2[9]"  in EEPROM "EEPROM_3_MAC_Byte10"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte11, Target_BTMAC_2[10]);        // schreibt "Target_BTMAC_2[10]" in EEPROM "EEPROM_3_MAC_Byte11"
    EEP_24AA08_SetByte(EEPROM_MAC_3_Byte12, Target_BTMAC_2[11]);        // schreibt "Target_BTMAC_2[11]" in EEPROM "EEPROM_3_MAC_Byte12"
    
    // Target_BTMAC_1 > Target_BTMAC_2
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte1, Target_BTMAC_1[0]);          // schreibt "Target_BTMAC_1[0]"  in EEPROM "EEPROM_2_MAC_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte2, Target_BTMAC_1[1]);          // schreibt "Target_BTMAC_1[1]"  in EEPROM "EEPROM_2_MAC_Byte2"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte3, Target_BTMAC_1[2]);          // schreibt "Target_BTMAC_1[2]"  in EEPROM "EEPROM_2_MAC_Byte3"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte4, Target_BTMAC_1[3]);          // schreibt "Target_BTMAC_1[3]"  in EEPROM "EEPROM_2_MAC_Byte4"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte5, Target_BTMAC_1[4]);          // schreibt "Target_BTMAC_1[4]"  in EEPROM "EEPROM_2_MAC_Byte5"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte6, Target_BTMAC_1[5]);          // schreibt "Target_BTMAC_1[5]"  in EEPROM "EEPROM_2_MAC_Byte6"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte7, Target_BTMAC_1[6]);          // schreibt "Target_BTMAC_1[6]"  in EEPROM "EEPROM_2_MAC_Byte7"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte8, Target_BTMAC_1[7]);          // schreibt "Target_BTMAC_1[7]"  in EEPROM "EEPROM_2_MAC_Byte8"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte9, Target_BTMAC_1[8]);          // schreibt "Target_BTMAC_1[8]"  in EEPROM "EEPROM_2_MAC_Byte9"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte10, Target_BTMAC_1[9]);         // schreibt "Target_BTMAC_1[9]"  in EEPROM "EEPROM_2_MAC_Byte10"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte11, Target_BTMAC_1[10]);        // schreibt "Target_BTMAC_1[10]" in EEPROM "EEPROM_2_MAC_Byte11"
    EEP_24AA08_SetByte(EEPROM_MAC_2_Byte12, Target_BTMAC_1[11]);        // schreibt "Target_BTMAC_1[11]" in EEPROM "EEPROM_2_MAC_Byte12"
   
    // Neu > Target_BTMAC_1
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte1, Target_BTMAC[0]);            // schreibt "Target_BTMAC[0]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte2, Target_BTMAC[1]);            // schreibt "Target_BTMAC[1]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte3, Target_BTMAC[2]);            // schreibt "Target_BTMAC[2]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte4, Target_BTMAC[3]);            // schreibt "Target_BTMAC[3]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte5, Target_BTMAC[4]);            // schreibt "Target_BTMAC[4]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte6, Target_BTMAC[5]);            // schreibt "Target_BTMAC[5]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte7, Target_BTMAC[6]);            // schreibt "Target_BTMAC[6]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte8, Target_BTMAC[7]);            // schreibt "Target_BTMAC[7]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte9, Target_BTMAC[8]);            // schreibt "Target_BTMAC[8]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte10, Target_BTMAC[9]);           // schreibt "Target_BTMAC[9]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte11, Target_BTMAC[10]);          // schreibt "Target_BTMAC[10]" in EEPROM "EEPROM_MAC_1_Byte1"
    EEP_24AA08_SetByte(EEPROM_MAC_1_Byte12, Target_BTMAC[11]);          // schreibt "Target_BTMAC[11]" in EEPROM "EEPROM_MAC_1_Byte1"
}                                                                       // 

void EEPROM_MAC_Read(void){                                             // "EEPROM_MAC_Read"
    // Target_BTMAC_1
    Target_BTMAC_1[0] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte1);         // lieﬂt von EEPROM "EEPROM_MAC_1_Byte1" in "Target_BTMAC_1" position "0"
    Target_BTMAC_1[1] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte2);         // lieﬂt von EEPROM "EEPROM_MAC_1_Byte2" in "Target_BTMAC_1" position "1"
    Target_BTMAC_1[2] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte3);         // lieﬂt von EEPROM "EEPROM_MAC_1_Byte3" in "Target_BTMAC_1" position "2"
    Target_BTMAC_1[3] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte4);         // lieﬂt von EEPROM "EEPROM_MAC_1_Byte4" in "Target_BTMAC_1" position "3"
    Target_BTMAC_1[4] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte5);         // lieﬂt von EEPROM "EEPROM_MAC_1_Byte5" in "Target_BTMAC_1" position "4"
    Target_BTMAC_1[5] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte6);         // lieﬂt von EEPROM "EEPROM_MAC_1_Byte6" in "Target_BTMAC_1" position "5"
    Target_BTMAC_1[6] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte7);         // lieﬂt von EEPROM "EEPROM_MAC_1_Byte7" in "Target_BTMAC_1" position "6"
    Target_BTMAC_1[7] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte8);         // lieﬂt von EEPROM "EEPROM_MAC_1_Byte8" in "Target_BTMAC_1" position "7"
    Target_BTMAC_1[8] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte9);         // lieﬂt von EEPROM "EEPROM_MAC_1_Byte9" in "Target_BTMAC_1" position "8"
    Target_BTMAC_1[9] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte10);        // lieﬂt von EEPROM "EEPROM_MAC_1_Byte10" in "Target_BTMAC_1" position "9"
    Target_BTMAC_1[10] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte11);       // lieﬂt von EEPROM "EEPROM_MAC_1_Byte11" in "Target_BTMAC_1" position "10"
    Target_BTMAC_1[11] = EEP_24AA08_GetByte(EEPROM_MAC_1_Byte12);       // lieﬂt von EEPROM "EEPROM_MAC_1_Byte12" in "Target_BTMAC_1" position "11"
    // Target_BTMAC_2
    Target_BTMAC_2[0] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte1);         // lieﬂt von EEPROM "EEPROM_MAC_2_Byte1" in "Target_BTMAC_2" position "0"
    Target_BTMAC_2[1] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte2);         // lieﬂt von EEPROM "EEPROM_MAC_2_Byte2" in "Target_BTMAC_2" position "1"
    Target_BTMAC_2[2] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte3);         // lieﬂt von EEPROM "EEPROM_MAC_2_Byte3" in "Target_BTMAC_2" position "2"
    Target_BTMAC_2[3] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte4);         // lieﬂt von EEPROM "EEPROM_MAC_2_Byte4" in "Target_BTMAC_2" position "3"
    Target_BTMAC_2[4] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte5);         // lieﬂt von EEPROM "EEPROM_MAC_2_Byte5" in "Target_BTMAC_2" position "4"
    Target_BTMAC_2[5] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte6);         // lieﬂt von EEPROM "EEPROM_MAC_2_Byte6" in "Target_BTMAC_2" position "5"
    Target_BTMAC_2[6] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte7);         // lieﬂt von EEPROM "EEPROM_MAC_2_Byte7" in "Target_BTMAC_2" position "6"
    Target_BTMAC_2[7] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte8);         // lieﬂt von EEPROM "EEPROM_MAC_2_Byte8" in "Target_BTMAC_2" position "7"
    Target_BTMAC_2[8] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte9);         // lieﬂt von EEPROM "EEPROM_MAC_2_Byte9" in "Target_BTMAC_2" position "8"
    Target_BTMAC_2[9] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte10);        // lieﬂt von EEPROM "EEPROM_MAC_2_Byte10" in "Target_BTMAC_2" position "9"
    Target_BTMAC_2[10] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte11);       // lieﬂt von EEPROM "EEPROM_MAC_2_Byte11" in "Target_BTMAC_2" position "10"
    Target_BTMAC_2[11] = EEP_24AA08_GetByte(EEPROM_MAC_2_Byte12);       // lieﬂt von EEPROM "EEPROM_MAC_2_Byte12" in "Target_BTMAC_2" position "11"
    // Target_BTMAC_3
    Target_BTMAC_3[0] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte1);         // lieﬂt von EEPROM "EEPROM_MAC_3_Byte1" in "Target_BTMAC_3" position "0"
    Target_BTMAC_3[1] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte2);         // lieﬂt von EEPROM "EEPROM_MAC_3_Byte2" in "Target_BTMAC_3" position "1"
    Target_BTMAC_3[2] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte3);         // lieﬂt von EEPROM "EEPROM_MAC_3_Byte3" in "Target_BTMAC_3" position "2"
    Target_BTMAC_3[3] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte4);         // lieﬂt von EEPROM "EEPROM_MAC_3_Byte4" in "Target_BTMAC_3" position "3"
    Target_BTMAC_3[4] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte5);         // lieﬂt von EEPROM "EEPROM_MAC_3_Byte5" in "Target_BTMAC_3" position "4"
    Target_BTMAC_3[5] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte6);         // lieﬂt von EEPROM "EEPROM_MAC_3_Byte6" in "Target_BTMAC_3" position "5"
    Target_BTMAC_3[6] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte7);         // lieﬂt von EEPROM "EEPROM_MAC_3_Byte7" in "Target_BTMAC_3" position "6"
    Target_BTMAC_3[7] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte8);         // lieﬂt von EEPROM "EEPROM_MAC_3_Byte8" in "Target_BTMAC_3" position "7"
    Target_BTMAC_3[8] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte9);         // lieﬂt von EEPROM "EEPROM_MAC_3_Byte9" in "Target_BTMAC_3" position "8"
    Target_BTMAC_3[9] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte10);        // lieﬂt von EEPROM "EEPROM_MAC_3_Byte10" in "Target_BTMAC_3" position "9"
    Target_BTMAC_3[10] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte11);       // lieﬂt von EEPROM "EEPROM_MAC_3_Byte11" in "Target_BTMAC_3" position "10"
    Target_BTMAC_3[11] = EEP_24AA08_GetByte(EEPROM_MAC_3_Byte12);       // lieﬂt von EEPROM "EEPROM_MAC_3_Byte12" in "Target_BTMAC_3" position "11"
   // Target_BTMAC_4
    Target_BTMAC_4[0] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte1);         // lieﬂt von EEPROM "EEPROM_MAC_4_Byte1" in "Target_BTMAC_4" position "0"
    Target_BTMAC_4[1] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte2);         // lieﬂt von EEPROM "EEPROM_MAC_4_Byte2" in "Target_BTMAC_4" position "1"
    Target_BTMAC_4[2] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte3);         // lieﬂt von EEPROM "EEPROM_MAC_4_Byte3" in "Target_BTMAC_4" position "2"
    Target_BTMAC_4[3] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte4);         // lieﬂt von EEPROM "EEPROM_MAC_4_Byte4" in "Target_BTMAC_4" position "3"
    Target_BTMAC_4[4] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte5);         // lieﬂt von EEPROM "EEPROM_MAC_4_Byte5" in "Target_BTMAC_4" position "4"
    Target_BTMAC_4[5] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte6);         // lieﬂt von EEPROM "EEPROM_MAC_4_Byte6" in "Target_BTMAC_4" position "5"
    Target_BTMAC_4[6] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte7);         // lieﬂt von EEPROM "EEPROM_MAC_4_Byte7" in "Target_BTMAC_4" position "6"
    Target_BTMAC_4[7] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte8);         // lieﬂt von EEPROM "EEPROM_MAC_4_Byte8" in "Target_BTMAC_4 position "7"
    Target_BTMAC_4[8] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte9);         // lieﬂt von EEPROM "EEPROM_MAC_4_Byte9" in "Target_BTMAC_4" position "8"
    Target_BTMAC_4[9] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte10);        // lieﬂt von EEPROM "EEPROM_MAC_4_Byte10" in "Target_BTMAC_4" position "9"
    Target_BTMAC_4[10] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte11);       // lieﬂt von EEPROM "EEPROM_MAC_4_Byte11" in "Target_BTMAC_4" position "10"
    Target_BTMAC_4[11] = EEP_24AA08_GetByte(EEPROM_MAC_4_Byte12);       // lieﬂt von EEPROM "EEPROM_MAC_4_Byte12" in "Target_BTMAC_4" position "11"
   // Target_BTMAC_5
    Target_BTMAC_5[0] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte1);         // lieﬂt von EEPROM "EEPROM_MAC_5_Byte1" in "Target_BTMAC_5" position "0"
    Target_BTMAC_5[1] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte2);         // lieﬂt von EEPROM "EEPROM_MAC_5_Byte2" in "Target_BTMAC_5" position "1"
    Target_BTMAC_5[2] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte3);         // lieﬂt von EEPROM "EEPROM_MAC_5_Byte3" in "Target_BTMAC_5" position "2"
    Target_BTMAC_5[3] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte4);         // lieﬂt von EEPROM "EEPROM_MAC_5_Byte4" in "Target_BTMAC_5" position "3"
    Target_BTMAC_5[4] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte5);         // lieﬂt von EEPROM "EEPROM_MAC_5_Byte5" in "Target_BTMAC_5" position "4"
    Target_BTMAC_5[5] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte6);         // lieﬂt von EEPROM "EEPROM_MAC_5_Byte6" in "Target_BTMAC_5" position "5"
    Target_BTMAC_5[6] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte7);         // lieﬂt von EEPROM "EEPROM_MAC_5_Byte7" in "Target_BTMAC_5" position "6"
    Target_BTMAC_5[7] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte8);         // lieﬂt von EEPROM "EEPROM_MAC_5_Byte8" in "Target_BTMAC_5" position "7"
    Target_BTMAC_5[8] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte9);         // lieﬂt von EEPROM "EEPROM_MAC_5_Byte9" in "Target_BTMAC_5" position "8"
    Target_BTMAC_5[9] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte10);        // lieﬂt von EEPROM "EEPROM_MAC_5_Byte10" in "Target_BTMAC_5" position "9"
    Target_BTMAC_5[10] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte11);       // lieﬂt von EEPROM "EEPROM_MAC_5_Byte11" in "Target_BTMAC_5" position "10"
    Target_BTMAC_5[11] = EEP_24AA08_GetByte(EEPROM_MAC_5_Byte12);       // lieﬂt von EEPROM "EEPROM_MAC_5_Byte12" in "Target_BTMAC_5" position "11"
}                                                                       // 

void EEPROM_MAC_Clear(void){                                            // "EEPROM_MAC_Clear"
    int i;                                                              // definiert "i"
    uint8_t Adresse = 0x01;                                             // definiert "Adresse"
    uint8_t Clear = 'X';                                                // definiert "Clear"
    
    for(i = 0; i < 0x50; i++){                                          // solange "i" kleiner als "0x50" ist
        Adresse = Adresse + 1;                                          // "Adresse" + 1
        EEP_24AA08_SetByte(Adresse, Clear);                             // schreibt "Clear" in EEPROM "Adresse"
    }                                                                   // 
}                                                                       // 

void Blinkmuster_1(void){                                               // "Blinkmuster_1"
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    __delay_ms(1000);                                                   // warte 1s
}                                                                       // 

void Blinkmuster_2(void){                                               // "Blinkmuster_2"
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    __delay_ms(1000);                                                   // warte 1s
}                                                                       // 

void Blinkmuster_3(void){                                               // "Blinkmuster_3"
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    __delay_ms(1000);                                                   // warte 1s
}                                                                       // 

void Blinkmuster_4(void){                                               // "Blinkmuster_4"
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    __delay_ms(1000);                                                   // warte 1s
}                                                                      // 

void Blinkmuster_5(void){                                               // "Blinkmuster_5"
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetHigh();                                            // setzt "System_Status" auf ON
    __delay_ms(100);                                                    // warte 100ms
    System_Status_SetLow();                                             // setzt "System_Status" auf OFF
    __delay_ms(100);                                                    // warte 100ms
    __delay_ms(1000);                                                   // warte 1s
}                                                                       // 

void ArraysLoeschen(void){                                              // "ArraysLoeschen"
    int i;                                                              // definiert "i"

    for(i=0; i<sizeof((char *)proteus_data_send);i++){                  // solange "i" kleiner ist als die l?nge von "proteus_data_send"
        proteus_data_send[i] = '\0';                                    // schreit "\0" in "proteus_data_send" position "i"
    }                                                                   //
}                                                                       //

void i2c1_message_pending_100(void){                                    // "i2c1_message_pending_100"
    retryTimeOut1 = 0;                                                  // setzt "retryTimeOut1" auf 0
    retryTimeOut2 = 0;                                                  // setzt "retryTimeOut2" auf 0
    while(status == I2C1_MESSAGE_PENDING){                              // solange "status" gleich "I2C1_MESSAGE_PENDING" ist
        if (retryTimeOut2 == 500){                                      // wenn "retryTimeOut2" gleich 100 ist
            break;                                                      // Abbruch der Schleife
        }else{                                                          // sonst
            retryTimeOut2++;                                            // "retryTimeOut2" +1
        }                                                               // 
    }                                                                   // 
    while(status != I2C1_MESSAGE_FAIL){                                 // solange "status" nicht gleich "I2C1_MESSAGE_FAIL" ist
        if (retryTimeOut1 == 500){                                      // wenn "retryTimeOut1" gleich 100 ist
            break;                                                      // Abbruch der Schleife
        }else{                                                          // sonst
            retryTimeOut1++;                                            // "retryTimeOut1" +1
        }                                                               // 
    }                                                                   // 
    //I2C1_LOST_STATE
}                                                                       // 