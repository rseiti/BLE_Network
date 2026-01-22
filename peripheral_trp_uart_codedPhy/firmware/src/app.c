// DOM-IGNORE-BEGIN
/*******************************************************************************
* Copyright (C) 2025 Microchip Technology Inc. and its subsidiaries.
*
* Subject to your compliance with these terms, you may use Microchip software
* and any derivatives exclusively with Microchip products. It is your
* responsibility to comply with third party license terms applicable to your
* use of third party software (including open source software) that may
* accompany Microchip software.
*
* THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
* EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
* WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
* PARTICULAR PURPOSE.
*
* IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
* INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
* WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
* BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
* FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
* ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
* THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
*******************************************************************************/
// DOM-IGNORE-END

/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    app.c

  Summary:
    This file contains the source code for the MPLAB Harmony application.

  Description:
    This file contains the source code for the MPLAB Harmony application.  It
    implements the logic of the application's state machine and it may call
    API routines of other MPLAB Harmony modules in the system, such as drivers,
    system services, and middleware.  However, it does not call any of the
    system interfaces (such as the "Initialize" and "Tasks" functions) of any of
    the modules in the system or make any assumptions about when those functions
    are called.  That is the responsibility of the configuration-specific system
    files.
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************
#include <string.h>
#include "app.h"
#include "definitions.h"
#include "app_ble.h"
#include "ble_trsps/ble_trsps.h"
#include "system/console/sys_console.h"



// *****************************************************************************
// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************
// *****************************************************************************





// *****************************************************************************
/* Application Data

  Summary:
    Holds application data

  Description:
    This structure holds the application's data.

  Remarks:
    This structure should be initialized by the APP_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/
SCAN_DATA_DEF scan_data[MAX_CONNECTED_DEVICES];
extern uint8_t scan_completed;
extern uint8_t scan_index;
APP_DATA appData;
uint8_t remote_command[3];

uint16_t conn_hdl;// connection handle info captured @BLE_GAP_EVT_CONNECTED event
uint16_t ret;
uint8_t uart_data;

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Functions
// *****************************************************************************
// *****************************************************************************

/* TODO:  Add any necessary callback functions.
*/

// *****************************************************************************
// *****************************************************************************
// Section: Application Local Functions
// *****************************************************************************
// *****************************************************************************


/* TODO:  Add any necessary local functions.
*/


// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

/*******************************************************************************
  Function:
    void APP_Initialize ( void )

  Remarks:
    See prototype in app.h.
 */

void APP_Initialize ( void )
{
    /* Place the App state machine in its initial state. */
    appData.state = APP_STATE_INIT;


    appData.appQueue = xQueueCreate( 64, sizeof(APP_Msg_T) );
    remote_command[0] = 0;
    /* TODO: Initialize your application's state machine and other
     * parameters.
     */
}

void uart_cb(SERCOM_USART_EVENT event, uintptr_t context)
{
  APP_Msg_T   appMsg;  
  // If RX data from UART reached threshold (previously set to 1)
  if( event == SERCOM_USART_EVENT_READ_THRESHOLD_REACHED )
  {
    // Read 1 byte data from UART
    SERCOM0_USART_Read(&uart_data, 1);
    appMsg.msgId = APP_MSG_UART_CB;
    OSAL_QUEUE_Send(&appData.appQueue, &appMsg, 0);     
  }
}

void APP_UartCBHandler()
{
    // Send the data from UART to connected device through Transparent service
    BLE_TRSPS_SendData(conn_hdl, 1, &uart_data);      
}

void APP_Remote_Command_Receive(uint8_t command, uint8_t index)
{
    switch (command)
    {
        case BLE_REMOTE_COMMAND_SCAN:
            SYS_CONSOLE_PRINT("BLE Start Scan\n\r");
            APP_Ble_Start_Scan();
        break;
        
        case BLE_REMOTE_COMMAND_GET_SCAN_LIST:
            SYS_CONSOLE_PRINT("BLE Scan List\n\r");
            APP_Ble_Scan_List();
            
        break;
        
        case BLE_REMOTE_COMMAND_CONNECT:
            SYS_CONSOLE_PRINT("BLE Connect to %d device\n\r",index);
            APP_Ble_Connect_device(index);
            
        break;
        
        case BLE_REMOTE_COMMAND_LIST:
            SYS_CONSOLE_PRINT("UNKNOWN COMMAND\n\r");
            APP_Ble_Connected_List();
        break;
        
        case BLE_REMOTE_COMMAND_MESSAGE:
            SYS_CONSOLE_PRINT("UNKNOWN COMMAND\n\r");
        break;
        
        default:
            SYS_CONSOLE_PRINT("UNKNOWN COMMAND\n\r");
        break;
    }
}

void APP_Ble_Connect_device (uint8_t index)
{
                BLE_GAP_ExtCreateConnPhy_T extCreateConnParam;
                extCreateConnParam.le1mPhy.enable = true;
                extCreateConnParam.le1mPhy.scanInterval = 0x3C;
                extCreateConnParam.le1mPhy.scanWindow = 0x1E;
                extCreateConnParam.le1mPhy.connParams.intervalMin = 0x10;
                extCreateConnParam.le1mPhy.connParams.intervalMax = 0x10;
                extCreateConnParam.le1mPhy.connParams.latency = 0;
                extCreateConnParam.le1mPhy.connParams.supervisionTimeout = 0x48;

                extCreateConnParam.le2mPhy.enable = true;
                extCreateConnParam.le2mPhy.scanInterval = 0x3C;
                extCreateConnParam.le2mPhy.scanWindow = 0x1E;
                extCreateConnParam.le2mPhy.connParams.intervalMin = 0x10;
                extCreateConnParam.le2mPhy.connParams.intervalMax = 0x10;
                extCreateConnParam.le2mPhy.connParams.latency = 0;
                extCreateConnParam.le2mPhy.connParams.supervisionTimeout = 0x48;

                extCreateConnParam.leCodedPhy.enable = true;
                extCreateConnParam.leCodedPhy.scanInterval = 0x3C;
                extCreateConnParam.leCodedPhy.scanWindow = 0x1E;
                extCreateConnParam.leCodedPhy.connParams.intervalMin = 0x10;
                extCreateConnParam.leCodedPhy.connParams.intervalMax = 0x10;
                extCreateConnParam.leCodedPhy.connParams.latency = 0;
                extCreateConnParam.leCodedPhy.connParams.supervisionTimeout = 0x48;

                BLE_GAP_ExtCreateConnection(BLE_GAP_INIT_FP_FAL_NOT_USED,
                        &scan_data[index].MAC,
                        &extCreateConnParam);
}

void APP_Ble_Start_Scan(void)
{
    BLE_GAP_ExtScanningEnable_T extScan;
    extScan.duration = 0x3E8;  // 0x3E8 20 sec   | 0x2710 - 100 sec scan without connection
    extScan.enable =  true;
    extScan.filterDuplicates = BLE_GAP_SCAN_FD_DISABLE;
    extScan.period = 0x0000;
    BLE_GAP_SetExtScanningEnable(BLE_GAP_SCAN_MODE_OBSERVER, &extScan );
    // Output the status string to UART
    SYS_CONSOLE_PRINT("\r\n\r\n--Scanning 100 seconds\r\n");
}

void APP_Ble_Scan_List (void)
{
    if (scan_completed)
    {
         SYS_CONSOLE_PRINT("Scanning List\r\n");
         SYS_CONSOLE_PRINT(" Index     MAC      RSSI   Name\n\r");
         for (int i = 0 ; i<scan_index;i++)
         {
             SYS_CONSOLE_PRINT(" %2d   %02X%02X%02X%02X%02X%02X   %d  ",i, scan_data[i].MAC.addr[5], scan_data[i].MAC.addr[4],   \
                                                                             scan_data[i].MAC.addr[3], scan_data[i].MAC.addr[2],   \
                                                                             scan_data[i].MAC.addr[1], scan_data[i].MAC.addr[0], scan_data[i].rssi );  
             SYS_CONSOLE_PRINT("%s\n\r",scan_data[i].dev_name);
         }
    }
    else
         SYS_CONSOLE_PRINT("Scanning Process...\r\n");
}

void APP_Ble_Connected_List (void)
{
  SYS_CONSOLE_PRINT("Connected List\n\r");
  SYS_CONSOLE_PRINT(" Index    MAC      HDL   Name\n\r");
  for (int i = 0 ; i<MAX_CONNECTED_DEVICES;i++)
  {
      if (scan_data[i].conn_hdl != 0xffff)
      {
        SYS_CONSOLE_PRINT(" %2d   %02X%02X%02X%02X%02X%02X   %04X  ", i, scan_data[i].MAC.addr[5], scan_data[i].MAC.addr[4],   \
                                                                      scan_data[i].MAC.addr[3], scan_data[i].MAC.addr[2],   \
                                                                      scan_data[i].MAC.addr[1], scan_data[i].MAC.addr[0], scan_data[i].conn_hdl );  
        SYS_CONSOLE_PRINT("%s\n\r",scan_data[i].dev_name);
      }
  }
}

void APP_Ble_Send_Message (uint8_t index)
{
    //BLE_TRSPC_SendData(scan_data[index].conn_hdl, sizeof(send_msg),&send_msg);
}


/******************************************************************************
  Function:
    void APP_Tasks ( void )

  Remarks:
    See prototype in app.h.
 */

void APP_Tasks ( void )
{
    APP_Msg_T    appMsg[1];
    APP_Msg_T   *p_appMsg;
    p_appMsg=appMsg;

    /* Check the application's current state. */
    switch ( appData.state )
    {
        /* Application's initial state. */
        case APP_STATE_INIT:
        {
            bool appInitialized = true;
            //appData.appQueue = xQueueCreate( 10, sizeof(APP_Msg_T) );
            // Enable UART Read
            SERCOM0_USART_ReadNotificationEnable(true, true);
            // Set UART RX notification threshold to be 1
            SERCOM0_USART_ReadThresholdSet(1);
            // Register the UART RX callback function
            SERCOM0_USART_ReadCallbackRegister(uart_cb, (uintptr_t)NULL);
            APP_BleStackInit();

            // Enable Ext Adv
            BLE_GAP_ExtAdvEnableParams_T extAdvEnableParam;
            extAdvEnableParam.advHandle = 0x00; // Adv Set - 0x00
            extAdvEnableParam.duration = 0;
            extAdvEnableParam.maxExtAdvEvts = 0; // Enable Cont ADV 
            ret = BLE_GAP_SetExtAdvEnable(true, 0x01,  &extAdvEnableParam);
            //APP_Ble_Start_Scan();
            if (ret == MBA_RES_SUCCESS)
            SYS_CONSOLE_PRINT("\r\n\r\n------Ext Advertising...\r\n");  

            if (appInitialized)
            {

                appData.state = APP_STATE_SERVICE_TASKS;
            }
            break;
        }

        case APP_STATE_SERVICE_TASKS:
        {
            if (OSAL_QUEUE_Receive(&appData.appQueue, &appMsg, OSAL_WAIT_FOREVER))
            {

                if(p_appMsg->msgId==APP_MSG_BLE_STACK_EVT)
                {
                    // Pass BLE Stack Event Message to User Application for handling
                    APP_BleStackEvtHandler((STACK_Event_T *)p_appMsg->msgData);
                }



                
                else if(p_appMsg->msgId==APP_MSG_UART_CB)
                {
                    // Pass BLE UART Data transmission target BLE UART Device handling
                    APP_UartCBHandler();
                }  
                if (remote_command[0]==1)
                {
                    APP_Remote_Command_Receive(remote_command[1], remote_command[2]);
                    remote_command[0] = 0;
                }
            }
            break;
        }

        /* TODO: implement your application state machine.*/


        /* The default state should never be executed. */
        default:
        {
            /* TODO: Handle error in application's state machine. */
            break;
        }
    }
}


/*******************************************************************************
 End of File
 */
