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
#include "app.h"
#include "app_ble_handler.h"

extern SENSOR_DATA local_sensor;
extern SENSOR_DATA remote_sensor[10];
extern CONNECTION_DATA_DEF scan_data[MAX_PERIPHERAL_DEVICES];

APP_WSS_CONNECTION app_wss_data;
char wss_msg[1000], sensor_data[200]; 
uint8_t count;
uint8_t wss_data;
extern uint32_t remote_scan;
extern uint32_t scan_index;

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
            wss_data = APP_WSS_DATA_DEVICE_ADD;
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
            char cmd[50];
            SYS_CONSOLE_PRINT("wssSysServCallback(%d): SYS_WSS_EVENT_CLIENT_TXT_DATA_RX\r\n",clientIndex);
            for (int i = 0; i < ((SYS_WSS_RXDATA *) data)->datalen; i++) {
                SYS_CONSOLE_PRINT("%c", ((SYS_WSS_RXDATA*) data)->data[i]);
            }
            memcpy(cmd,((SYS_WSS_RXDATA*) data)->data,((SYS_WSS_RXDATA*) data)->datalen);
            cmd[((SYS_WSS_RXDATA*) data)->datalen] = '\0';
            SYS_CONSOLE_PRINT("\r\n ");
            
            //SYS_CONSOLE_PRINT("copy: %s\n\r",cmd);
            
            //echo server
            if (memcmp(cmd, "KA",2)==0)
            {
                 SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, ((SYS_WSS_RXDATA*) data)->data, ((SYS_WSS_RXDATA *) data)->datalen, clientIndex);   
            }else{  
                if (memcmp(cmd, "{\"id\":1,\"cmd\":\"Scan\"",20)==0)
                {
                    SYS_CONSOLE_PRINT ("Start Console\n\r");
                    APP_Ble_Start_Scan();
                }
            }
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
              for (int i = 0; i< SYS_WSS_MAX_NUM_CLIENTS; i++)
              {
                if (app_wss_data.connection_status[i] == 1)
                {
                    //SYS_CONSOLE_PRINT ("[APP_WSS] Send Data %d\n\r",i);
                    //SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, 10 , i);
                    wss_msg[0] = "\0";
                    switch (wss_data)
                    {
                        case APP_WSS_DATA_DEVICE_ADD:
                        {
                            //strcpy((char *) wss_msg, "");    
                            sprintf (sensor_data,SENSOR_NEW_DEV_HEADER,0,local_sensor.name,local_sensor.model,local_sensor.MAC[5],local_sensor.MAC[4],local_sensor.MAC[3],local_sensor.MAC[2],local_sensor.MAC[1],local_sensor.MAC[0]);
                            strcpy((char *) wss_msg, sensor_data);
                            SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, strlen(wss_msg) , i);
                            for (int idx = 0 ; idx<scan_index;idx++)
                            {
                                if (scan_data[idx].conn_hdl != 0xffff)
                                {
                                    sprintf (sensor_data,SENSOR_NEW_DEV_HEADER,idx+1,scan_data[idx].dev_name,scan_data[idx].sensor_data.model,scan_data[idx].MAC.addr[5],scan_data[idx].MAC.addr[4],scan_data[idx].MAC.addr[3],scan_data[idx].MAC.addr[2],scan_data[idx].MAC.addr[1],scan_data[idx].MAC.addr[0]);
                                    strcpy((char *) wss_msg, sensor_data);
                                    SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, strlen(wss_msg) , i);
                                }
                            }
                            //SYS_CONSOLE_PRINT ("Data: %s\n\r",wss_msg);
                            wss_data = APP_WSS_DATA_DEVICE_UPDATE;
                            break;
                        }        
                        case APP_WSS_DATA_DEVICE_UPDATE:
                        {
                            sprintf((char *) sensor_data, SENSOR_DATA_HEADER,0,local_sensor.MAC[5],local_sensor.MAC[4],local_sensor.MAC[3],local_sensor.MAC[2],local_sensor.MAC[1],local_sensor.MAC[0],local_sensor.temperature,local_sensor.battery,local_sensor.buttons,0,local_sensor.led*255,0);
                            strcpy((char *) wss_msg, sensor_data);
                            SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, strlen(wss_msg) , i);
                            for (int idx = 0 ; idx<scan_index;idx++)
                            {
                                if (scan_data[idx].conn_hdl != 0xffff)
                                {
                                    sprintf (sensor_data,SENSOR_DATA_HEADER,idx+1,scan_data[idx].sensor_data.parent_MAC[5],scan_data[idx].sensor_data.parent_MAC[4],scan_data[idx].sensor_data.parent_MAC[3],scan_data[idx].sensor_data.parent_MAC[2],scan_data[idx].sensor_data.parent_MAC[1],scan_data[idx].sensor_data.parent_MAC[0],scan_data[idx].sensor_data.temperature,scan_data[idx].sensor_data.battery,scan_data[idx].sensor_data.buttons,scan_data[idx].sensor_data.led_r,scan_data[idx].sensor_data.led_g,scan_data[idx].sensor_data.led_b);
                                    strcpy((char *) wss_msg, sensor_data);
                                    SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, strlen(wss_msg) , i);
                                }
                            }

                            break;
                        }
                        default:
                            break;
                    }
                }
//                if (remote_scan == 2)
//                {
//                  remote_scan = 3;
//                  SYS_CONSOLE_PRINT ("ENVIAR SCAN\n\r");
//                  wss_msg[0] = "\0";
//                  strcpy((char *) wss_msg, SCAN_DATA_HEADER);
//                                                         
//                  sprintf (sensor_data,SCAN_DATA_TEMPLATE,scan_data[1].MAC.addr[0],scan_data[0].MAC.addr[1],scan_data[0].dev_name);
//                  strcat((char *) wss_msg, sensor_data);
//                  for (int ind = 2 ; ind<scan_index;ind++)
//                  {
//                    strcat((char *) wss_msg,",");
//                    sprintf (sensor_data,SCAN_DATA_TEMPLATE,scan_data[ind].MAC.addr[0],scan_data[ind].MAC.addr[1],scan_data[ind].dev_name);
//                    strcat((char *) wss_msg, sensor_data);
//                  }
//                  strcat((char *) wss_msg, SCAN_DATA_END);
//                  SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, strlen(wss_msg) , i);
//                }
              }
              
              
              //SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, 10 , 0);
            vTaskDelay(2000);
            break;
        case APP_WSS_STATE_DISCONNECTED:
            
            break;
    }
}
