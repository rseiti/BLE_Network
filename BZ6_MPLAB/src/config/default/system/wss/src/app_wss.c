/*******************************************************************************
 MPLAB Harmony Web Socket Server system service template application Source File

  File Name:
    app_wss.c

  Summary:
    Template source file demonstrating the application implementation utilizing the Web Socket Server system service.

  Description:
    This file contains the source code for the Web Socket Server system service
    implementation.
 *******************************************************************************/

//DOM-IGNORE-BEGIN
/*******************************************************************************
Copyright (C) 2021 released Microchip Technology Inc.  All rights reserved.

Microchip licenses to you the right to use, modify, copy and distribute
Software only when embedded on a Microchip microcontroller or digital signal
controller that is integrated into your product or third party product
(pursuant to the sublicense terms in the accompanying license agreement).

You should refer to the license agreement accompanying this Software for
additional information regarding your rights and obligations.

SOFTWARE AND DOCUMENTATION ARE PROVIDED AS IS WITHOUT WARRANTY OF ANY KIND,
EITHER EXPRESS OR IMPLIED, INCLUDING WITHOUT LIMITATION, ANY WARRANTY OF
MERCHANTABILITY, TITLE, NON-INFRINGEMENT AND FITNESS FOR A PARTICULAR PURPOSE.
IN NO EVENT SHALL MICROCHIP OR ITS LICENSORS BE LIABLE OR OBLIGATED UNDER
CONTRACT, NEGLIGENCE, STRICT LIABILITY, CONTRIBUTION, BREACH OF WARRANTY, OR
OTHER LEGAL EQUITABLE THEORY ANY DIRECT OR INDIRECT DAMAGES OR EXPENSES
INCLUDING BUT NOT LIMITED TO ANY INCIDENTAL, SPECIAL, INDIRECT, PUNITIVE OR
CONSEQUENTIAL DAMAGES, LOST PROFITS OR LOST DATA, COST OF PROCUREMENT OF
SUBSTITUTE GOODS, TECHNOLOGY, SERVICES, OR ANY CLAIMS BY THIRD PARTIES
(INCLUDING BUT NOT LIMITED TO ANY DEFENSE THEREOF), OR OTHER SIMILAR COSTS.
 *******************************************************************************/
//DOM-IGNORE-END

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include "definitions.h"
#include "app_led.h"

extern SENSOR_DATA local_sensor;
extern SENSOR_DATA remote_sensor[10];

APP_WSS_CONNECTION app_wss_data;
char wss_msg[400], sensor_data[60]; 
uint8_t count;

void wss_app_init (void)
{
    app_wss_data.state = APP_WSS_STATE_INIT;
    count = 0;
    for (int i = 0; i<= SYS_WSS_MAX_NUM_CLIENTS; i++)
    {
        app_wss_data.connection_status[i] = 0;
    };
}

//void wss_user_callback(SYS_WSS_EVENTS event, void *data, int32_t clientIndex, void *cookie) 
void wss_user_callback(uint32_t event, void *data, int32_t clientIndex, void *cookie)
{

    switch (event) {
        
        case SYS_WSS_EVENT_CLIENT_CONNECTING:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_CONNECTING\r\n",clientIndex);
            break;
        }
        case SYS_WSS_EVENT_CLIENT_CONNECTED:
        {
            app_wss_data.state = APP_WSS_STATE_CONNECTED;
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_CONNECTED\r\n",clientIndex);
            app_wss_data.connection_status[clientIndex] = 1;    
            break;
        }
        case SYS_WSS_EVENT_CLIENT_BIN_DATA_RX:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_BIN_DATA_RX\r\n",clientIndex);
            for (int i = 0; i < ((SYS_WSS_RXDATA*) data)->datalen; i++) {
                SYS_CONSOLE_PRINT("%X ", ((SYS_WSS_RXDATA*) data)->data[i]);
            }
            SYS_CONSOLE_PRINT("\r\n");
            //echo server.
            SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, ((SYS_WSS_RXDATA*) data)->data, ((SYS_WSS_RXDATA *) data)->datalen, clientIndex);
            break;
        }
        case SYS_WSS_EVENT_CLIENT_TXT_DATA_RX:
        {

            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_TXT_DATA_RX\r\n",clientIndex);
            for (int i = 0; i < ((SYS_WSS_RXDATA *) data)->datalen; i++) {
                SYS_CONSOLE_PRINT("%c", ((SYS_WSS_RXDATA*) data)->data[i]);
            }
            SYS_CONSOLE_PRINT("\r\n");
            //echo server
            SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, ((SYS_WSS_RXDATA*) data)->data, ((SYS_WSS_RXDATA *) data)->datalen, clientIndex);
            break;
        }
        case SYS_WSS_EVENT_CLIENT_CLOSING:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_CLOSING\r\n",clientIndex);
            break;
        }
        case SYS_WSS_EVENT_CLIENT_CLOSED:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_CLOSED\r\n",clientIndex);
            app_wss_data.connection_status[clientIndex] = 0; 
            for (int i = 0; i<= SYS_WSS_MAX_NUM_CLIENTS; i++)
            {
                if (app_wss_data.connection_status[i] == 1); 
                    break;
            }
            app_wss_data.state = APP_WSS_STATE_DISCONNECTED;
            break;
        }
        case SYS_WSS_EVENT_ERR_INVALID_FRAME:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_ERR_INVALID_FRAME\r\n",clientIndex);
            break;
        }
        case SYS_WSS_EVENT_CLIENT_PING_RX:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_PING_RX\r\n",clientIndex);
            break;
        }
        case SYS_WSS_EVENT_CLIENT_PONG_RX:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_PONG_RX\r\n",clientIndex);
            break;
        }
        case SYS_WSS_EVENT_CLIENT_CLOSE_FRAME_RX:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_CLOSE_FRAME_RX\r\n",clientIndex);
            break;
        }
        case SYS_WSS_EVENT_ERR:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_ERR\r\n",clientIndex);
            break;
        }

        case SYS_WSS_EVENT_CLIENT_TIMEOUT:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_TIMEOUT\r\n",clientIndex);
            break;
        }
#if SYS_WSS_ENABLE_TLS == true
        case SYS_WSS_EVENT_SSL_FAILED:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_SSL_FAILED\r\n",clientIndex);
            break;
        }
#endif		
        case SYS_WSS_EVENT_SOCK_OPEN_FAILED:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_SOCK_OPEN_FAILED\r\n",clientIndex);
            break;
        }
        case SYS_WSS_EVENT_LL_INTF_DOWN:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_LL_INTF_DOWN\r\n",clientIndex);
            break;
        }
        case SYS_WSS_EVENT_LL_INTF_UP:
        {
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_LL_INTF_UP\r\n",clientIndex);
            break;
        }
    }
}

void APP_WSS_Task(void)
{
    /* Check the application's current state. */
    switch ( app_wss_data.state)
    {
        case APP_WSS_STATE_INIT:
            break;
        case APP_WSS_STATE_WAIT_CONNECTION:
            break;
        case APP_WSS_STATE_CONNECTED:
              sprintf (wss_msg,"TEMP=%d\n\r",count++);
              for (int i = 0; i<= SYS_WSS_MAX_NUM_CLIENTS; i++)
              {
                if (app_wss_data.connection_status[i] == 1)
                {
                    //SYS_CONSOLE_PRINT ("[APP_WSS] Send Data %d\n\r",i);
                    //SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, 10 , i);
                    wss_msg[0] = "\0";
                    strcpy((char *) wss_msg, SENSOR_DATA_HEADER);
                    sprintf (sensor_data,SENSOR_DATA_TEMPLATE,1,local_sensor.temperature,local_sensor.battery,local_sensor.buttons,0,local_sensor.led*255,0,"PIC32CX-BZ6");
                    strcat((char *) wss_msg, sensor_data);
                    strcat((char *) wss_msg,",");
                    sprintf (sensor_data,SENSOR_DATA_TEMPLATE,2,remote_sensor[0].temperature,remote_sensor[0].battery,remote_sensor[0].buttons,0,0,0,remote_sensor[0].name);
                    strcat((char *) wss_msg, sensor_data);
                    strcat((char *) wss_msg,",");
                    sprintf (sensor_data,SENSOR_DATA_TEMPLATE,3,remote_sensor[1].temperature,remote_sensor[1].battery,remote_sensor[1].buttons,0,0,0,remote_sensor[1].name);
                    strcat((char *) wss_msg, sensor_data);
                    strcat((char *) wss_msg, SENSOR_DATA_END);
                    //SYS_CONSOLE_PRINT ("Data: %s\n\r",wss_msg);
                    SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, strlen(wss_msg) , i);
                }
              }
              //SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, 10 , 0);
            vTaskDelay(1000);
            break;
        case APP_WSS_STATE_DISCONNECTED:
            
            break;
    }
}
