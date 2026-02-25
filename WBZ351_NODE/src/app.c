// DOM-IGNORE-BEGIN
/*******************************************************************************
* Copyright (C) 2022 Microchip Technology Inc. and its subsidiaries.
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
#include "app_ble/app_ble_handler.h"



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
extern CONNECTION_DATA_DEF scan_data[MAX_PERIPHERAL_DEVICES];
extern CONNECTION_DATA_DEF host_data[MAX_CENTRAL_DEVICES];
extern SENSOR_DATA remote_data;

extern uint8_t scan_completed;
extern uint8_t scan_index;
extern uint8_t sensor_data_enable;
APP_DATA appData;
uint8_t remote_command[3];
uint8_t no_of_links;// No of connected peripheral devices
uint8_t no_of_host;
uint8_t link_index = 0;// link index
extern uint8_t restransmit_data;

#define STANDARD_MESSAGE "Standard Message from Host\n\r"
char send_msg[30];

SENSOR_DATA local_data;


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
            SYS_CONSOLE_PRINT("BLE Connected List\n\r");
            APP_Ble_Connected_List();
        break;
        
        case BLE_REMOTE_COMMAND_MESSAGE:
            SYS_CONSOLE_PRINT("BLE Send Message\n\r");
            APP_Ble_Send_Message(index);
        break;
        case BLE_REMOTE_COMMAND_START_SENSOR_DATA:
            SYS_CONSOLE_PRINT("BLE START Send DATA\n\r");
            sensor_data_enable = 1;
        break;
        case BLE_REMOTE_COMMAND_STOP_SENSOR_DATA:
            SYS_CONSOLE_PRINT("BLE STOP Send DATA\n\r");
           sensor_data_enable = 0;
        break;
        case BLE_REMOTE_COMMAND_REMOTE_COMMAND:
            SYS_CONSOLE_PRINT ("BLE Send Remote Command Remote");
            APP_Ble_Send_Remote_command_Remote (0);
            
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
  SYS_CONSOLE_PRINT("Connected Device List\n\r");
  SYS_CONSOLE_PRINT(" Index    MAC      HDL   Name\n\r");
  for (int i = 0 ; i<MAX_PERIPHERAL_DEVICES;i++)
  {
      if (scan_data[i].conn_hdl != 0xffff)
      {
        SYS_CONSOLE_PRINT(" %2d   %02X%02X%02X%02X%02X%02X   %04X  ", i, scan_data[i].MAC.addr[5], scan_data[i].MAC.addr[4],   \
                                                                      scan_data[i].MAC.addr[3], scan_data[i].MAC.addr[2],   \
                                                                      scan_data[i].MAC.addr[1], scan_data[i].MAC.addr[0], scan_data[i].conn_hdl );  
        SYS_CONSOLE_PRINT("%s\n\r",scan_data[i].dev_name);
      }
  }
  SYS_CONSOLE_PRINT("Connected Host List\n\r");
   SYS_CONSOLE_PRINT(" Index    MAC      HDL   Name\n\r");
  for (int i = 0 ; i<MAX_CENTRAL_DEVICES;i++)
  {
      if (host_data[i].conn_hdl != 0xffff)
      {
        SYS_CONSOLE_PRINT(" %2d   %02X%02X%02X%02X%02X%02X   %04X  ", i, host_data[i].MAC.addr[5], host_data[i].MAC.addr[4],   \
                                                                      host_data[i].MAC.addr[3], host_data[i].MAC.addr[2],   \
                                                                      host_data[i].MAC.addr[1], host_data[i].MAC.addr[0], host_data[i].conn_hdl );  
        SYS_CONSOLE_PRINT("%s\n\r",host_data[i].dev_name);
      }
  }
}

void APP_Ble_Send_Message (uint8_t index)
{
    send_msg[0] = BLE_DATA_MESSAGE;
    sprintf (&send_msg[1],"%s",STANDARD_MESSAGE,sizeof(STANDARD_MESSAGE));
    BLE_TRSPC_SendData(scan_data[index].conn_hdl, sizeof(send_msg),&send_msg);
}

void APP_Ble_Send_Remote_command_Remote (uint8_t index)
{
    send_msg[0] = BLE_COMMAND_MESSAGE;
    send_msg[1] = 5;
    send_msg[2] = 0;
    BLE_TRSPC_SendData(scan_data[index].conn_hdl, sizeof(send_msg),&send_msg);
}

void APP_Ble_Send_Sensor_data (void)
{
    local_data.nwk_id = BLE_SENSOR_DATA;
    BLE_TRSPS_SendData(host_data[0].conn_hdl, sizeof(local_data),&local_data);
}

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
    /* TODO: Initialize your application's state machine and other
     * parameters.
     */
    no_of_host = 0;
    
    for (int i = 0; i<MAX_PERIPHERAL_DEVICES;i++)
        scan_data[i].conn_hdl = 0xffff;
    for (int i = 0; i<MAX_CENTRAL_DEVICES;i++)
        host_data[i].conn_hdl = 0xffff;
    
    //Default Local data:
    local_data.nwk_id = 1;
    restransmit_data = 0;
    
    BLE_GAP_Addr_T devAddr;
//   
//    
//    static uint32_t uid[4];
//    
//     // Now uid[] contains the 128-bit unique serial number
//    uid[0] = *(uint32_t*)0x41000038;
//    uid[1] = *(uint32_t*)0x4100003c;
//    uid[2] = *(uint32_t*)0x41000040;
//    uid[3] = *(uint32_t*)0x41000044;
//    
//    local_data.MAC[0] = (uint8_t) (0x000000FF & uid[0]);
//    local_data.MAC[1] = (uint8_t) (0x000000FF & (uid[0]>>8));
//    local_data.MAC[2] = (uint8_t) (0x000000FF & (uid[0]>>16));
//    local_data.MAC[3] = (uint8_t) (0x000000FF & (uid[0]>>24));
//    local_data.MAC[4] = (uint8_t) (0x000000FF & (uid[1]>>8));
//    local_data.MAC[5] = (uint8_t) (0x000000FF & (uid[0]>>16));

//     local_data.MAC[0] = 0x22; 
//     local_data.MAC[1] = 0x44; 
//    devAddr.addrType = BLE_GAP_ADDR_TYPE_PUBLIC;
//    for (int i=0;i<6;i++)
//        devAddr.addr[i] = local_data.MAC[i];
//    BLE_GAP_SetDeviceAddr(&devAddr);
   
//    sprintf (&local_data.name,"BLE_RSY-%02X%02X",local_data.MAC[0],local_data.MAC[1]);
    SYS_CONSOLE_PRINT ("Device Name: %s\n\r",local_data.name);
    sprintf (&local_data.model,"WBZ351");
    sprintf (&local_data.parent_MAC,"222222");
    local_data.num_hops = 1;
    local_data.rssi = -28;
    local_data.battery = 3210;
    local_data.temperature = 250;
    local_data.led = 1;
    local_data.led_r = 80;
    local_data.led_g = 80;
    local_data.led_b = 80;
    local_data.buttons = 1;
    local_data.ext_sensor = 0xff;
    local_data.counter = 0;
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
    uint16_t ret;



    /* Check the application's current state. */
    switch ( appData.state )
    {
        /* Application's initial state. */
        case APP_STATE_INIT:
        {
            bool appInitialized = true;
            //appData.appQueue = xQueueCreate( 10, sizeof(APP_Msg_T) );

            SYS_CONSOLE_PRINT("\f BLE_NODE Init \n\r");
            APP_BleStackInit();
            
            
            SYS_CONSOLE_PRINT ("Device Name: %s\n\r",local_data.name);
            BLE_GAP_SetDeviceName(12,local_data.name);
            
            // Scanning Enabled
            //APP_Ble_Start_Scan();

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
                
                if (remote_command[0]==1)
                {
                    APP_Remote_Command_Receive(remote_command[1], remote_command[2]);
                    remote_command[0] = 0;
                }
                if (restransmit_data==1)
                {
                    remote_data.nwk_id = BLE_SENSOR_DATA;
                     BLE_TRSPS_SendData(host_data[0].conn_hdl, sizeof(remote_data),&remote_data);
                     restransmit_data = 0;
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
