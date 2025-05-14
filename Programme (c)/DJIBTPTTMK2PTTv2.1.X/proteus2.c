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
#include <ctype.h>
#include "proteus2.h"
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


#define LENGTH_CMD_OVERHEAD                                     (uint16_t)5
#define CMD_POSITION_LENGTH_MSB                                 (uint8_t)3
#define CMD_POSITION_LENGTH_LSB                                 (uint8_t)2
#define LENGTH_CMD_OVERHEAD_WITHOUT_CRC                         (uint16_t)(LENGTH_CMD_OVERHEAD - 1)
#define ProteusII_BaudRateIndex_9600                            (uint8_t)0x00
#define ProteusII_BaudRateIndex_19200                           (uint8_t)0x01
#define ProteusII_BaudRateIndex_38400                           (uint8_t)0x02
#define ProteusII_BaudRateIndex_115200                          (uint8_t)0x03
#define ProteusII_BaudRateIndex_230400                          (uint8_t)0x04
#define ProteusII_USERSETTING_POSITION_RF_DEVICE_NAME           (uint8_t)0x02
#define ProteusII_USERSETTING_POSITION_UART_BAUDRATE_INDEX      (uint8_t)0x0B
#define ProteusII_USERSETTING_POSITION_RF_STATIC_PASSKEY        (uint8_t)0x12
#define ProteusII_CMD_SET_REQ                                   (ProteusII_CMD_SET | ProteusII_CMD_TYPE_REQ)
#define ProteusII_CMD_SET                                       (uint8_t)0x11
#define ProteusII_CMD_TYPE_REQ                                  (uint8_t)(0 << 6)

#define CMD_STX                 0x02

#define CMD_RESET_REQ           0x00 // Reset the module
#define CMD_GETSTATE_REQ        0x01 // Request the current module state
#define CMD_SLEEP_REQ           0x02 // Go to sleep
#define CMD_DATA_REQ            0x04 // Send data to the connected device
#define CMD_CONNECT_REQ         0x06 // Setup a connection with another
#define CMD_DISCONNECT_REQ      0x07 // Close the connection
#define CMD_SCANSTART_REQ       0x09 // Start scan
#define CMD_SCANSTOP_REQ        0x0A // Stop scan
#define CMD_GETDEVICES_REQ      0x0B // Request the scanned/detected
#define CMD_SETBEACON_REQ       0x0C // Place data in scan response packet
#define CMD_PASSKEY_REQ         0x0D // Respond to a pass key request
#define CMD_DELETEBONDS_REQ     0x0E // Delete bonding information
#define CMD_GETBONDS_REQ        0x0F // Read the MACs of bonded devices
#define CMD_GET_REQ             0x10 // Read the module settings in flash
#define CMD_SET_REQ             0x11 // Modify the module settings in flash
#define CMD_PHYUPDATE_REQ       0x1A // Update the PHY
#define CMD_UARTDISABLE_REQ     0x1B // Disable the UART
#define CMD_FACTORYRESET_REQ    0x1C // Perform a factory reset
#define CMD_DTMSTART_REQ        0x1D // Enable the direct test mode
#define CMD_DTM_REQ             0x1E // Start/stop a test of the direct test mode
#define CMD_BOOTLOADER_REQ      0x1F // Switch to the bootloader

#define CMD_RESET_CNF           0x40 // Reset request received
#define CMD_GETSTATE_CNF        0x41 // Return the current module state
#define CMD_SLEEP_CNF           0x42 // Sleep request received
#define CMD_DATA_CNF            0x44 // Data transmission request received
#define CMD_CONNECT_CNF         0x46 // Connection setup request received
#define CMD_DISCONNECT_CNF      0x47 // Disconnection request received
#define CMD_SCANSTART_CNF       0x49 // Scan started
#define CMD_SCANSTOP_CNF        0x4A // Scan stopped
#define CMD_GETDEVICES_CNF      0x4B // Output the scanned/detected devices
#define CMD_SETBEACON_CNF       0x4C // Data is placed in scan response packet
#define CMD_PASSKEY_CNF         0x4D // Received the pass key
#define CMD_DELETEBONDS_CNF     0x4E // Deleted bonding information
#define CMD_GETBONDS_CNF        0x4F // Return the MAC of all bonded devices
#define CMD_GET_CNF             0x50 // Return the requested module flash settings
#define CMD_SET_CNF             0x51 // Module flash settings have been modified
#define CMD_PHYUPDATE_CNF       0x5A // Update Phy request received
#define CMD_UARTDISABLE_CNF     0x5B // Disable UART request received
#define CMD_FACTORYRESET_CNF    0x5C // Factory reset request received
#define CMD_DTMSTART_CNF        0x5D // Enable the direct test mode now
#define CMD_DTM_CNF             0x5E // Test of direct test mode started/stopped
#define CMD_BOOTLOADER_CNF      0x5F // Will switch to bootloader now
#define CMD_DATA_IND            0x84 // Data has been received
#define CMD_CONNECT_IND         0x86 // Connection established
#define CMD_DISCONNECT_IND      0x87 // Disconnected
#define CMD_SECURITY_IND        0x88 // Secured connection established
#define CMD_RSSI_IND            0x8B // Advertising package detected
#define CMD_BEACON_IND          0x8C // Received Beacon data
#define CMD_PASSKEY_IND         0x8D // Received a pass key request
#define CMD_PHYUPDATE_IND       0x9A // PHY has been updated
#define CMD_UARTENABLE_IND      0x9B // UART was re-enabled
#define CMD_ERROR_IND           0xA2 // Entered error state
#define CMD_CHANNELOPEN_RSP     0xC6 // Channel Open
#define CMD_TXCOMPLETE_RSP      0xC4 // TX Complete

// Proteus Security Modes
#define SecurityMode_none       0
#define SecurityMode_JustWorks  2
#define SecurityMode_Passkey    3

// Proteus Error Codes
#define Request_received                    0x00
#define Physical_connection                 0x00
#define Encrypted_link                      0x00
#define Success                             0x00
#define Pass_key_accepted                   0x00
#define Request_successfully                0x00
#define Data_transmitted_successfully       0x00
#define Data_transmission_failed            0x01
#define Serious_error                       0x04
#define Operation_failed                    0x01
#define Bonding_successful                  0x01
#define No_bonding                          0x02
#define Operation_not_permitted             0xFF
#define Connection_timeout                  0x08
#define User_terminated_connection          0x13
#define Host_terminated_connection          0x16
#define Connection_interval_unacceptable    0x3B
#define MIC_failure                         0x3D
#define Connection_setup_failed             0x3E
#define Unsupported_feature                 0x1A
#define No_role_No_action                   0x00
#define Peripheral_Idle                     0x01
#define Central_Scanning                    0x02
#define Connected                           0x03
#define CMD_Sleep                           0x04
#define Direct_test_mode                    0x05
#define Direct_test_mode_DTM                0x10
#define DTM_reset_pattern_PRBS9             0x00
#define Start_RX_test_pattern_0x0F          0x01
#define Start_TX_test_pattern_0x55          0x02
#define Stop_last_test_Vendor_specific      0x03
#define Busy                                0x03
#define UART_COMMUNICATION_ERROR            0x01
#define Return_fehler                       0xFF
#define Connection_failed                   0x01

#define USART_BUFFER_SIZE 100
#define Proteus_Response_Delay 1000
#define Proteus_Connect_intervall_Timeout 20

extern uint8_t usart_buffer1[USART_BUFFER_SIZE];                                // definiert "usart_buffer1"
extern uint8_t usart_buffer_index1;                                             // definiert "usart_buffer_index1"

uint8_t Proteus_tx[40];                                                         // definiert "Proteus_tx"
uint8_t Proteus_rx[40];                                                         // definiert "Proteus_rx"
uint8_t payload_empfang[100];                                                   // definiert "payload_empfang"
uint8_t Proteus_block[100];                                                     // definiert "Proteus_block"
uint8_t Proteus_data[100];                                                      // definiert "Proteus_data"
uint8_t checksum = 0;                                                           // definiert "checksum"
uint8_t Start_Byte = 0;                                                         // definiert "Start_Byte"
uint8_t Command_Byte = 0;                                                       // definiert "Command_Byte"
uint8_t Length_Byte_0 = 0;                                                      // definiert "Length_Byte_0"
uint8_t Length_Byte_1 = 0;                                                      // definiert "Length_Byte_1"
uint8_t proteus_error_code = 0;                                                 // definiert "proteus_error_code"
uint8_t Proteus_RSSI = 0;                                                       // definiert "Proteus_RSSI"
uint8_t Connect_Response_error_code;                                            // definiert "Connect_Response_error_code"
uint8_t Connect_Response_Command_Indent;                                        // definiert "Connect_Response_Command_Indent"
uint8_t BTMAC_BackUp[13];                                                       // definiert "BTMAC_BackUp"
uint8_t Host_BTMAC[13];                                                         // definiert "Host_BTMAC"
uint16_t Length_raw = 0;                                                        // definiert "Length_raw"
bool Proteus_Response_Wait = false;                                             // definiert "Proteus_Response_Wait"
bool Proteus_Connect_Status = false;                                            // definiert "Proteus_Connect_Status"

bool Bluetooth_ConnectStatus_Initial = false;                                   // definiert "Bluetooth_ConnectStatus_Initial"
extern bool Bluetooth_ConnectStatus;                                            // definiert "Bluetooth_ConnectStatus"

/** Programm **************************************************/

void Proteus_Init(void){                                                // "Proteus_Init"
    //Reset_SetHigh();                                                  // setzt "Reset" auf 1      | Proteus Aktivieren
    //Wakeup_SetHigh();                                                 // setzt "Wakeup" auf 1     |

    __delay_ms(2000);                                                   // warte 2000ms
}                                                                       //

void Proteus_Write(uint8_t payload[100]){                               // "Proteus_Write"
    int i;                                                              // definiert "i"

    checksum = 0;                                                       // f�llt "checksum"
    Start_Byte = CMD_STX;                                               // f�llt "Start_Byte"
    Command_Byte = CMD_DATA_REQ;                                        // f�llt "Command_Byte"
    Length_Byte_0 = 0;                                                  // f�llt "Length_Byte_0"
    Length_Byte_1 = 0;                                                  // f�llt "Length_Byte_1"
    Length_raw = 0;                                                     // f�llt "Length_raw"

    Length_raw = strlen((char *)payload);                               // schreibt die L�nge von "payload" in "Length_raw"               | Formatierung der L�ngenangabe
    Length_Byte_0 = Length_raw;                                         // schreibt die ersten 8 byte von "Length_raw" in "Length_Byte_0"   |
    Length_Byte_1 = (Length_raw >> 8);                                  // schreibt die letzten 8 byte von "Length_raw" in "Length_Byte_1"  |

    sprintf((char *)Proteus_block, "%c%c%c%c%s",                        // schreibt "%c%c%c%c%s" in "Proteus_block"                         | Berechnung der CheckSumme
            Start_Byte,                                                 //                                                                  |
            Command_Byte,                                               //                                                                  |
            Length_Byte_0,                                              //                                                                  |
            Length_Byte_1,                                              //                                                                  |
            payload);                                                   //                                                                  |
    checksum = FillChecksum(&Proteus_block[0], (5 + Length_raw));       // schreibt das Ergibnis von "FillChecksum" in "checksum"           |

    sprintf((char *)Proteus_data, "%c%c%c%c%s%c",                       // schreibt "%c%c%c%c%s%c" in "Proteus_data"                        | Zusammensetzen der Nachricht
            Start_Byte,                                                 //                                                                  |
            Command_Byte,                                               //                                                                  |
            Length_Byte_0,                                              //                                                                  |
            Length_Byte_1,                                              //                                                                  |
            payload,                                                    //                                                                  |
            checksum);                                                  //                                                                  |

    for(i = 0; i < (5 + Length_raw); i++){                              //
        UART2_Write(Proteus_data[i]);                                   // schreibt "Proteus_data" an "UART2"
    }                                                                   //

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_TXCOMPLETE_RSP)){          // fragt "Proteus_Response_GetValue" mit "CMD_TXCOMPLETE_RSP" ab
            case Data_transmitted_successfully:                         // wenn "Data_transmitted_successfully"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Data_transmission_failed:                              // wenn "Data_transmitted_successfully"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //
    __delay_ms(10);                                                     // warte 10ms
}                                                                       //

void Proteus_Read(void){                                                // "Proteus_Read"
    uint8_t tempData = 0;                                               // definiert "tempData"
    uint8_t BTMAC[7];                                                   // definiert "BTMAC"
    uint8_t rssi = 0;                                                   // definiert "rssi"
    uint8_t CS_byte = 0;                                                // definiert "CS_byte"
    int i;                                                              // definiert "i"

    Length_raw = 0;                                                     // f�llt "Length_raw"
    Length_Byte_0 = 0;                                                  // f�llt "Length_Byte_0"
    Length_Byte_1 = 0;                                                  // f�llt "Length_Byte_1"

    if(UART2_IsRxReady() == true){                                      // wenn "UART2_IsRxReady" gleich "true" ist
        tempData = UART2_Read();                                        // kopiert "UART2_Read" in "tempData"
        if(tempData == CMD_STX){                                        // wenn "tempData" gleich "CMD_STX" ist
            tempData = UART2_Read();                                    // kopiert "UART2_Read" in "tempData"
            if(tempData == CMD_DATA_IND){                               // wenn "tempData" gleich "CMD_DATA_IND" ist
                Length_Byte_0 = UART2_Read();                           // kopiere "UART2_Read" in "Length_Byte_0"
                Length_Byte_1 = UART2_Read();                           // kopiert "UART2_Read" in "Length_Byte_1"
                Length_raw = (Length_Byte_1 << 8) + Length_Byte_0;      // setzt "Length_raw" aus "Length_Byte_1" und "Length_Byte_0" zusammen
                for(i = 0; i<6; i++){                                   // 6x wiederholen
                    tempData = UART2_Read();                            // kopiert "UART2_Read" in "tempData"
                    BTMAC[i] = tempData;                                // kopiert "tempData" in "BTMAC" poisition "i"
                }                                                       //
                tempData = UART2_Read();                                // kopiert "UART2_Read" in "tempData"
                rssi = tempData;                                        // kopiert
                for(i = 0; i<(Length_raw - 7); i++){                    // solange "Length_raw" -7 kleiner ist als "i"
                    tempData = UART2_Read();                            // kopiert "UART2_Read" in "tempData"
                    payload_empfang[i] = tempData;                      // kopiert "tempData" in "payload_empfang" poisition "i"
                }                                                       //
                tempData = UART2_Read();                                // kopiert "UART2_Read" in "tempData"
                CS_byte = tempData;                                     // kopiert "tempData" in "CS_byte"

                command_execute_std(payload_empfang);                   // rufe "command_execute_std" mit "payload_empfang" auf

            }else if(tempData == CMD_CHANNELOPEN_RSP){                  // sonst wenn "tempData" gleich "CMD_CHANNELOPEN_RSP" ist
                Length_Byte_0 = UART2_Read();                           // kopiere "UART2_Read" in "Length_Byte_0"
                Length_Byte_1 = UART2_Read();                           // kopiert "UART2_Read" in "Length_Byte_1"
                Length_raw = (Length_Byte_1 << 8) + Length_Byte_0;      // setzt "Length_raw" aus "Length_Byte_1" und "Length_Byte_0" zusammen

                for(i = 0; i<Length_raw; i++){                          // solange "Length_raw" kleiner ist als "i"
                    tempData = UART2_Read();                            // kopiert "UART2_Read" in "tempData"
                    payload_empfang[i] = tempData;                      // kopiert "tempData" in "payload_empfang" poisition "i"
                }                                                       //

                tempData = UART2_Read();                                // kopiert "UART2_Read" in "tempData"
                CS_byte = tempData;                                     // kopiert "tempData" in "CS_byte"

                switch(payload_empfang[0]){                             // fragt "payload_empfang" position "0" ab
                    case Success:                                       // wenn "Success"
                        Bluetooth_ConnectStatus = true;                 // setzt "Bluetooth_ConnectStatus" auf "true"
                        System_Status_SetHigh();                        // setzt "System_Status" auf ON
                        break;                                          // Fertig
                    default:                                            // sonst
                        Bluetooth_ConnectStatus = false;                // setzt "Bluetooth_ConnectStatus" auf "false"
                        System_Status_SetLow();                         // setzt "System_Status" auf OFF
                        break;                                          // Fertig
                }                                                       //

            }else if(tempData == CMD_DISCONNECT_IND &&                  // sonst wenn "tempData" gleich "CMD_DISCONNECT_IND" ist
                     Proteus_Connect_Status == true){                   // und "Proteus_Connect_Status" gleich "true" ist
                Length_Byte_0 = UART2_Read();                           // kopiere "UART2_Read" in "Length_Byte_0"
                Length_Byte_1 = UART2_Read();                           // kopiert "UART2_Read" in "Length_Byte_1"
                Length_raw = (Length_Byte_1 << 8) + Length_Byte_0;      // setzt "Length_raw" aus "Length_Byte_1" und "Length_Byte_0" zusammen

                for(i = 0; i<Length_raw; i++){                          // solange "Length_raw" kleiner ist als "i"
                    tempData = UART2_Read();                            // kopiert "UART2_Read" in "tempData"
                    payload_empfang[i] = tempData;                      // kopiert "tempData" in "payload_empfang" poisition "i"
                }                                                       //

                tempData = UART2_Read();                                // kopiert "UART2_Read" in "tempData"
                CS_byte = tempData;                                     // kopiert "tempData" in "CS_byte"

                switch(payload_empfang[0]){                             // fragt "payload_empfang" position "0" ab
                    case Connection_timeout:                            // wenn "Connection_timeout"
                        Bluetooth_ConnectStatus = false;                // setzt "Bluetooth_ConnectStatus" auf "false"
                        System_Status_SetLow();                         // setzt "System_Status" auf OFF
                        if(Bluetooth_ConnectStatus_Initial == true){    // wenn "Bluetooth_ConnectStatus_Initial" gleich "true" ist
                            Proteus_Connect((uint8_t *)BTMAC_BackUp);   // Verbinden mit BTMAC_BackUp
                        }                                               //
                        break;                                          // Fertig
                    case User_terminated_connection:                    // wenn "User_terminated_connection"
                        Bluetooth_ConnectStatus = false;                // setzt "Bluetooth_ConnectStatus" auf "false"
                        System_Status_SetLow();                         // setzt "System_Status" auf OFF
                        if(Bluetooth_ConnectStatus_Initial == true){    // wenn "Bluetooth_ConnectStatus_Initial" gleich "true" ist
                            Proteus_Connect((uint8_t *)BTMAC_BackUp);   // Verbinden mit BTMAC_BackUp
                        }                                               //
                        break;                                          // Fertig
                }                                                       //

            }else if(tempData == CMD_DISCONNECT_IND &&                  // sonst wenn "tempData" gleich "CMD_DISCONNECT_IND" ist
                     Proteus_Connect_Status == false){                  // und "Proteus_Connect_Status" gleich "false" ist
                Length_Byte_0 = UART2_Read();                           // kopiere "UART2_Read" in "Length_Byte_0"
                Length_Byte_1 = UART2_Read();                           // kopiert "UART2_Read" in "Length_Byte_1"
                Length_raw = (Length_Byte_1 << 8) + Length_Byte_0;      // setzt "Length_raw" aus "Length_Byte_1" und "Length_Byte_0" zusammen

                for(i = 0; i<Length_raw; i++){                          // solange "Length_raw" kleiner ist als "i"
                    tempData = UART2_Read();                            // kopiert "UART2_Read" in "tempData"
                    payload_empfang[i] = tempData;                      // kopiert "tempData" in "payload_empfang" poisition "i"
                }                                                       //

                tempData = UART2_Read();                                // kopiert "UART2_Read" in "tempData"
                CS_byte = tempData;                                     // kopiert "tempData" in "CS_byte"

                switch(payload_empfang[0]){                             // fragt "payload_empfang" position "0" ab
                    case Connection_timeout:                            // wenn "Connection_timeout"
                        Bluetooth_ConnectStatus = false;                // setzt "Bluetooth_ConnectStatus" auf "false"
                        System_Status_SetLow();                         // setzt "System_Status" auf OFF
                        break;                                          // Fertig
                    case User_terminated_connection:                    // wenn "User_terminated_connection"
                        Bluetooth_ConnectStatus = false;                // setzt "Bluetooth_ConnectStatus" auf "false"
                        System_Status_SetLow();                         // setzt "System_Status" auf OFF
                        break;                                          // Fertig
                }                                                       //
            }                                                           //
        }                                                               //
    }                                                                   //
}                                                                       //

void Proteus_SetDeviceName(uint8_t DeviceName[30]){                     // "Proteus_SetDeviceName"
    int i;                                                              // definiert "i"

    checksum = 0;                                                       // f�llt "checksum"
    Start_Byte = CMD_STX;                                               // f�llt "Start_Byte"
    Command_Byte = CMD_SET_REQ;                                         // f�llt "Command_Byte"
    Length_Byte_0 = 0;                                                  // f�llt "Length_Byte_0"
    Length_Byte_1 = 0;                                                  // f�llt "Length_Byte_1"
    Length_raw = 0;                                                     // f�llt "Length_raw"

    Length_raw = strlen((char *)DeviceName);                            // schreibt die L�nge von "DeviceName" in "Length_raw"              | Formatierung der L�ngenangabe
    Length_raw = Length_raw + 1;                                        // "Length_raw" + 1                                                 |
    Length_Byte_0 = Length_raw;                                         // schreibt die ersten 8 byte von "Length_raw" in "Length_Byte_0"   |
    Length_Byte_1 = (Length_raw >> 8);                                  // schreibt die letzten 8 byte von "Length_raw" in "Length_Byte_1"  |

    sprintf((char *)Proteus_block, "%c%c%c%c%c%s",                      // schreibt "%c%c%c%c%c%s" in "Proteus_block"                       | Berechnung der CheckSumme
            Start_Byte,                                                 //                                                                  |
            Command_Byte,                                               //                                                                  |
            Length_Byte_0,                                              //                                                                  |
            Length_Byte_1,                                              //                                                                  |
            Start_Byte,                                                 //                                                                  |
            DeviceName);                                                //                                                                  |
    checksum = FillChecksum(&Proteus_block[0], (5 + Length_raw));       // schreibt das Ergibnis von "FillChecksum" in "checksum"           |

    sprintf((char *)Proteus_data, "%c%c%c%c%c%s%c",                     // schreibt "%c%c%c%c%c%s%c" in "Proteus_data"                      | Zusammensetzen der Nachricht
            Start_Byte,                                                 //                                                                  |
            Command_Byte,                                               //                                                                  |
            Length_Byte_0,                                              //                                                                  |
            Length_Byte_1,                                              //                                                                  |
            Start_Byte,                                                 //                                                                  |
            DeviceName,                                                 //                                                                  |
            checksum);                                                  //                                                                  |

    for(i = 0; i < (5 + Length_raw); i++){                              //
        UART2_Write(Proteus_data[i]);                                   // schreibt "Proteus_data" an "UART2"
    }                                                                   //

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_GETSTATE_CNF)){            // fragt "Proteus_Response_GetValue" mit "CMD_GETSTATE_CNF" ab
            case No_role_No_action:                                     // wenn "No_role_No_action"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Peripheral_Idle:                                       // wenn "Peripheral_Idle"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Central_Scanning:                                      // wenn "Central_Scanning"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Connected:                                             // wenn "Connected"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case CMD_Sleep:                                             // wenn "CMD_Sleep"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Direct_test_mode:                                      // wenn "Direct_test_mode"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Direct_test_mode_DTM:                                  // wenn "Direct_test_mode_DTM"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //

    Proteus_clear();                                                    // ruft "Proteus_clear" auf
    __delay_ms(200);                                                    // warte 200ms
}                                                                       //

bool Proteus_Connect(uint8_t BTMAC[13]){                                        // "Proteus_Connect"
    uint8_t BTMAC_hex[7];                                                       // definiert "BTMAC_hex"
    int i;                                                                      // definiert "i"
    int Connect_intervall = 19;                                                  // definiert "Connect_intervall"
    bool ReConnected_intervall = true;                                          // definiert "ReConnected_intervall"

    for(i=0; i<13; i++){                                                        // wenn "i" kleiner ist als "13"
        if(BTMAC[i] <= 0x7a && BTMAC[i] >= 0x61){                               // wenn "BTMAC" position "i" zwischen ASCII "a" und "z" ist
            BTMAC[i] = BTMAC[i] - 0x20;                                         // "BTMAC" position "i" - "0x20"
        }                                                                       //
        BTMAC_BackUp[i] = BTMAC[i];                                             // schreibt "BTMAC" position "i" in "BTMAC_BackUp" position "i"
    }                                                                           //
    Proteus_Connect_Status = true;                                              // setzt "Proteus_Connect_Status" auf "true"

    while(ReConnected_intervall == true){                                       // solange "ReConnected_intervall" gleich "true" ist
        if(Connect_intervall <= Proteus_Connect_intervall_Timeout){             // wenn "Connect_intervall" kleiner gleich "Proteus_Connect_intervall_Timeout" ist
           ReConnected_intervall = true;                                        // setzt "ReConnected_intervall" auf "true"
           Connect_intervall++;                                                 // "Connect_intervall" + 1
           Bluetooth_ConnectStatus = true;                                      // setzt "Bluetooth_ConnectStatus" auf "true"
           Bluetooth_ConnectStatus_Initial = true;                              // setzt "Bluetooth_ConnectStatus_Initial" auf "true"
        }else{                                                                  // sonst
            ReConnected_intervall = false;                                      // setzt "ReConnected_intervall" auf "false"
            return false;                                                       // gibt "false" zur�ckv
            Bluetooth_ConnectStatus = false;                                    // setzt "Bluetooth_ConnectStatus" auf "false"
            Bluetooth_ConnectStatus_Initial = false;                            // setzt "Bluetooth_ConnectStatus_Initial" auf "false"
        }                                                                       //

        checksum = 0;                                                           // f�llt "checksum"
        Start_Byte = CMD_STX;                                                   // f�llt "Start_Byte"
        Command_Byte = CMD_CONNECT_REQ;                                         // f�llt "Command_Byte"
        Length_Byte_0 = 0;                                                      // f�llt "Length_Byte_0"
        Length_Byte_1 = 0;                                                      // f�llt "Length_Byte_1"
        Length_raw = 0;                                                         // f�llt "Length_raw"

        for(i=0; i<6; i++){                                                     // wiederhole so lange wie "i" kleiner als "6" ist
            BTMAC_hex[i] = 0;                                                   // setzt "BTMAC_hex" position "i" auf "0"
            BTMAC_hex[i] = (BTMAC[i*2] <= '9' ?  BTMAC[i*2] - '0' : (BTMAC[i*2] - 'A' + 10)) * 16;
            BTMAC_hex[i] += BTMAC[(i*2)+1] <= '9' ?  BTMAC[(i*2)+1] - '0' : (BTMAC[(i*2)+1] - 'A' + 10);
        }                                                                       //

        Length_raw = 6;                                                         // schreibt die L�nge von "6" in "Length_raw"                     | Formatierung der L�ngenangabe
        Length_Byte_0 = Length_raw;                                             // schreibt die ersten 8 byte von "Length_raw" in "Length_Byte_0"   |
        Length_Byte_1 = (Length_raw >> 8);                                      // schreibt die letzten 8 byte von "Length_raw" in "Length_Byte_1"  |

        sprintf((char *)Proteus_block, "%c%c%c%c",                              // schreibt "%c%c%c%c" in "Proteus_block"                           | Berechnung der CheckSumme
                Start_Byte,                                                     //                                                                  |
                Command_Byte,                                                   //                                                                  |
                Length_Byte_0,                                                  //                                                                  |
                Length_Byte_1);                                                 //                                                                  |
        for(i=0; i<6; i++){                                                     // wiederhole so lange wie "i" kleiner als "6" ist                  |
            Proteus_block[4+i] = BTMAC_hex[i];                                  // setzt "Proteus_block" position "i" + 4 auf "BTMAC_hex" position "i"|
        }                                                                       //                                                                  |
        checksum = FillChecksum(&Proteus_block[0], (5 + Length_raw));           // schreibt das Ergibnis von "FillChecksum" in "checksum"           |

        sprintf((char *)Proteus_data, "%c%c%c%c",                               // schreibt "%c%c%c%c" in "Proteus_data"                            | Zusammensetzen der Nachricht
                Start_Byte,                                                     //                                                                  |
                Command_Byte,                                                   //                                                                  |
                Length_Byte_0,                                                  //                                                                  |
                Length_Byte_1);                                                 //                                                                  |
        for(i=0; i<6; i++){                                                     // wiederhole so lange wie "i" kleiner als "6" ist                  |
            Proteus_data[4+i] = BTMAC_hex[i];                                   // setzt "Proteus_data" position "i" + 4 auf "BTMAC_hex" position "i"|
        }                                                                       //                                                                  |
        Proteus_data[10] = checksum;                                            // schreibt "checksum" in "Proteus_data" position "10"              |

        for(i = 0; i < (5 + Length_raw); i++){                                  //
            UART2_Write(Proteus_data[i]);                                       // schreibt "Proteus_data" an "UART2"
        }                                                                       //

        Proteus_Response_Wait = false;                                          // setzt "Proteus_Response_Wait" auf "false"
        while(Proteus_Response_Wait == false){                                  // solange "Proteus_Response_Wait" gleich "false" ist
            while(Proteus_Connect_Response_GetValue() == false);                // solange "Proteus_Connect_Response_GetValue" gleich "false" ist
            if(Connect_Response_Command_Indent == CMD_CHANNELOPEN_RSP &&        // wenn "Connect_Response_Command_Indent" gleich "CMD_CHANNELOPEN_RSP" ist
               Connect_Response_error_code == Success){                         // und "Connect_Response_error_code" gleich "Success" ist
                Proteus_clear();                                                // ruft "Proteus_clear" auf
                memset(BTMAC_hex, 0, sizeof(BTMAC_hex));                        // l?scht "BTMAC_hex"
                Connect_Response_error_code = Return_fehler;                    // setzt "Connect_Response_error_code" auf "Return_fehler"
                __delay_ms(1000);                                               // warte 1000ms
                Bluetooth_ConnectStatus = true;                                 // setzt "Bluetooth_ConnectStatus" auf "true"
                Bluetooth_ConnectStatus_Initial = true;                         // setzt "Bluetooth_ConnectStatus_Initial" auf "true"
                System_Status_SetHigh();                                        // setzt "System_Status" auf ON
                return true;                                                    // gibt "true" zur�ck
            }else if(Connect_Response_Command_Indent == CMD_DISCONNECT_IND){    // sonst wenn "Connect_Response_Command_Indent" gleich "CMD_DISCONNECT_IND" ist
                switch(Connect_Response_error_code){                            // fragt "Connect_Response_error_code" ab
                    case Connection_timeout:                                    // wenn "Connection_timeout"
                        ReConnected_intervall = true;                           // setzt "ReConnected_intervall" auf "true"
                        Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                        break;                                                  // Fertig
                    case User_terminated_connection:                            // wenn "User_terminated_connection"
                        ReConnected_intervall = true;                           // setzt "ReConnected_intervall" auf "true"
                        Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                        break;                                                  // Fertig
                    case Host_terminated_connection:                            // wenn "Host_terminated_connection"
                        ReConnected_intervall = true;                           // setzt "ReConnected_intervall" auf "true"
                        Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                        break;                                                  // Fertig
                    case Connection_interval_unacceptable:                      // wenn "Connection_interval_unacceptable"
                        ReConnected_intervall = true;                           // setzt "ReConnected_intervall" auf "true"
                        Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                        break;                                                  // Fertig
                    case MIC_failure:                                           // wenn "MIC_failure"
                        ReConnected_intervall = true;                           // setzt "ReConnected_intervall" auf "true"
                        Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                        break;                                                  // Fertig
                    case Connection_setup_failed:                               // wenn "Connection_setup_failed"
                        ReConnected_intervall = true;                           // setzt "ReConnected_intervall" auf "true"
                        Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                        break;                                                  // Fertig
                    default:                                                    // sonst
                        ReConnected_intervall = true;                           // setzt "ReConnected_intervall" auf "true"
                        Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                        break;                                                  // Fertig
                }                                                               //
            }else if(Connect_Response_Command_Indent == CMD_CONNECT_IND &&      // wenn "Connect_Response_Command_Indent" gleich "CMD_CONNECT_IND" ist
                     Connect_Response_error_code == Connection_failed){         // und "Connect_Response_error_code" gleich "Connection_failed" ist
                ReConnected_intervall = true;                                   // setzt "ReConnected_intervall" auf "true"
                Proteus_Response_Wait = true;                                   // setzt "Proteus_Response_Wait" auf "true"
            }else{                                                              // sonst
                ReConnected_intervall = false;                                  // setzt "ReConnected_intervall" auf "false"
            }                                                                   //
        }                                                                       //
        if(ReConnected_intervall == true && Proteus_Response_Wait == true){     // wenn "ReConnected_intervall" gleich "true" ist und "Proteus_Response_Wait" gleich "true" ist
            Proteus_Restart();                                                  // ruft "Proteus_Restart" auf
            __delay_ms(2000);                                                   // wartet 2000ms
        }                                                                       //
    }                                                                           //
    return false;                                                               // gibt "false" zur�ck
}                                                                               //

void Proteus_SetPasskey(uint8_t passkey[7]){                            // "Proteus_SetPasskey"
    uint8_t payload[15];                                                // definiert "payload"

    Proteus_Deletebonds();                                              // ruft "Proteus_Deletebonds" auf
    Proteus_SecurityMode(SecurityMode_Passkey);                         // ruft "Proteus_SecurityMode" mit "SecurityMode_Passkey" auf

    memset(payload, 0, sizeof(payload));                                // l?scht "securitymode"
    payload[0] = 0x12;                                                  // schreibt "0x12" in "payload" position "0"
    payload[1] = passkey[0];                                            // schreibt "passkey" position "0" in "payload" position "1"
    payload[2] = passkey[1];                                            // schreibt "passkey" position "1" in "payload" position "2"
    payload[3] = passkey[2];                                            // schreibt "passkey" position "2" in "payload" position "3"
    payload[4] = passkey[3];                                            // schreibt "passkey" position "3" in "payload" position "4"
    payload[5] = passkey[4];                                            // schreibt "passkey" position "4" in "payload" position "5"
    payload[6] = passkey[5];                                            // schreibt "passkey" position "5" in "payload" position "6"

    Proteus_Command(CMD_SET_REQ,payload);                               // ruft "Proteus_Command" mit "CMD_SET_REQ" und "payload" auf

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_SET_CNF)){                 // fragt "Proteus_Response_GetValue" mit "CMD_SET_CNF" ab
            case Request_received:                                      // wenn "Request_received"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Serious_error:                                         // wenn "Serious_error"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Operation_failed:                                      // wenn "Operation_failed"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Operation_not_permitted:                               // wenn "Operation_not_permitted"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //
    __delay_ms(1000);                                                   // warte 1000ms
}                                                                       //

void Proteus_Factoryreset(void){                                        // "Proteus_Factoryreset"
    Proteus_Command(CMD_FACTORYRESET_REQ,0);                            // ruft "Proteus_Command" mit "CMD_FACTORYRESET_REQ" und "0" auf

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_FACTORYRESET_CNF)){        // fragt "Proteus_Response_GetValue" mit "CMD_FACTORYRESET_CNF" ab
            case Request_received:                                      // wenn "Request_received"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Operation_failed:                                      // wenn "Operation_failed"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Operation_not_permitted:                               // wenn "Operation_not_permitted"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //
    __delay_ms(2000);                                                   // warte 2000ms
}                                                                       //

void Proteus_Deletebonds(void){                                         // "Proteus_Deletebonds"
    Proteus_Command(CMD_DELETEBONDS_REQ,0);                             // ruft "Proteus_Command" mit "CMD_DELETEBONDS_REQ" und "0" auf

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_DELETEBONDS_CNF)){         // fragt "Proteus_Response_GetValue" mit "CMD_DELETEBONDS_CNF" ab
            case Request_received:                                      // wenn "Request_received"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Operation_failed:                                      // wenn "Operation_failed"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Operation_not_permitted:                               // wenn "Operation_not_permitted"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //
    __delay_ms(200);                                                    // warte 200ms
}                                                                       //

void Proteus_Phyupdate(void){                                           // "Proteus_Phyupdate"
    uint8_t payload[2];                                                 // definiert "payload"

    memset(payload, 0, sizeof(payload));                                // l?scht "payload"
    payload[0] = 0x01;                                                  // schreibt "0x01" in "payload" position "0"
    Proteus_Command(CMD_PHYUPDATE_REQ,payload);                         // ruft "Proteus_Command" mit "CMD_PHYUPDATE_REQ" und "payload" auf

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_PHYUPDATE_CNF)){           // fragt "Proteus_Response_GetValue" mit "CMD_PHYUPDATE_CNF" ab
            case Request_received:                                      // wenn "Request_received"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Operation_failed:                                      // wenn "Operation_failed"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Operation_not_permitted:                               // wenn "Operation_not_permitted"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //
    __delay_ms(200);                                                    // warte 200ms
}                                                                       //

void Proteus_Disconnect(void){                                          // "Proteus_Disconnect"
    Proteus_Command(CMD_DISCONNECT_REQ,0);                              // ruft "Proteus_Command" mit "CMD_DISCONNECT_REQ" und "0" auf

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_DISCONNECT_IND)){          // fragt "Proteus_Response_GetValue" mit "CMD_DISCONNECT_IND" ab
            case Connection_timeout:                                    // wenn "Connection_timeout"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case User_terminated_connection:                            // wenn "User_terminated_connection"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Host_terminated_connection:                            // wenn "Host_terminated_connection"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Connection_interval_unacceptable:                      // wenn "Connection_interval_unacceptable"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case MIC_failure:                                           // wenn "MIC_failure"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Connection_setup_failed:                               // wenn "Connection_setup_failed"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //
    __delay_ms(1500);                                                   // wartet 1500ms
}                                                                       //

void Proteus_SecurityMode(uint8_t modus){                               // "Proteus_SecurityMode"
    uint8_t securitymode[5];                                            // definiert "securitymode"
    bool status = false;                                                // definiert "status"
    int i;                                                              // definiert "i"

    memset(securitymode, 0, sizeof(securitymode));                      // l?scht "securitymode"
    Proteus_clear();                                                    // ruft "Proteus_clear" auf
    switch(modus){                                                      // fragt "modus" ab
        case SecurityMode_none:                                         // wenn "SecurityMode_none"
            securitymode[0] = 0x0C;                                     // schreibt "0x0C" in "securitymode"       | ""
            securitymode[1] = 0x00;                                     // schreibt "0x00" in "securitymode"       | ""
            status = true;                                              // setzt "status" auf "true"
            break;                                                      // Fertig
        case SecurityMode_JustWorks:                                    // wenn "SecurityMode_JustWorks"
            securitymode[0] = 0x0C;                                     // schreibt "0x0C" in "securitymode"       | ""
            securitymode[1] = 0x02;                                     // schreibt "0x02" in "securitymode"       | ""
            status = true;                                              // setzt "status" auf "true"
            break;                                                      // Fertig
        case SecurityMode_Passkey:                                      // wenn "SecurityMode_Passkey"
            securitymode[0] = 0x0c;                                     // schreibt "0x0c" in "securitymode"       | ""
            securitymode[1] = 0x03;                                     // schreibt "0x03" in "securitymode"       | ""
            status = true;                                              // setzt "status" auf "true"
            Proteus_Command(CMD_SET_REQ,securitymode);                  // ruft "Proteus_Command" mit "CMD_SET_REQ" und "securitymode" auf
            break;                                                      // Fertig
    }                                                                   //
    if(status == true){                                                 // wenn "status" gleich "true" ist
        checksum = 0;                                                   // f�llt "checksum"
        Start_Byte = CMD_STX;                                           // f�llt "Start_Byte"
        Command_Byte = CMD_SET_REQ;                                     // f�llt "Command_Byte"
        Length_Byte_0 = 0;                                              // f�llt "Length_Byte_0"
        Length_Byte_1 = 0;                                              // f�llt "Length_Byte_1"
        Length_raw = 0;                                                 // f�llt "Length_raw"

        Length_raw = 2;                                                 // schreibt die L�nge von "2" in "Length_raw"                     | Formatierung der L�ngenangabe
        Length_Byte_0 = Length_raw;                                     // schreibt die ersten 8 byte von "Length_raw" in "Length_Byte_0"   |
        Length_Byte_1 = (Length_raw >> 8);                              // schreibt die letzten 8 byte von "Length_raw" in "Length_Byte_1"  |

        sprintf((char *)Proteus_block, "%c%c%c%c",                      // schreibt "%c%c%c%c" in "Proteus_block"                           | Berechnung der CheckSumme
                Start_Byte,                                             //                                                                  |
                Command_Byte,                                           //                                                                  |
                Length_Byte_0,                                          //                                                                  |
                Length_Byte_1);                                         //                                                                  |
        for(i=0; i<2; i++){                                             // wiederhole so lange wie "i" kleiner als "2" ist                  |
            Proteus_block[4+i] = securitymode[i];                       // setzt "Proteus_block" position "i" + 4 auf "securitymode" position "i"|
        }                                                               //                                                                  |
        checksum = FillChecksum(&Proteus_block[0], (5 + Length_raw));   // schreibt das Ergibnis von "FillChecksum" in "checksum"           |

        sprintf((char *)Proteus_data, "%c%c%c%c",                       // schreibt "%c%c%c%c" in "Proteus_data"                            | Zusammensetzen der Nachricht
                Start_Byte,                                             //                                                                  |
                Command_Byte,                                           //                                                                  |
                Length_Byte_0,                                          //                                                                  |
                Length_Byte_1);                                         //                                                                  |
        for(i=0; i<2; i++){                                             // wiederhole so lange wie "i" kleiner als "2" ist                  |
            Proteus_data[4+i] = securitymode[i];                        // setzt "Proteus_block" position "i" + 4 auf "securitymode" position "i"|
        }                                                               //                                                                  |
        Proteus_data[6] = checksum;                                     // schreibt "checksum" in "Proteus_data" position "6"               |

        for(i = 0; i < (5 + Length_raw); i++){                          //
            UART2_Write(Proteus_data[i]);                               // schreibt "Proteus_data" an "UART2"
        }                                                               //
    }                                                                   //

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_GETSTATE_CNF)){            // fragt "Proteus_Response_GetValue" mit "CMD_GETSTATE_CNF" ab
            case No_role_No_action:                                     // wenn "No_role_No_action"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Peripheral_Idle:                                       // wenn "Peripheral_Idle"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Central_Scanning:                                      // wenn "Central_Scanning"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Connected:                                             // wenn "Connected"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case CMD_Sleep:                                             // wenn "CMD_Sleep"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Direct_test_mode:                                      // wenn "Direct_test_mode"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Direct_test_mode_DTM:                                  // wenn "Direct_test_mode_DTM"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //
    Proteus_clear();                                                    // ruft "Proteus_clear" auf
    memset(securitymode, 0, sizeof(securitymode));                      // l?scht "securitymode"
    __delay_ms(200);                                                    // wartet 200ms
}                                                                       //

void Proteus_MAC_GetValue(void){                                        // "Proteus_MAC_GetValue"
    int i;                                                              // definiert "i"

    Proteus_data[0] = 0x02;                                             // schreibt "0x02" in "Proteus_data" position "0"
    Proteus_data[1] = CMD_GET_REQ;                                      // schreibt "CMD_GET_REQ" in "Proteus_data" position "1"
    Proteus_data[2] = 0x01;                                             // schreibt "0x01" in "Proteus_data" position "2"
    Proteus_data[3] = 0x00;                                             // schreibt "0x00" in "Proteus_data" position "3"
    Proteus_data[4] = 0x04;                                             // schreibt "0x04" in "Proteus_data" position "4"
    Proteus_data[5] = 0x17;                                             // schreibt "0x17" in "Proteus_data" position "5"

    for(i = 0; i < 6; i++){                                             // 6 widerholungen
        UART2_Write(Proteus_data[i]);                                   // schreibt "Proteus_data" an "UART2"
    }                                                                   //

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_GET_CNF)){                 // fragt "Proteus_Response_GetValue" mit "CMD_GET_CNF" ab
            case Request_received:                                      // wenn "Request_received"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                //sprintf((char *)Host_BTMAC, "%02x%02x%02x%02x%02x%02x",   // schreibt "%02x%02x%02x%02x%02x%02x" in "Host_BTMAC"
                sprintf((char *)Host_BTMAC, "%02X:%02X:%02X:%02X:%02X:%02X",// schreibt "%02X:%02X:%02X:%02X:%02X:%02X" in "Host_BTMAC"
                                                    payload_empfang[6], //
                                                    payload_empfang[5], //
                                                    payload_empfang[4], //
                                                    payload_empfang[3], //
                                                    payload_empfang[2], //
                                                    payload_empfang[1]);//
                break;                                                  // Fertig
            case Operation_failed:                                      // wenn "Operation_failed"
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
            case Operation_not_permitted:                               // wenn "Operation_not_permitted"
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //

    Proteus_clear();                                                    // ruft "Proteus_clear" auf
    __delay_ms(100);                                                    // warte 100ms
}                                                                       //

void Proteus_SecurityMode_GetValue(void){                               // "Proteus_SecurityMode_GetValue"
    int i;                                                              // definiert "i"

    Proteus_data[0] = 0x02;                                             // schreibt "0x02" in "Proteus_data" position "0"
    Proteus_data[1] = CMD_GET_REQ;                                      // schreibt "CMD_GET_REQ" in "Proteus_data" position "1"
    Proteus_data[2] = 0x01;                                             // schreibt "0x01" in "Proteus_data" position "2"
    Proteus_data[3] = 0x00;                                             // schreibt "0x00" in "Proteus_data" position "3"
    Proteus_data[4] = 0x0C;                                             // schreibt "0x0C" in "Proteus_data" position "4"
    Proteus_data[5] = 0x1F;                                             // schreibt "0x1F" in "Proteus_data" position "5"

    for(i = 0; i < 6; i++){                                             // 6 widerholungen
        UART2_Write(Proteus_data[i]);                                   // schreibt "Proteus_data" an "UART2"
    }                                                                   //

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_GET_CNF)){                 // fragt "Proteus_Response_GetValue" mit "CMD_GET_CNF" ab
            case Request_received:                                      // wenn "Request_received"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Operation_failed:                                      // wenn "Operation_failed"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Operation_not_permitted:                               // wenn "Operation_not_permitted"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //
    Proteus_clear();                                                    // ruft "Proteus_clear" auf
    __delay_ms(200);                                                    // warte 200ms
}                                                                       //

void Proteus_Restart(void){                                             // "Proteus_Restart"
    Proteus_Command(CMD_GETSTATE_REQ,0);                                // ruft "Proteus_Command" mit "CMD_GETSTATE_REQ" und "0" auf

    Proteus_Response_Wait = false;                                      // setzt "Proteus_Response_Wait" auf "false"
    while(Proteus_Response_Wait == false){                              // solange "Proteus_Response_Wait" gleich "false" ist
        switch(Proteus_Response_GetValue(CMD_GETSTATE_CNF)){            // fragt "Proteus_Response_GetValue" mit "CMD_GETSTATE_CNF" ab
            case No_role_No_action:                                     // wenn "No_role_No_action"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Peripheral_Idle:                                       // wenn "Peripheral_Idle"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Central_Scanning:                                      // wenn "Central_Scanning"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Connected:                                             // wenn "Connected"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case CMD_Sleep:                                             // wenn "CMD_Sleep"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Direct_test_mode:                                      // wenn "Direct_test_mode"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            case Direct_test_mode_DTM:                                  // wenn "Direct_test_mode_DTM"
                Proteus_Response_Wait = true;                           // setzt "Proteus_Response_Wait" auf "true"
                break;                                                  // Fertig
            default:                                                    // sonst
                Proteus_Response_Wait = false;                          // setzt "Proteus_Response_Wait" auf "false"
                break;                                                  // Fertig
        }                                                               //
    }                                                                   //
    Proteus_clear();                                                    // ruft "Proteus_clear" auf
    __delay_ms(100);                                                    // warte 100ms
}                                                                       //

void Proteus_Command(char Command, uint8_t payload[50]){                // "Proteus_Command"
    int i;                                                              // definiert "i"

    checksum = 0;                                                       // f�llt "checksum"
    Start_Byte = CMD_STX;                                               // f�llt "Start_Byte"
    Command_Byte = Command;                                             // f�llt "Command_Byte"
    Length_Byte_0 = 0;                                                  // f�llt "Length_Byte_0"
    Length_Byte_1 = 0;                                                  // f�llt "Length_Byte_1"
    Length_raw = 0;                                                     // f�llt "Length_raw"

    Length_raw = strlen((char *)payload);                               // schreibt die L�nge von "payload" in "Length_raw"               | Formatierung der L�ngenangabe
    Length_Byte_0 = Length_raw;                                         // schreibt die ersten 8 byte von "Length_raw" in "Length_Byte_0"   |
    Length_Byte_1 = (Length_raw >> 8);                                  // schreibt die letzten 8 byte von "Length_raw" in "Length_Byte_1"  |

    sprintf((char *)Proteus_block, "%c%c%c%c%s",                        // schreibt "%c%c%c%c%s" in "Proteus_block"                         | Berechnung der CheckSumme
            Start_Byte,                                                 //                                                                  |
            Command_Byte,                                               //                                                                  |
            Length_Byte_0,                                              //                                                                  |
            Length_Byte_1,                                              //                                                                  |
            payload);                                                   //                                                                  |
    checksum = FillChecksum(&Proteus_block[0], (5 + Length_raw));       // schreibt das Ergibnis von "FillChecksum" in "checksum"           |

    sprintf((char *)Proteus_data, "%c%c%c%c%s%c",                       // schreibt "%c%c%c%c%s%c" in "Proteus_data"                        | Zusammensetzen der Nachricht
            Start_Byte,                                                 //                                                                  |
            Command_Byte,                                               //                                                                  |
            Length_Byte_0,                                              //                                                                  |
            Length_Byte_1,                                              //                                                                  |
            payload,                                                    //                                                                  |
            checksum);                                                  //                                                                  |

    for(i = 0; i < (5 + Length_raw); i++){                              //
        UART2_Write(Proteus_data[i]);                                   // schreibt "Proteus_data" an "UART2"
    }                                                                   //

    Proteus_clear();                                                    // ruft "Proteus_clear" auf
}                                                                       //

uint8_t FillChecksum(uint8_t* pArray, uint16_t length){                                                         // "FillChecksum"
    bool ret = false;                                                                                           // definiert "ret"
    uint8_t checksum = 0;                                                                                       // definiert "checksum"
    uint16_t payload_length = 0;                                                                                // definiert "payload_length"
    uint16_t i = 0;                                                                                             // definiert "i"

    if((length >= LENGTH_CMD_OVERHEAD) && (pArray[0] == CMD_STX)){                                              //
        checksum = (uint8_t)0;                                                                                  // schreibt "0" in "checksum"
        payload_length = (uint16_t) (pArray[CMD_POSITION_LENGTH_MSB] << 8) + pArray[CMD_POSITION_LENGTH_LSB];   //
        i = 0;                                                                                                  // schreibt "0" in "i"
        for(i = 0; i < (payload_length + LENGTH_CMD_OVERHEAD_WITHOUT_CRC); i++){                                //
            checksum ^= pArray[i];                                                                              //
        }                                                                                                       //
        pArray[payload_length + LENGTH_CMD_OVERHEAD_WITHOUT_CRC] = checksum;                                    //
        ret = true;                                                                                             // schreibt "true" in "ret"
    }                                                                                                           //
    return checksum;                                                                                            // gibt "checksum" zur�ck
}

void Proteus_clear(void){                                                       // "Proteus_clear"
    memset(Proteus_data, 0, sizeof(Proteus_data));                              // l?scht "Proteus_data"
    memset(Proteus_block, 0, sizeof(Proteus_block));                            // l?scht "Proteus_block"
}                                                                               //

uint8_t Proteus_Response_GetValue(uint8_t command_request){                     // "Proteus_Response_GetValue"
    uint8_t tempData = 0;                                                       // definiert "tempData"
    uint8_t CS_byte = 0;                                                        // definiert "CS_byte"
    uint8_t command_Indent;                                                     // definiert "command_Indent"
    int i;                                                                      // definiert "i"

    Length_raw = 0;                                                             // f�llt "Length_raw"
    Length_Byte_0 = 0;                                                          // f�llt "Length_Byte_0"
    Length_Byte_1 = 0;                                                          // f�llt "Length_Byte_1"

    while(UART2_IsRxReady() == false);                                          // warte solange "UART2_IsRxReady" gleich "false" ist

    tempData = UART2_Read();                                                    // kopiert "UART2_Read" in "tempData"                                               | Erkennung von Startbyte
    if(tempData == CMD_STX){                                                    // wenn "tempData" gleich "CMD_STX" ist                                             |

        tempData = UART2_Read();                                                // kopiert "UART2_Read" in "tempData"                                               |
        if(tempData == command_request){                                        // wenn "tempData" gleich "command_request" ist                                     | ablegen des Commandos
            command_Indent = tempData;                                          // kopiert "tempData" in "command_Indent"                                           |
        }else{                                                                  // sonst
            return false;                                                       // gibt "false" zur�ck
        }                                                                       //                                                                                  |

        Length_Byte_0 = UART2_Read();                                           // kopiere "UART2_Read" in "Length_Byte_0"                                          |
        Length_Byte_1 = UART2_Read();                                           // kopiert "UART2_Read" in "Length_Byte_1"                                          | Erkennen der Datenl�nge
        Length_raw = (Length_Byte_1 << 8) + Length_Byte_0;                      // setzt "Length_raw" aus "Length_Byte_1" und "Length_Byte_0" zusammen              |

        for(i = 0; i<Length_raw; i++){                                          // solange "Length_raw" kleiner ist als "i"                                         |
            tempData = UART2_Read();                                            // kopiert "UART2_Read" in "tempData"                                               | ablegen der Payload
            payload_empfang[i] = tempData;                                      // kopiert "tempData" in "payload_empfang" poisition "i"                            |
        }                                                                       //                                                                                  |

        tempData = UART2_Read();                                                // kopiert "UART2_Read" in "tempData"                                               | Ablegen der Checksumme
        CS_byte = tempData;                                                     // kopiert "tempData" in "CS_byte"                                                  |

        return payload_empfang[0];                                              // gibt "payload_empfang" position "0" zur�ck
    }else{                                                                      // sonst
        return Return_fehler;                                                   // gibt "Return_fehler" zur�ck
    }                                                                           //
}                                                                               //

uint8_t Proteus_Connect_Response_GetValue(void){                                // "Proteus_Connect_Response_GetValue"
    uint8_t tempData = 0;                                                       // definiert "tempData"
    uint8_t CS_byte = 0;                                                        // definiert "CS_byte"
    int i;                                                                      // definiert "i"

    Length_raw = 0;                                                             // f�llt "Length_raw"
    Length_Byte_0 = 0;                                                          // f�llt "Length_Byte_0"
    Length_Byte_1 = 0;                                                          // f�llt "Length_Byte_1"

    while(UART2_IsRxReady() == false);                                          // warte solange "UART2_IsRxReady" gleich "false" ist

    tempData = UART2_Read();                                                    // kopiert "UART2_Read" in "tempData"                                               | Erkennung von Startbyte
    if(tempData == CMD_STX){                                                    // wenn "tempData" gleich "CMD_STX" ist                                             |

        tempData = UART2_Read();                                                // kopiert "UART2_Read" in "tempData"                                               | ablegen des Commandos
        Connect_Response_Command_Indent = tempData;                             // kopiert "tempData" in "Connect_Response_Command_Indent"                          |

        Length_Byte_0 = UART2_Read();                                           // kopiere "UART2_Read" in "Length_Byte_0"                                          |
        Length_Byte_1 = UART2_Read();                                           // kopiert "UART2_Read" in "Length_Byte_1"                                          | Erkennen der Datenl�nge
        Length_raw = (Length_Byte_1 << 8) + Length_Byte_0;                      // setzt "Length_raw" aus "Length_Byte_1" und "Length_Byte_0" zusammen              |

        for(i = 0; i<Length_raw; i++){                                          // solange "Length_raw" kleiner ist als "i"                                         |
            tempData = UART2_Read();                                            // kopiert "UART2_Read" in "tempData"                                               | ablegen der Payload
            payload_empfang[i] = tempData;                                      // kopiert "tempData" in "payload_empfang" poisition "i"                            |
        }                                                                       //                                                                                  |

        tempData = UART2_Read();                                                // kopiert "UART2_Read" in "tempData"                                               | Ablegen der Checksumme
        CS_byte = tempData;                                                     // kopiert "tempData" in "CS_byte"                                                  |

        Connect_Response_error_code = payload_empfang[0];                       // schreibt "payload_empfang" position "0" in "Connect_Response_error_code"
        return true;                                                            // gibt "true" zur�ck
    }else{                                                                      // sonst
        return false;                                                           // gibt "false" zur�ck
    }                                                                           //
}                                                                               //
